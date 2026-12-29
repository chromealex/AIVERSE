#include "AppIcons.h"
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
using namespace detail;

namespace {

fl_arr_u8 textsOf(const JsonRows& rows) { return items(std::span(reinterpret_cast<const uint8_t*>(rows.texts.data()), rows.texts.size())); }
fl_arr_int spotsOf(const JsonRows& rows) { return {const_cast<int32_t*>(&rows.rows.data()->kind), int64_t(rows.rows.size() * 4)}; }

std::vector<IconFile> files(std::string_view platform, std::string_view program, bool back, bool single, bool inside) {
    const EditorMemory memory;
    const auto names = texts(nemi_editor_fdg_app_icon_files(given(platform), given(program), back, single, inside));
    const fl_arr_int rows = nemi_editor_fdg_app_icon_rows(given(platform), back, single, inside);
    std::vector<IconFile> out;
    for (size_t i = 0; i < names.size(); ++i) out.push_back({names[i], rows.ptr[3 * i], rows.ptr[3 * i + 1], rows.ptr[3 * i + 2]});
    return out;
}

} // namespace

AppIcons appIcons(const JsonRows& game) {
    const EditorMemory memory;
    AppIcons out;
    fl_arr_IconLook looks{};
    need(nemi_editor_fdg_app_icon_looks(textsOf(game), spotsOf(game), &looks));
    for (int64_t i = 0; i < looks.len; ++i) {
        const auto& l = looks.ptr[i];
        out.looks.push_back({l.padding, l.margin, l.corner, {l.colour.r, l.colour.g, l.colour.b, l.colour.a}, l.has_colour, l.opaque, l.circle});
    }
    fl_arr_str images{};
    need(nemi_editor_fdg_app_icon_images(textsOf(game), spotsOf(game), &images));
    out.images = texts(images);
    return out;
}

std::vector<uint8_t> drawnIcon(Pixels from, int size, const AppIconLook& l) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_app_icon_drawn(items(from.px), from.w, from.h, size,
                                                            {l.padding, l.margin, l.corner, value(l.paint), l.hasPaint, l.opaque, l.circle}));
}

std::vector<IconFile> iconFiles(std::string_view platform, std::string_view program, bool back, bool single) {
    return files(platform, program, back, single, false);
}

std::vector<IconFile> iconParts(std::string_view platform) { return files(platform, "", false, false, true); }

std::string iconText(std::string_view what, const std::vector<std::string>& words, Paint paint, bool back, bool single) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_app_icon_text(given(what), GivenTexts(words), value(paint), back, single));
}

std::vector<IconUse> iconUses(const std::vector<std::string>& images) {
    const EditorMemory memory;
    const auto pairs = texts(nemi_editor_fdg_app_icon_uses(GivenTexts(images)));
    std::vector<IconUse> out;
    for (size_t i = 0; i + 1 < pairs.size(); i += 2) out.push_back({pairs[i], pairs[i + 1]});
    return out;
}

std::vector<std::string> iconIssues(const IconUse& use, int w, int h) {
    const EditorMemory memory;
    return texts(nemi_editor_fdg_app_icon_issues(given(use.path), given(use.key), w, h));
}

std::vector<ShownIcon> shownIcons() {
    const EditorMemory memory;
    const auto names = texts(nemi_editor_fdg_app_icon_preview_texts());
    const fl_arr_int rows = nemi_editor_fdg_app_icon_preview_rows();
    std::vector<ShownIcon> out;
    for (size_t i = 0; i < names.size() / 2; ++i) {
        const int32_t* row = rows.ptr + 5 * i;
        out.push_back({names[2 * i], names[2 * i + 1], row[0], row[1], row[2], row[3], row[4]});
    }
    return out;
}

std::vector<uint8_t> iconSheet(const std::vector<std::string>& labels, std::span<const int32_t> sizes, std::vector<int32_t>& places) {
    const EditorMemory memory;
    places.assign(2 + 2 * sizes.size(), 0);
    return copiedAs<uint8_t>(nemi_editor_fdg_app_icon_sheet(GivenTexts(labels), items(sizes), items(std::span<int32_t>(places))));
}

} // namespace nemi::fledge
