#include "engine/animation/fledge/Sections.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
constexpr size_t kMostMarks = 4096;
static_assert(sizeof(MontagePart) == sizeof(::MontagePart) && offsetof(MontagePart, first) == offsetof(::MontagePart, first));
static_assert(sizeof(MontageNow) == sizeof(::MontageNow) && offsetof(MontageNow, speed) == offsetof(::MontageNow, speed) && offsetof(MontageNow, active) == offsetof(::MontageNow, active));
static_assert(sizeof(MontageMark) == sizeof(::MontageMark) && offsetof(MontageMark, key) == offsetof(::MontageMark, key));
static_assert(sizeof(FaceRule) == sizeof(::FaceRule) && offsetof(FaceRule, adds) == offsetof(::FaceRule, adds));
}

std::string montageFault(const std::vector<std::string>& names, std::span<const MontagePart> parts, std::span<const float> clips, std::span<const float> times,
                         std::span<const uint8_t> named) {
    const ThreadMemory memory;
    return text(nemi_fdg_montage_fault(GivenTexts(names), items(parts), items(clips), items(times), items(named)));
}

MontageFault goMontage(std::span<const MontagePart> parts, std::span<const float> times, MontageNow& now, float seconds, std::vector<MontageMark>& passed) {
    thread_local std::vector<MontageMark> room(kMostMarks);
    int many = 0;
    const ThreadMemory memory;
    const auto fault = nemi_fdg_montage_go(items(parts), items(times), items(std::span(&now, 1)), seconds, items(std::span(room)), items(std::span(&many, 1)));
    passed.assign(room.begin(), room.begin() + many);
    return MontageFault(fault);
}

float montageWeight(const MontagePart& part, float time, float blendIn, float blendOut) { return nemi_fdg_montage_weight(value(part), time, blendIn, blendOut); }

void faceShapes(std::span<const FaceRule> rules, std::span<const float> told, std::span<float> smooth, std::span<float> shape, bool fresh, float seconds, float weight) {
    const SmallMemory memory;
    nemi_fdg_face_rig_shapes(items(rules), items(told), items(smooth), items(shape), fresh, seconds, weight);
}

} // namespace nemi::fledge
