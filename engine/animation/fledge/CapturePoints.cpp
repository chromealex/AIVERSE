// The points that the usual networks find in a picture, as joints: engine/fledge/capture_file.fdg.
#include "engine/animation/capture/LandmarkSets.h"
#include "engine/animation/fledge/FileBytes.h"

namespace nemi::animation::capture {
namespace {
using namespace fledge::detail;

constexpr size_t kFrame = 1 + 4 * kCaptureJointCount;      // numbers of a frame: all but its flags
constexpr size_t kHands = sizeof(HandFrame) / sizeof(float);
static_assert(offsetof(CaptureFrame, flags) == kFrame * sizeof(float) && kHands == 2 * 84);

::Basis basisOf(CaptureSpace space, int high, const LandmarkBasis& b) {
    ::Basis out{};
    out.scale = b.scale;
    out.high = high;
    out.image = space == CaptureSpace::Image;
    out.turn_y = b.flipY;
    out.turn_z = b.flipZ;
    return out;
}

Items points(const std::vector<float3>& p) { return {const_cast<float3*>(p.data()), p.size() * 3, sizeof(float)}; }

} // namespace

const std::vector<LandmarkSet>& landmarkSets() {
    static const std::vector<LandmarkSet> sets = [] {
        const ThreadMemory memory;
        Reading r(nemi_fdg_capture_file_sets());
        std::vector<LandmarkSet> out(r.count());
        for (LandmarkSet& s : out) {
            s.id = r.word();
            s.name = r.word();
            s.pointCount = size_t(r.number<int32_t>());
            r.count();
            for (LandmarkSource& m : s.map) {
                m.count = uint8_t(r.count());
                for (size_t i = 0; i < m.count; ++i) m.index[i] = int16_t(r.number<int32_t>());
            }
        }
        return out;
    }();
    return sets;
}

CaptureFrame toCaptureFrame(const LandmarkSet& set, const LandmarkFrame& raw, CaptureSpace space, int imageHeight, const LandmarkBasis& basis) {
    CaptureFrame f;
    std::array<int32_t, kCaptureJointCount> counts{};
    std::array<int32_t, 4 * kCaptureJointCount> from{};
    size_t many = 0;
    for (size_t j = 0; j < kCaptureJointCount; ++j) {
        counts[j] = set.map[j].count;
        for (size_t i = 0; i < set.map[j].count; ++i) from[many++] = set.map[j].index[i];
    }
    const ThreadMemory memory;
    nemi_fdg_capture_file_joints(items(std::span(counts)), items(std::span(from).first(many)), points(raw.points), items(std::span(raw.confidence)),
                                 basisOf(space, imageHeight, basis), Items{&f, kFrame, sizeof(float)});
    f.time = raw.time;
    return f;
}

HandFrame handsFromWholeBody(const std::vector<float3>& at, const std::vector<float>& confidence, CaptureSpace space, int imageHeight, bool flipY, bool flipZ, float scale) {
    HandFrame h{};
    const ThreadMemory memory;
    nemi_fdg_capture_file_hands(points(at), items(std::span(confidence)), basisOf(space, imageHeight, {flipY, flipZ, scale}), Items{&h, kHands, sizeof(float)});
    return h;
}

} // namespace nemi::animation::capture
