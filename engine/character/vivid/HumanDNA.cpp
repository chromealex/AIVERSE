// In Fledge: engine/fledge/people_dna.fdg.
#include "HumanDNA.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
struct Lists {
    float numbers[103];
    int64_t whole[5];
    std::vector<std::string> texts;
};
// Calls f(numbers, count) for the numbers of each part in the order of the list.
template <class Dna, class F> void eachPart(Dna& d, F&& f) {
    static_assert(sizeof(HumanAnatomy) == 17 * sizeof(float) && sizeof(HumanSkin) == 11 * sizeof(float) && sizeof(HumanEyes) == 10 * sizeof(float));
    f(&d.anatomy.heightMeters, 17);
    f(&d.skin.melanin, 8), f(d.skin.melaninColor.data(), 3);
    f(&d.eyes.irisRadius, 7), f(d.eyes.irisColor.data(), 3);
    f(&d.groom.lengthMeters, 10), f(d.groom.color.data(), 3);
    f(d.expressionRest.data(), 52);
}
Lists lists(const HumanDNA& d) {
    Lists out;
    float* at = out.numbers;
    eachPart(d, [&](const float* from, size_t n) { at = std::copy(from, from + n, at); });
    const int64_t whole[] = {d.version, d.seed, d.groom.guideCount, d.groom.segments, d.rig.revision};
    std::copy(whole, whole + 5, out.whole);
    out.texts = {d.id, d.displayName, d.rig.rootBone, d.rig.headBone, d.rig.jawBone, d.rig.leftEyeBone, d.rig.rightEyeBone};
    out.texts.insert(out.texts.end(), d.rig.optionalBones.begin(), d.rig.optionalBones.end());
    return out;
}
HumanDNA person(const Lists& from, const fl_arr_str& texts) {
    HumanDNA d;
    const float* at = from.numbers;
    eachPart(d, [&](float* to, size_t n) { std::copy(at, at + n, to), at += n; });
    uint32_t* const whole[] = {&d.version, &d.seed, &d.groom.guideCount, &d.groom.segments, &d.rig.revision};
    for (int i = 0; i < 5; ++i) *whole[i] = uint32_t(from.whole[i]);
    std::string* const names[] = {&d.id, &d.displayName, &d.rig.rootBone, &d.rig.headBone, &d.rig.jawBone, &d.rig.leftEyeBone, &d.rig.rightEyeBone};
    for (int i = 0; i < 7; ++i) *names[i] = text(texts.ptr[i]);
    for (int64_t i = 7; i < texts.len; ++i) d.rig.optionalBones.push_back(text(texts.ptr[i]));
    return d;
}
void need(int failed) {
    if (failed != 0) throw std::invalid_argument(nemi_fdg_error());
}
} // namespace

void HumanDNA::validate() const {
    Lists l = lists(*this);
    const ThreadMemory memory;
    need(nemi_fdg_dna_check(view(l.numbers), items(std::span(l.whole)), GivenTexts(l.texts)));
}
Json HumanDNA::toJson() const {
    Lists l = lists(*this);
    const ThreadMemory memory;
    fl_str out{};
    need(nemi_fdg_dna_write(view(l.numbers), items(std::span(l.whole)), GivenTexts(l.texts), &out));
    return Json::parse(text(out));
}
HumanDNA HumanDNA::fromJson(const Json& source) {
    Lists l = lists({});
    const std::string from = source.dump(-1);
    const ThreadMemory memory;
    fl_arr_str out{};
    need(nemi_fdg_dna_read(given(from), view(l.numbers), items(std::span(l.whole)), GivenTexts(l.texts), &out));
    return person(l, out);
}
HumanDNA HumanDNA::preset(std::string_view id) {
    Lists l = lists({});
    const ThreadMemory memory;
    fl_arr_str out{};
    need(nemi_fdg_dna_preset(given(id), view(l.numbers), items(std::span(l.whole)), GivenTexts(l.texts), &out));
    return person(l, out);
}
} // namespace nemi::vivid
