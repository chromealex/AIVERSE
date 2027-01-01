#include "engine/animation/fledge/Capture.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
constexpr size_t kFrame = 112; // numbers of a frame, FRAME in capture_track.fdg
Items numbers(CaptureFrames f) { return {f.data, f.count * kFrame, sizeof(float)}; }
Items marks(CaptureFrames f) { return {f.data, f.count * kFrame * sizeof(float), 1}; }
Items ints(std::span<const int> list) { return items(list); }
static_assert(sizeof(render::NodePose) == 74 * sizeof(float)); // ROW in pose.fdg
Items rows(const render::Pose& p) { return items(std::span(p)); }
}

#define FRAMES(f) numbers(f), marks(f)

void cleanCapture(CaptureFrames f, const CaptureCleanRules& r, std::span<float, 2> shaking, std::span<float> bones, std::span<int32_t, 3> counts) {
    const ThreadMemory memory;
    nemi_fdg_capture_clean(FRAMES(f), value(r), items(shaking), items(bones), items(counts));
}
void smoothCapture(CaptureFrames f, const CaptureCleanRules& r) {
    const ThreadMemory memory;
    nemi_fdg_capture_smooth(FRAMES(f), value(r));
}
void followCapture(void* states, CaptureFrames f, float seconds, const CaptureCleanRules& r) {
    const SmallMemory memory;
    constexpr size_t words = 26 * 7;
    nemi_fdg_capture_follow(Items{states, words, sizeof(float)}, Items{states, words * sizeof(float), 1}, FRAMES(f), seconds, value(r));
}
void captureBones(CaptureFrames f, float least, std::span<float> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_bones(FRAMES(f), least, items(to));
}
void evenCapture(CaptureFrames f, std::span<const float> bones, float least) {
    const ThreadMemory memory;
    nemi_fdg_capture_even(FRAMES(f), items(bones), least);
}

void usualBones(float height, std::span<float> to) {
    const SmallMemory memory;
    nemi_fdg_capture_usual_bones(height, items(to));
}
float captureScale(CaptureFrames f, std::span<const float> bones, float least, float slack) {
    const SmallMemory memory;
    return nemi_fdg_capture_scale(FRAMES(f), items(bones), least, slack);
}
std::string liftCapture(CaptureFrames f, const CaptureLiftRules& r, std::span<const float> known, std::span<float, 3> told) {
    const ThreadMemory memory;
    return text(nemi_fdg_capture_lift(FRAMES(f), value(r), items(known), items(told)));
}

int captureGround(CaptureFrames f, const CaptureFeetRules& r, std::span<float, 4> to) {
    const ThreadMemory memory;
    return nemi_fdg_capture_ground(FRAMES(f), value(r), items(to));
}
void captureStands(CaptureFrames f, const CaptureFeetRules& r, bool byHips, CaptureMarks left, CaptureMarks right) {
    const ThreadMemory memory;
    nemi_fdg_capture_stands(FRAMES(f), value(r), byHips, items(left), items(right));
}
float captureSlide(CaptureFrames f, CaptureSeen left, CaptureSeen right) {
    const SmallMemory memory;
    return nemi_fdg_capture_slide(FRAMES(f), items(left), items(right));
}
void captureReach(std::span<render::float3, 3> leg, render::float3 target) {
    const SmallMemory memory;
    nemi_fdg_capture_reach(items(leg), value(target));
}
void captureHolds(CaptureFrames f, CaptureSeen left, CaptureSeen right, float ease, std::span<float> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_holds(FRAMES(f), items(left), items(right), ease, items(to));
}
void holdCapture(CaptureFrames f, CaptureSeen left, CaptureSeen right, const CaptureFeetRules& r) {
    const ThreadMemory memory;
    nemi_fdg_capture_hold(FRAMES(f), items(left), items(right), value(r));
}
void captureFeet(CaptureFrames f, const CaptureFeetRules& r, int wish, CaptureMarks left, CaptureMarks right, std::span<float, 7> plane, std::span<int32_t, 3> counts) {
    const ThreadMemory memory;
    nemi_fdg_capture_feet(FRAMES(f), value(r), wish, items(left), items(right), items(plane), items(counts));
}

#define SKELETON(s) rows((s).rest), ints((s).parents), ints((s).order), ints((s).nodes), items((s).world), items((s).turns), items((s).body)

std::string captureRoles(const std::vector<std::string>& names, std::span<const int> parents, const std::vector<std::string>& wanted, std::span<int> nodes) {
    const ThreadMemory memory;
    GivenTexts a(names), b(wanted);
    return text(nemi_fdg_capture_roles(a, items(parents), b, items(nodes)));
}
bool captureRest(const CaptureSkeletonRow& s, float& leg) {
    const ThreadMemory memory;
    return nemi_fdg_capture_rest(SKELETON(s), items(std::span(&leg, 1)));
}
void solveCapture(const CaptureSkeletonRow& s, CaptureFrames f, float scale, float least, render::float3 origin, int way, std::span<render::quat> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_solve(SKELETON(s), FRAMES(f), scale, least, value(origin), way, items(to));
}
float captureLeg(CaptureFrames f, float least) {
    const ThreadMemory memory;
    return nemi_fdg_capture_leg(FRAMES(f), least);
}
void captureFindFingers(const std::vector<std::string>& names, std::span<const int> firsts, std::span<const int> children, int hand, std::span<int> to) {
    const ThreadMemory memory;
    GivenTexts a(names);
    nemi_fdg_capture_find_fingers(a, items(firsts), items(children), hand, items(to));
}
void captureFingers(render::Pose& pose, std::span<const int> parents, std::span<const int> order, std::span<const render::mat4> rest, std::span<const int, 2> hands,
                    std::span<const int, 30> chains, std::span<const int, 2> seen, std::span<const float> points) {
    const SmallMemory memory;
    nemi_fdg_capture_fingers(rows(pose), items(parents), items(order), items(rest), items(hands), items(chains), items(seen), items(points));
}
void captureFingerRows(std::span<const int> parents, std::span<const render::mat4> rest, std::span<const int, 2> hands, std::span<const int, 30> chains,
                       std::span<std::array<float, 4>, 128> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_finger_rows(items(parents), items(rest), items(hands), items(chains), items(to));
}
bool captureUsable(std::span<const float> points, int side, float least) {
    const SmallMemory memory;
    return nemi_fdg_capture_usable(items(points), side, least);
}

void captureFace(std::span<const float> points, CaptureSeen seen, std::span<float> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_face(items(points), items(seen), items(to));
}
void captureFaceMeasure(std::span<const float> points, std::span<float, 7> to) {
    const SmallMemory memory;
    nemi_fdg_capture_face_measure(items(points), items(to));
}
void captureFaceStill(std::span<const float> measures, std::span<float, 5> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_face_still(items(measures), items(to));
}
void captureFaceChannels(std::span<const float, 7> measures, std::span<const float, 5> still, std::span<float> to) {
    const SmallMemory memory;
    nemi_fdg_capture_face_channels(items(measures), items(still), items(to));
}
void captureFaceSmooth(std::span<float> frames, float half) {
    const ThreadMemory memory;
    nemi_fdg_capture_face_smooth(items(frames), half);
}
void captureFaceSample(std::span<const float> frames, float now, std::span<float> to) {
    const SmallMemory memory;
    nemi_fdg_capture_face_sample(items(frames), now, items(to));
}

#define PICTURE(p) items((p).pixels), (p).wide, (p).high, (p).turn

void captureCrop(const CapturePicture& p, std::span<const float, 4> part, int wide, int high, std::span<const float, 3> mean, std::span<const float, 3> spread, bool blueFirst,
                 std::span<float> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_crop(PICTURE(p), items(part), wide, high, items(mean), items(spread), blueFirst, items(to));
}
float captureColour(const CapturePicture& p, float x, float y, int which) {
    const SmallMemory memory;
    return nemi_fdg_capture_colour(PICTURE(p), x, y, which);
}
void captureMaps(std::span<const float> maps, int many, int high, int wide, int netWide, int netHigh, std::span<float> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_maps(items(maps), many, high, wide, netWide, netHigh, items(to));
}
void captureLines(std::span<const float> columns, std::span<const float> rows, int many, int wide, int high, float ratio, std::span<float> to) {
    const ThreadMemory memory;
    nemi_fdg_capture_lines(items(columns), items(rows), many, wide, high, ratio, items(to));
}
void captureFit(std::span<float, 4> part, float shape, float more) {
    const SmallMemory memory;
    nemi_fdg_capture_fit(items(part), shape, more);
}
void captureAround(std::span<const float> points, std::span<const float> sure, float least, int fewest, float shape, float more, std::span<float, 4> to) {
    const SmallMemory memory;
    nemi_fdg_capture_around(items(points), items(sure), least, fewest, shape, more, items(to));
}

} // namespace nemi::fledge
