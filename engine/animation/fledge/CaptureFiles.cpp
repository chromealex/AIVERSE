// Motion from video as files: engine/fledge/capture_file.fdg.
#include "engine/animation/capture/FaceJson.h"
#include "engine/animation/capture/LandmarkJson.h"
#include "engine/animation/fledge/FileBytes.h"

namespace nemi::animation::capture {
namespace {
using namespace fledge::detail;

constexpr size_t kFrame = 1 + 4 * kCaptureJointCount;      // numbers of a frame in a file: all but its flags
constexpr size_t kHands = sizeof(HandFrame) / sizeof(float);
static_assert(offsetof(CaptureFrame, flags) == kFrame * sizeof(float) && kHands == 2 * 84);

template <size_t N> GivenTexts names(const std::array<const char*, N>& list) {
    GivenTexts out;
    for (const char* s : list) out.list.push_back(given(s));
    return out;
}

} // namespace

LandmarkImportResult parseLandmarkJson(const Json& doc, const LandmarkImportOptions& opt) {
    LandmarkImportResult out;
    Writing wish;
    wish.number(opt.fps);
    wish.number(int32_t(opt.space ? *opt.space == CaptureSpace::Image : -1));
    wish.number(int32_t(opt.imageWidth));
    wish.number(int32_t(opt.imageHeight));
    wish.flag(opt.basis.flipY);
    wish.flag(opt.basis.flipZ);
    wish.number(opt.basis.scale);
    const ThreadMemory memory;
    const Paper paper(doc);
    fl_arr_u8 bytes{};
    if (!worked(bytes, out.error, [&](auto* to) { return nemi_fdg_capture_file_read(PAPER(paper), names(kCaptureJointNames), wish.items(), to); })) return out;
    Reading r(bytes);
    CaptureTrack& t = out.track;
    out.detected = r.word();
    t.source = r.word();
    t.space = r.flag() ? CaptureSpace::Image : CaptureSpace::World;
    t.handSpace = r.flag() ? CaptureSpace::Image : CaptureSpace::World;
    r.number(t.fps);
    t.imageWidth = r.number<int32_t>();
    t.imageHeight = r.number<int32_t>();
    const auto frames = r.floats(), hands = r.floats();
    t.frames.resize(frames.size() / kFrame);
    for (size_t i = 0; i < t.frames.size(); ++i) std::memcpy(static_cast<void*>(&t.frames[i]), &frames[i * kFrame], kFrame * sizeof(float));
    t.hands.resize(hands.size() / kHands);
    if (!hands.empty()) std::memcpy(static_cast<void*>(t.hands.data()), hands.data(), hands.size() * sizeof(float));
    out.ok = true;
    return out;
}

Json toJson(const CaptureTrack& t) {
    Writing w;
    w.word("");
    w.word(t.source);
    w.flag(t.space == CaptureSpace::Image);
    w.flag(t.handSpace == CaptureSpace::Image);
    w.number(t.fps);
    w.number(int32_t(t.imageWidth));
    w.number(int32_t(t.imageHeight));
    std::vector<float> frames(t.frames.size() * kFrame);
    for (size_t i = 0; i < t.frames.size(); ++i) std::memcpy(&frames[i * kFrame], &t.frames[i], kFrame * sizeof(float));
    w.floats(frames.data(), frames.size());
    w.floats(reinterpret_cast<const float*>(t.hands.data()), t.hands.size() * kHands);
    const ThreadMemory memory;
    return Json::parse(text(need<fl_str>([&](auto* to) { return nemi_fdg_capture_file_write(w.items(), names(kCaptureJointNames), to); })));
}

Json handFrameJson(const HandFrame& frame) {
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_capture_file_write_hands(Items{const_cast<HandFrame*>(&frame), kHands, sizeof(float)})));
}

FaceImportResult parseFaceJson(const Json& doc, float fps) {
    FaceImportResult out;
    const ThreadMemory memory;
    const Paper paper(doc);
    fl_arr_u8 bytes{};
    out.track.fps = fps;
    if (!worked(bytes, out.error, [&](auto* to) { return nemi_fdg_capture_file_read_face(PAPER(paper), names(kFaceChannelNames), fps, to); })) return out;
    Reading r(bytes);
    out.detected = out.track.source = r.word();
    r.number(out.track.fps);
    const auto frames = r.floats();
    out.track.frames.resize(frames.size() * sizeof(float) / sizeof(FaceCaptureFrame));
    std::memcpy(static_cast<void*>(out.track.frames.data()), frames.data(), out.track.frames.size() * sizeof(FaceCaptureFrame));
    out.ok = true;
    return out;
}

Json toJson(const FaceTrack& t) {
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_capture_file_write_face(items(t.numbers()), names(kFaceChannelNames), t.fps)));
}

} // namespace nemi::animation::capture
