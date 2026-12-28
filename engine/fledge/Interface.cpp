// The interface (engine/ui) over ui_colour.fdg, ui_patch.fdg, ui_touch.fdg and ui_reader.fdg.
#include "Call.h"
#include "engine/ui/UiColor.h"
#include "engine/ui/UiPatch.h"
#include "engine/ui/UiScreenReader.h"
#include "engine/ui/UiTouchScroll.h"

namespace nemi::ui {
using fledge::detail::given;
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;

float srgbToLinear(float c) {
    const SmallMemory memory;
    return nemi_fdg_ui_linear(c);
}
float linearToSrgb(float l) {
    const SmallMemory memory;
    return nemi_fdg_ui_encoded(l);
}
void premultiplyLinearSrgb8(uint8_t* rgba, size_t pixels) {
    const ThreadMemory memory;
    nemi_fdg_ui_premultiply({rgba, int64_t(pixels * 4)});
}

namespace patch {
static_assert(sizeof(Layout) == 16 * sizeof(int) && sizeof(Quad) == 8 * sizeof(float));
static fl_arr_int cuts(const Layout& l) { return {const_cast<int*>(&l.outer.x), 16}; }
static Rect rect(const auto& r) { return {r.x, r.y, r.w, r.h}; }

Mode mode(std::string_view name) {
    const ThreadMemory memory;
    const int found = nemi_fdg_ui_patch_mode(given(name));
    return found < 0 ? Mode::Invalid : Mode(found);
}
bool Layout::valid() const {
    const ThreadMemory memory;
    return nemi_fdg_ui_patch_sound(cuts(*this));
}
std::vector<Cell> Layout::cells(int width, int height, float density) const {
    const ThreadMemory memory;
    const auto list = nemi_fdg_ui_patch_cells(cuts(*this), width, height, density);
    std::vector<Cell> out;
    for (int64_t i = 0; i < list.len; ++i) {
        const auto& c = list.ptr[i];
        out.push_back({c.column, c.row, rect(c.from), rect(c.to), c.unit});
    }
    return out;
}
std::vector<Quad> Layout::quads(std::array<Mode, 3> modes, float pictureWidth, float pictureHeight, int width, int height, float density) const {
    const ThreadMemory memory;
    int32_t kinds[] = {int(modes[0]), int(modes[1]), int(modes[2])};
    float picture[] = {pictureWidth, pictureHeight};
    const auto list = nemi_fdg_ui_patch_quads(cuts(*this), {kinds, 3}, {picture, 2}, width, height, density);
    std::vector<Quad> out(size_t(list.len / 8));
    if (!out.empty()) std::memcpy(out.data(), list.ptr, out.size() * sizeof(Quad));
    return out;
}
std::vector<int> samples(Mode mode, int extent, int source, float scale) {
    const ThreadMemory memory;
    return fledge::detail::copiedAs<int>(nemi_fdg_ui_patch_samples(int(mode), extent, source, scale));
}
} // namespace patch

std::string roleWord(std::string_view role, std::string_view lang) {
    const ThreadMemory memory;
    return fledge::detail::text(nemi_fdg_ui_role(given(role), given(lang)));
}
std::string describeNode(const UiNodeInfo& n, std::string_view lang) {
    const ThreadMemory memory;
    uint8_t flags[] = {n.checkable, n.checked, n.disabled, n.password};
    return fledge::detail::text(nemi_fdg_ui_describe(given(n.role), given(n.name), given(n.value), given(n.description), n.level, {flags, 4}, given(lang)));
}
std::string collapse(std::string_view text) {
    const ThreadMemory memory;
    return fledge::detail::text(nemi_fdg_ui_collapse(given(text)));
}

static_assert(sizeof(TouchScrollConfig) == 8 * sizeof(float));
#define TOUCH {&cfg_.slop, 8}, items(std::span(words_)), items(std::span(now_)), items(std::span(times_)), items(std::span(spots_))
bool TouchScroll::begin(double t) {
    const SmallMemory memory;
    return nemi_fdg_ui_touch_begin(TOUCH, t);
}
TouchScroll::Vec TouchScroll::move(float dx, float dy, double t) {
    const SmallMemory memory;
    Vec way;
    nemi_fdg_ui_touch_move(TOUCH, dx, dy, t, {&way.x, 2});
    return way;
}
bool TouchScroll::end(double t) {
    const SmallMemory memory;
    return nemi_fdg_ui_touch_end(TOUCH, t);
}
TouchScroll::Vec TouchScroll::step(float dt) {
    const SmallMemory memory;
    Vec way;
    nemi_fdg_ui_touch_step(TOUCH, dt, {&way.x, 2});
    return way;
}
} // namespace nemi::ui
