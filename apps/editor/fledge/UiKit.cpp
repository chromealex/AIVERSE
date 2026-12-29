#include "UiKit.h"
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
using namespace detail;

namespace {

fl_arr_u8 words(const JsonRows& all) { return items(std::span(reinterpret_cast<const uint8_t*>(all.texts.data()), all.texts.size())); }
fl_arr_int spots(const JsonRows& all) { return {const_cast<int32_t*>(&all.rows.data()->kind), int64_t(all.rows.size() * 4)}; }

} // namespace

std::string uiPackPlan(const JsonRows& recipe, uint32_t chance) {
    const EditorMemory memory;
    fl_str made{};
    need(nemi_editor_fdg_ui_pack_plan(words(recipe), spots(recipe), chance, &made));
    return text(made);
}

void uiPackDraw(const JsonRows& recipe, uint32_t chance, int place, Pixels art, Canvas to) {
    const EditorMemory memory;
    need(nemi_editor_fdg_ui_pack_draw(words(recipe), spots(recipe), chance, place, items(art.px), art.w, art.h, items(to.px), to.w, to.h));
}

UiComponent uiPackControl(const JsonRows& recipe, uint32_t chance, Pixels frame, Pixels button, Canvas to) {
    const EditorMemory memory;
    fl_arr_u8 made{};
    need(nemi_editor_fdg_ui_pack_control(words(recipe), spots(recipe), chance, items(frame.px), frame.w, frame.h, items(button.px), button.w, button.h,
                                         items(to.px), to.w, to.h, &made));
    UiComponent out;
    const uint8_t *at = made.ptr, *end = made.ptr + made.len;
    const auto number = [&] {
        const int v = at[0] | at[1] << 8 | at[2] << 16 | at[3] << 24;
        at += 4;
        return v;
    };
    const auto written = [&] {
        const auto size = size_t(number());
        at += size;
        return std::string(reinterpret_cast<const char*>(at - size), size);
    };
    out.styles = written();
    out.manifest = written();
    while (at != end) {
        UiPicture& p = out.parts.emplace_back();
        p.w = number();
        p.h = number();
        const size_t size = size_t(p.w) * size_t(p.h) * 4;
        p.px.assign(at, at + size);
        at += size;
    }
    return out;
}

int uiGalleryArt(int place) { return nemi_editor_fdg_ui_gallery_art(place); }

void uiGalleryDraw(int place, Pixels art, Canvas to) {
    const EditorMemory memory;
    nemi_editor_fdg_ui_gallery_draw(place, items(art.px), art.w, art.h, items(to.px));
}

std::vector<UiPicture> cutUiSheet(Pixels sheet, int number) {
    const EditorMemory memory;
    fl_arr_u8 made{};
    need(nemi_editor_fdg_ui_cut(items(sheet.px), sheet.w, sheet.h, number, &made));
    std::vector<UiPicture> out;
    for (const uint8_t *at = made.ptr, *end = made.ptr + made.len; at != end;) {
        UiPicture& one = out.emplace_back();
        one.w = at[0] | at[1] << 8;
        one.h = at[2] | at[3] << 8;
        at += 4;
        const size_t size = size_t(one.w) * size_t(one.h) * 4;
        one.px.assign(at, at + size);
        at += size;
    }
    return out;
}

std::string uiPackWords(const std::vector<std::string>& given) {
    const EditorMemory memory;
    fl_str made{};
    need(nemi_editor_fdg_ui_pack_words(GivenTexts(given), &made));
    return text(made);
}

std::string uiPackUsage() {
    const EditorMemory memory;
    return text(nemi_editor_fdg_ui_pack_usage());
}

} // namespace nemi::fledge
