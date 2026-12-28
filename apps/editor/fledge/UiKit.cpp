#include "UiKit.h"
#include "Call.h"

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

std::vector<std::string> uiResources() {
    const EditorMemory memory;
    return texts(nemi_editor_fdg_ui_resources());
}

std::vector<uint8_t> uiResource(const UiPalette& palette, int resource, int scale) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_ui_resource(value(palette), resource, scale));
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

void shadeUiPicture(Canvas to, std::string_view name, bool cool, bool resource, Paint accent) {
    const EditorMemory memory;
    nemi_editor_fdg_ui_shade(items(to.px), to.w, to.h, given(name), cool, resource, value(accent));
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

} // namespace nemi::fledge
