#include "engine/animation/fledge/Sections.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <stdexcept>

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

bool montagePossible(const std::string& slot, size_t sections, float blendIn, float blendOut) {
    return nemi_fdg_montage_possible(detail::given(slot), int32_t(std::min<size_t>(sections, 1u << 30)), blendIn, blendOut);
}

MontageFile readMontage(const render::Model& model, const Json& document) {
    const ThreadMemory memory;
    JsonRows given;
    given.add(document);
    GivenTexts names;
    std::vector<int32_t> parents;
    for (const auto& n : model.nodes) names.list.push_back(detail::given(n.name)), parents.push_back(n.parent);
    MontageFile out;
    float blends[2]{};
    if (nemi_fdg_montage_read(
            items(std::span(reinterpret_cast<const uint8_t*>(given.texts.data()), given.texts.size())), items(std::span(given.rows)), names, items(std::span(parents)),
            {[](void* m, fl_str name) { return static_cast<const render::Model*>(m)->findClip(text(name)); }, const_cast<render::Model*>(&model)}, items(std::span(blends)),
            {[](void* to, fl_str name, int32_t clip, float begin, float end, int32_t next) {
                 static_cast<MontageFile*>(to)->sections.push_back({text(name), clip, next, begin, end, {}});
             }, &out},
            {[](void* to, fl_str name, float time) { static_cast<MontageFile*>(to)->sections.back().marks.push_back({text(name), time}); }, &out},
            {[](void* to, fl_str slot) { static_cast<MontageFile*>(to)->slot = text(slot); }, &out}, &out.mask))
        throw std::invalid_argument(nemi_fdg_error());
    out.blendIn = blends[0], out.blendOut = blends[1];
    return out;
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
