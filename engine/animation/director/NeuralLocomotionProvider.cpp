// SYNAPSE N5: neural locomotion provider. The network runs in NeuralSession (CPU reference / GPU twin of
// NeuralOps.h); what goes in and comes out for a pose is engine/fledge/neural_walk.fdg. This file reads the clips and files and
// runs the frames (per frame control code, presentation data), outside the GPU twin rule.
#include "engine/animation/director/NeuralLocomotionProvider.h"

#include "ClipBake.h"
#include "engine/data/fledge/FileBytes.h"
#include "engine/neural/OnnxReader.h"
#include "engine/render/PoseCalls.h"

#include <fstream>
#include <sstream>

namespace nemi::neural {
namespace ad = animation::director;

using namespace fledge::detail;

std::string LocomotionSpec::toJson() const {
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_neural_walk_write(GivenTexts(joints), GivenTexts(translationJoints), speedScale))).dump();
}

bool LocomotionSpec::fromJson(const std::string& text, LocomotionSpec& out, std::string& error) {
    try {
        const Paper paper(Json::parse(text));
        const ThreadMemory memory;
        out = {};
        fl_arr_u8 bytes{};
        if (!worked(bytes, error, [&](auto* to) { return nemi_fdg_neural_walk_read(PAPER(paper), to); })) return false;
        Reading r(bytes);
        for (auto* list : {&out.joints, &out.translationJoints}) {
            list->resize(r.count());
            for (std::string& name : *list) name = r.word();
        }
        r.number(out.speedScale);
        return true;
    } catch (const std::exception& e) {
        error = std::string("sidecar: ") + e.what();
        return false;
    }
}

static int findNode(const render::Model& m, const std::string& name) {
    for (size_t i = 0; i < m.nodes.size(); ++i)
        if (m.nodes[i].name == name) return int(i);
    return -1;
}

// The nodes of the joints: first those that turn, then those that move.
static bool resolveSpec(const render::Model& m, const LocomotionSpec& spec, std::vector<int>& joints, std::string& error) {
    GivenTexts nodes;
    for (const auto& n : m.nodes) nodes.list.push_back(given(n.name));
    const ThreadMemory memory;
    fl_arr_int list{};
    if (!worked(list, error, [&](auto* to) { return nemi_fdg_neural_walk_joints(GivenTexts(spec.joints), GivenTexts(spec.translationJoints), nodes, to); })) return false;
    joints.assign(list.ptr, list.ptr + list.len);
    return true;
}

bool locomotionDataset(const render::Model& m, const std::vector<LocomotionClip>& clips, const LocomotionSpec& spec,
                       uint32_t samples, NeuralDataset& out, std::string& error) {
    std::vector<int> joints;
    if (!resolveSpec(m, spec, joints, error)) return false;
    render::Pose bind, pose;
    render::bindPose(m, bind);
    std::vector<float> obs(3), act(spec.outputs());
    uint32_t episode = 0;
    for (const LocomotionClip& c : clips) {
        if (!c.clip || c.clip->duration <= 0) { error = "clip without duration"; return false; }
        for (uint32_t k = 0; k < samples; ++k) {
            const float phase = float(k) / float(samples);
            pose = bind;
            render::sampleClip(*c.clip, phase * c.clip->duration, pose, 1.f);
            const SmallMemory memory;
            nemi_fdg_neural_walk_ask(c.speed, spec.speedScale, phase, items(std::span(obs)));
            nemi_fdg_neural_walk_example(render::rows(pose), render::rows(bind), items(std::span(joints)), int(spec.joints.size()), c.clip->duration, items(std::span(act)));
            if (!out.add(k, uint32_t(episode), episode, 0.f, obs, act)) { error = "dataset row size mismatch"; return false; }
        }
        ++episode;
    }
    return true;
}

static ad::ProviderInfo locomotionInfo() {
    ad::ProviderInfo i;
    i.id = "neural.locomotion";
    i.name = "Neural locomotion (SYNAPSE)";
    i.version = "1";
    i.capabilities.rootPath = true;
    i.capabilities.deterministic = true;
    return i;
}

static bool readText(const std::string& path, std::string& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    out = ss.str();
    return true;
}

static ad::MotionResult generateLocomotion(const std::function<std::string(const std::string&)>& resolve,
                                           const ad::MotionRequest& request, ad::MotionProgress* progress) {
    ad::MotionResult r;
    if (!request.sequence || !request.skeleton) { r.error = "request needs a sequence and a skeleton"; return r; }
    const ad::MotionSequence& s = *request.sequence;
    const render::Model& m = *request.skeleton;
    const size_t frames = s.frameCount();
    if (frames < 2) { r.error = "sequence needs a positive duration and fps"; return r; }
    const std::string modelPath = s.providerParams.getStr("model");
    if (modelPath.empty()) { r.error = "providerParams.model: path of the locomotion model is missing"; return r; }
    const std::string file = resolve ? resolve(modelPath) : modelPath;

    std::string error, sidecar;
    LocomotionSpec spec;
    if (!readText(file + ".json", sidecar) || !LocomotionSpec::fromJson(sidecar, spec, error)) {
        r.error = "providerParams.model: " + (error.empty() ? std::string("sidecar .onnx.json not found") : error);
        return r;
    }
    std::vector<int> joints;
    if (!resolveSpec(m, spec, joints, error)) { r.error = error; return r; }
    NeuralModel graph;
    if (!loadOnnxFile(file, graph, error)) { r.error = "providerParams.model: " + error; return r; }
    if (graph.inputs.size() != 1 || graph.outputs.empty()) { r.error = "locomotion model needs one input and one output"; return r; }
    SessionOptions opt;
    opt.inputShapes.push_back({graph.inputs[0].name, Shape{1, 3}});
    NeuralSession session;
    if (!session.create(graph, opt, error)) { r.error = "locomotion model: " + error; return r; }
    const Shape* outShape = session.outputShape(graph.outputs[0].name);
    if (!outShape || elementCount(*outShape) != spec.outputs()) {
        r.error = "locomotion model output size does not match its sidecar (" + std::to_string(spec.outputs()) + " values)";
        return r;
    }

    int rootBone = -1;
    if (const std::string name = s.providerParams.getStr("rootBone"); !name.empty()) {
        rootBone = findNode(m, name);
        if (rootBone < 0) { r.error = "providerParams.rootBone: bone '" + name + "' not found"; return r; }
    } else {
        for (size_t i = 0; i < m.nodes.size(); ++i)
            if (m.nodes[i].parent < 0) { rootBone = int(i); break; }
    }
    const float fixedSpeed = float(s.providerParams["speed"].toDouble(0.0));
    float phase = float(s.providerParams["phase"].toDouble(0.0));
    const float dt = 1.f / s.fps;

    render::Pose bind, pose;
    render::bindPose(m, bind);
    std::vector<render::Pose> out(frames);
    std::span<float> in = session.input(graph.inputs[0].name);
    for (size_t f = 0; f < frames; ++f) {
        if (progress && progress->cancelled()) { r.cancelled = true; r.error = "cancelled"; return r; }
        const float t = s.frameTime(f);
        float speed = fixedSpeed;
        if (s.root.enabled && s.root.path.built()) {
            const float a = std::max(0.f, t - dt * .5f), b = std::min(s.duration, t + dt * .5f);
            speed = b > a ? (ad::rootDistanceAt(s.root, s.duration, b) - ad::rootDistanceAt(s.root, s.duration, a)) / (b - a) : 0.f;
        }
        {
            const SmallMemory memory;
            nemi_fdg_neural_walk_ask(speed, spec.speedScale, phase, items(in));
        }
        if (!session.run()) { r.error = "locomotion model: " + session.lastError(); return r; }
        std::span<const float> y = session.output(graph.outputs[0].name);
        pose = bind;
        const SmallMemory memory;
        const float rate = nemi_fdg_neural_walk_take(items(y), items(std::span(joints)), int(spec.joints.size()), render::rows(pose));
        if (s.root.enabled && rootBone >= 0) {
            const ad::RootSample root = ad::sampleRoot(s, t);
            nemi_fdg_neural_walk_lead(render::rows(pose), render::rows(bind), rootBone, render::given(root.position), root.yaw);
        }
        out[f] = pose;
        phase = nemi_fdg_neural_walk_on(phase, rate, dt);
        if (progress) progress->set(float(f + 1) / float(frames));
    }
    r.clip = ad::posesToClip(s.name, s.duration, s.fps, m, bind, out);
    r.notifies = s.notifies;
    r.ok = true;
    return r;
}

void registerNeuralMotionProviders(ad::MotionProviderRegistry& registry,
                                   std::function<std::string(const std::string&)> resolve) {
    registry.add(locomotionInfo(), [resolve = std::move(resolve)](const ad::MotionRequest& request, ad::MotionProgress* progress) {
        return generateLocomotion(resolve, request, progress);
    });
}

} // namespace nemi::neural
