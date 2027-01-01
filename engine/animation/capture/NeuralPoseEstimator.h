#pragma once
// MIMIC (video mocap) — the "neural" pose estimator: a top-down keypoint network run on the device through SYNAPSE
// (engine/neural, CPU reference or GPU kernels). Needs the NEMI::neural target.
//
// The model is the project's own ONNX file (nothing is downloaded or shipped). Presets cover the common exports:
//   rtmpose-coco17     RTMPose (mmpose / mmdeploy), SimCC, 192x256, split ratio 2, outputs simcc_x / simcc_y
//   rtmpose-halpe26    RTMPose Halpe 26 (body + feet), same layout
//   rtmw-wholebody133  RTMW whole body (body, feet, 68-point face, 2 x 21 hands), SimCC, 288x384
//   vitpose-coco17     ViTPose / HRNet heatmaps (1, 17, 64, 48), 192x256
// Any other model works with explicit options (set, decoder, input size, mean / std, BGR).
// Person crop: the whole picture on the first frame, then the box of the previous frame's confident keypoints
// (padding 1.25), back to the whole picture when the person is lost. One person per estimator.
// The image side (crop tensor, decoding) is PoseImage.h, with GPU twins in GpuPoseImage.h. Settings from words, presets and the checks of
// a model are engine/fledge/capture_net.fdg.
#include "PoseEstimator.h"
#include "engine/animation/fledge/CaptureNet.h"
#include "engine/neural/OnnxReader.h"
#include "engine/neural/NeuralSession.h"

namespace nemi::animation::capture {

enum class PoseDecoder : uint8_t { SimCC, Heatmap };

struct NeuralPoseSettings {
    std::string model;                   // ONNX path
    LandmarkSet set = coco17();
    PoseDecoder decoder = PoseDecoder::SimCC;
    TensorSpec tensor{};                 // width / height 0 = take the model's input shape
    float simccRatio = 2.f;
    float padding = 1.25f;
    float minScore = 0.3f;               // keypoint confidence for tracking and "person found"
    int minTrackPoints = 6;
    bool track = true;
    neural::Backend backend = neural::Backend::Cpu;
    gfx::Device* device = nullptr;       // for Backend::Gpu / Auto
};

struct NeuralPoseResources {
    NeuralPoseSettings settings;
    neural::NeuralSession session;
    std::string input, outX, outY;
    int K = 0, outW = 0, outH = 0;
};

inline bool openNeuralPose(PoseEstimator& state, const neural::NeuralModel& model,
                           const NeuralPoseSettings& settings, std::string* error) {
    auto resources = std::make_shared<NeuralPoseResources>();
    auto& net = *resources;
    net.settings = settings;
    auto fail = [&](const std::string& e) { if (error) *error = e; return false; };
    if (model.inputs.empty()) return fail("pose model has no input");
    std::string err;
    net.input = model.inputs[0].name;
    if (!fledge::captureNetSize(model.inputs[0].shape, net.settings.tensor.width, net.settings.tensor.height, err)) return fail(err);
    neural::SessionOptions opt;
    opt.backend = net.settings.backend;
    opt.device = net.settings.device;
    opt.inputShapes = {{net.input, {1, 3, net.settings.tensor.height, net.settings.tensor.width}}};
    if (!net.session.create(model, opt, err)) return fail("pose model: " + err);
    std::vector<std::string> names;
    for (const auto& o : net.session.plan().outputs) names.push_back(o.name);
    std::array<int, 2> used{};
    std::array<int, 3> sizes{};
    if (!fledge::captureNetOutputs(int(net.settings.decoder), names, used, err)) return fail(err);
    net.outX = names[size_t(used[0])];
    net.outY = names[size_t(used[1])];
    const auto shapeOf = [&](const std::string& name) { const auto* s = net.session.outputShape(name); return s ? std::span<const int64_t>(*s) : std::span<const int64_t>(); };
    if (!fledge::captureNetLayout(int(net.settings.decoder), shapeOf(net.outX), shapeOf(net.outY), net.settings.set.id, int(net.settings.set.pointCount), sizes, err)) return fail(err);
    net.K = sizes[0];
    net.outW = sizes[1];
    net.outH = sizes[2];
    state.backend = "neural";
    state.set = net.settings.set;
    state.neural = std::move(resources);
    state.next = {};
    return true;
}

inline bool estimateNeuralPose(PoseEstimator& state, const ImageView& img, EstimateResult& out, std::string* error) {
    if (!state.neural) { if (error) *error = "pose estimator not open"; return false; }
    auto& net = *state.neural;
    if (!net.session.valid()) { if (error) *error = "pose estimator not open"; return false; }
    if (!img.rgba || img.width <= 0 || img.height <= 0) { if (error) *error = "empty picture"; return false; }
    const CropBox box = net.settings.track && state.next.valid() ? state.next : fullFrameBox(img, net.settings.tensor);
    auto in = net.session.input(net.input);
    cropToTensor(img, box, net.settings.tensor, in.data());
    if (!net.session.run()) { if (error) *error = "pose model run: " + net.session.lastError(); return false; }
    std::vector<DecodedKeypoint> kp;
    if (net.settings.decoder == PoseDecoder::SimCC) kp = decodeSimcc(net.session.output(net.outX).data(), net.session.output(net.outY).data(), net.K, net.outW, net.outH, net.settings.simccRatio);
    else kp = decodeHeatmaps(net.session.output(net.outX).data(), net.K, net.outH, net.outW, net.settings.tensor);
    out.box = box;
    out.body.time = float(double(img.ptsUs) * 1e-6);
    out.body.points.resize(kp.size());
    out.body.confidence.resize(kp.size());
    const int confident = fledge::capturePlaces({reinterpret_cast<const float*>(kp.data()), kp.size() * 3}, std::span<const float, 4>(&box.cx, 4), net.settings.tensor.width,
                                                net.settings.tensor.height, net.settings.minScore, {reinterpret_cast<float*>(out.body.points.data()), kp.size() * 3}, out.body.confidence);
    out.person = confident >= std::min(net.settings.minTrackPoints, net.K);
    if (net.settings.set.id == "wholebody133" && net.K >= 133) {
        out.face68.assign(out.body.points.begin() + 23, out.body.points.begin() + 91);
        for (int h = 0; h < 2; ++h)
            for (size_t k = 0; k < kHandPoints; ++k) {
                const size_t i = (h ? 112 : 91) + k;
                out.hands[size_t(h)].point[k] = out.body.points[i];
                out.hands[size_t(h)].confidence[k] = out.body.confidence[i];
            }
        out.hasHands = true;
    }
    if (net.settings.track) {
        state.next = out.person ? boxFromKeypoints(out.body.points, out.body.confidence, net.settings.minScore, net.settings.minTrackPoints, net.settings.tensor, net.settings.padding) : CropBox{};
    }
    if (!out.person) { out.body.points.clear(); out.body.confidence.clear(); out.face68.clear(); out.hands = {}; out.hasHands = false; }
    return true;
}

// Options → settings: model, preset, set, decoder (simcc | heatmap), input_width, input_height, simcc_ratio, padding,
// min_score, track (0 / 1), bgr (0 / 1), mean / std ("r,g,b"), backend (cpu | gpu | auto; GPU needs a device given
// in code, the options path stays on the CPU).
inline bool neuralPoseSettingsFromOptions(const EstimatorOptions& o, NeuralPoseSettings& s, std::string* error) {
    std::vector<std::string> sets;
    for (const auto& k : landmarkSets()) sets.push_back(k.id);
    fledge::CaptureWishes w{s.model, s.set.id, int(s.decoder), s.tensor.width, s.tensor.height, s.backend == neural::Backend::Gpu ? 1 : s.backend == neural::Backend::Auto ? 2 : 0,
                            s.simccRatio, s.padding, s.minScore, s.track, s.tensor.bgr, s.tensor.mean, s.tensor.stdev};
    std::string err;
    if (!fledge::readCaptureWishes(o, sets, w, err)) { if (error) *error = err; return false; }
    s.model = w.model;
    if (const LandmarkSet* set = findLandmarkSet(w.set); set && w.set != s.set.id) s.set = *set;
    s.decoder = PoseDecoder(w.decoder);
    s.tensor = {w.width, w.height, w.mean, w.spread, w.bgr};
    s.simccRatio = w.ratio;
    s.padding = w.padding;
    s.minScore = w.least;
    s.track = w.follows;
    s.backend = w.runs == 1 ? neural::Backend::Gpu : w.runs == 2 ? neural::Backend::Auto : neural::Backend::Cpu;
    return true;
}

// Registers the "neural" backend (call once at startup in hosts that link NEMI::neural).
inline void registerNeuralPoseEstimator() {
    registerPoseEstimator("neural", "on-device keypoint network (ONNX through SYNAPSE): RTMPose / RTMW SimCC, ViTPose / HRNet heatmaps",
                          [](PoseEstimator& state, const EstimatorOptions& options, std::string* error) {
                              NeuralPoseSettings settings;
                              if (!neuralPoseSettingsFromOptions(options, settings, error)) return false;
                              neural::NeuralModel model;
                              std::string err;
                              if (!neural::loadOnnxFile(settings.model, model, err)) {
                                  if (error) *error = "pose model: " + err;
                                  return false;
                              }
                              return openNeuralPose(state, model, settings, error);
                          }, estimateNeuralPose);
}

} // namespace nemi::animation::capture
