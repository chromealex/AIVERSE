#include "UiKit.h"
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
using namespace detail;

namespace {

UiPalette palette(const Palette& made) {
    static_assert(sizeof(UiPalette) == sizeof(Palette));
    UiPalette out;
    std::memcpy(&out, &made, sizeof out);
    return out;
}

} // namespace

UiPalette uiPalette(std::string_view style) {
    const EditorMemory memory;
    Palette made{};
    need(nemi_editor_fdg_ui_palette(given(style), &made));
    return palette(made);
}

UiPalette uiDesign(uint32_t seed) {
    const EditorMemory memory;
    return palette(nemi_editor_fdg_ui_design(seed));
}

std::vector<uint8_t> uiControl(const UiPalette& palette, std::string_view name, int w, int h, int scale) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_ui_control(value(palette), given(name), w, h, scale));
}

std::string uiDesignWords(const UiPalette& palette) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_ui_design_words(value(palette)));
}

UiSheetWords uiSheetWords(bool expanded, int scale) {
    const EditorMemory memory;
    auto words = texts(nemi_editor_fdg_ui_sheet_words(expanded, scale));
    return {std::move(words[0]), std::move(words[1])};
}

std::vector<uint8_t> uiSheet(const UiPalette& palette, bool expanded, int scale) {
    std::vector<uint8_t> px(size_t(kUiSheetWidth * scale) * size_t(uiSheetHeight(expanded) * scale) * 4);
    bool more = true;
    for (int i = 0; more; ++i) {
        const EditorMemory memory;
        more = nemi_editor_fdg_ui_sheet_draw(items(std::span(px)), value(palette), expanded, scale, i);
    }
    return px;
}

std::vector<uint8_t> uiPainted(Pixels art, std::string_view name, bool resource, int w, int h, int scale, bool cool, Paint accent) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_ui_painted(items(art.px), art.w, art.h, given(name), resource, w, h, scale, cool, value(accent)));
}

std::vector<uint8_t> uiSign(std::string_view name, Paint paint) {
    const EditorMemory memory;
    fl_arr_u8 made{};
    need(nemi_editor_fdg_ui_sign(given(name), value(paint), &made));
    return copiedAs<uint8_t>(made);
}

std::vector<UiPicture> cutUiSheet(Pixels sheet, int rows, int columns) {
    const EditorMemory memory;
    fl_arr_u8 made{};
    need(nemi_editor_fdg_ui_cut(items(sheet.px), sheet.w, sheet.h, rows, columns, &made));
    std::vector<UiPicture> out;
    const uint8_t* at = made.ptr;
    for (int i = 0; i < rows * columns; ++i) {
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

void showUiState(std::span<uint8_t> px, std::string_view state) {
    const EditorMemory memory;
    nemi_editor_fdg_ui_state(items(px), given(state));
}

void dyeUiPicture(Canvas to, const UiDyes& dyes) {
    const EditorMemory memory;
    nemi_editor_fdg_ui_dye(items(to.px), to.w, to.h, value(dyes));
}

std::vector<uint8_t> uiPlate(int w, int h, int scale, bool flat, Paint paint, Paint rim) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_ui_plate(w, h, scale, flat, value(paint), value(rim)));
}

UiComponent uiComponent(const JsonRows& asked, const UiSources& from, int scale) {
    const EditorMemory memory;
    const fl_arr_u8 words = items(std::span(reinterpret_cast<const uint8_t*>(asked.texts.data()), asked.texts.size()));
    const fl_arr_int spots{const_cast<int32_t*>(&asked.rows.data()->kind), int64_t(asked.rows.size() * 4)};
    UiComponent out;
    fl_arr_int size{};
    need(nemi_editor_fdg_ui_component_size(words, spots, value(from.accent), scale, &size));
    out.image.w = size.ptr[0];
    out.image.h = size.ptr[1];
    out.image.px.resize(size_t(out.image.w) * size_t(out.image.h) * 4);
    fl_arr_u8 made{};
    need(nemi_editor_fdg_ui_component(words, spots, items(from.frame.px), items(from.button.px), value(from.accent), value(from.base), value(from.trim),
                                      from.painted, from.flat, scale, items(std::span(out.image.px)), out.image.w, out.image.h, &made));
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
    out.document = written();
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

} // namespace nemi::fledge
