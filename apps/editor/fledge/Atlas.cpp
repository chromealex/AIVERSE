#include "Atlas.h"
#include "Call.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdlib>
#include <cstring>

namespace nemi::fledge {
using namespace detail;

AtlasPages packAtlas(std::span<const AtlasItem> list, std::span<const int32_t> rows, std::span<const std::string> clusters,
                     std::span<const std::string> keys, const AtlasSettings& settings) {
    if (clusters.size() != list.size() || keys.size() != list.size()) throw std::runtime_error("Atlas items without names");
    std::vector<fl_str> groups, names;
    for (const auto& c : clusters) groups.push_back(given(c));
    for (const auto& k : keys) names.push_back(given(k));
    const EditorMemory memory;
    fl_arr_int made{};
    need(nemi_editor_fdg_atlas_pack(items(list), items(rows), items(std::span(groups)), items(std::span(names)), value(settings), &made));
    AtlasPages out;
    const int32_t* at = made.ptr + 1;
    out.sizes.assign(at, at + 2 * size_t(made.ptr[0]));
    at += out.sizes.size();
    for (size_t i = 0; i < list.size(); ++i, at += 4) out.places.push_back({at[0], at[1], at[2], at[3]});
    return out;
}

std::vector<int32_t> atlasShape(int w, int h, std::span<const int32_t> rows, int extrude, bool turned) {
    const EditorMemory memory;
    return copiedAs<int32_t>(nemi_editor_fdg_atlas_shape(w, h, items(rows), extrude, turned));
}

std::vector<float> atlasOutline(std::span<const uint8_t> alpha, int w, int h, int corners, double saving, int units) {
    if (w <= 0 || h <= 0 || alpha.size() / size_t(w) != size_t(h)) return {};
    const EditorMemory memory;
    return copiedAs<float>(nemi_editor_fdg_atlas_outline(items(alpha), w, h, corners, saving, units));
}

double polygonArea(std::span<const float> polygon) {
    const EditorMemory memory;
    return nemi_editor_fdg_atlas_area(items(polygon));
}

namespace {
Items letters(const JsonRows& of) { return items(std::span(reinterpret_cast<const uint8_t*>(of.texts.data()), of.texts.size())); }
fl_arr_int spots(const JsonRows& of) { return {const_cast<int32_t*>(&of.rows.data()->kind), int64_t(of.rows.size() * 4)}; }
// Four bytes of a picture as one number.
Items pixels(std::span<const uint8_t> rgba) { return {const_cast<uint8_t*>(rgba.data()), rgba.size() / 4, 4}; }

std::vector<AtlasSheet> sheets(const fl_arr_str& lines) {
    std::vector<AtlasSheet> out(size_t(lines.len));
    for (size_t i = 0; i < out.size(); ++i) {
        const std::string line = text(lines.ptr[i]);
        char* rest = nullptr;
        out[i].wide = int32_t(std::strtol(line.c_str(), &rest, 10));
        out[i].tall = int32_t(std::strtol(rest, &rest, 10));
        out[i].path = rest + 1;
    }
    return out;
}
} // namespace

AtlasNumbers atlasNumbers(const JsonRows& atlas, std::string_view profile) {
    const EditorMemory memory;
    fl_arr_int made{};
    need(nemi_editor_fdg_atlas_config(letters(atlas), spots(atlas), given(profile), &made));
    AtlasNumbers out;
    std::memcpy(&out, made.ptr, sizeof out);
    return out;
}

std::vector<AtlasProps> atlasProps(const JsonRows& rules, std::span<const std::string> paths, std::span<const uint8_t> grids, bool trim) {
    std::vector<fl_str> names(paths.size());
    std::transform(paths.begin(), paths.end(), names.begin(), [](const std::string& s) { return given(s); });
    std::vector<int32_t> numbers(paths.size() * 12);
    const EditorMemory memory;
    const fl_arr_str texts = nemi_editor_fdg_atlas_props(letters(rules), spots(rules), items(std::span(names)), items(grids), trim, items(std::span(numbers)));
    std::vector<AtlasProps> out(paths.size());
    for (size_t i = 0; i < out.size(); ++i) {
        std::string* to[4] = {&out[i].group, &out[i].kind, &out[i].solidKey, &out[i].clearKey};
        for (size_t k = 0; k < 4; ++k) *to[k] = text(texts.ptr[4 * i + k]);
        std::memcpy(&out[i].noAtlas, &numbers[12 * i], 12 * sizeof(int32_t));
    }
    return out;
}

std::vector<AtlasSheet> atlasSheets(const JsonRows& document) {
    const EditorMemory memory;
    return sheets(nemi_editor_fdg_atlas_sheets(letters(document), spots(document)));
}

std::vector<AtlasSheet> atlasSheets(std::string_view text) {
    const EditorMemory memory;
    return sheets(nemi_editor_fdg_atlas_sheets_of(items(std::span(reinterpret_cast<const uint8_t*>(text.data()), text.size()))));
}

AtlasSeen atlasSeen(std::span<const uint8_t> rgba, int w, int h, bool trim) {
    const EditorMemory memory;
    std::array<int32_t, 5> out{};
    nemi_editor_fdg_atlas_seen(pixels(rgba), w, h, trim, items(std::span(out)));
    return std::bit_cast<AtlasSeen>(out);
}

void atlasDraw(std::span<uint8_t> page, int wide, std::span<const uint8_t> rgba, int w, int h, const AtlasPlace& at, int more) {
    const EditorMemory memory;
    nemi_editor_fdg_atlas_draw(pixels(page), wide, pixels(rgba), w, h, at.x, at.y, at.turned != 0, more);
}

void atlasDraw(std::span<uint8_t> page, int wide, std::span<const uint8_t> rgba, int w, int h, const AtlasPlace& at, std::span<const int32_t> shape) {
    const EditorMemory memory;
    nemi_editor_fdg_atlas_draw_shape(pixels(page), wide, pixels(rgba), w, h, at.x, at.y, at.turned != 0, items(shape));
}

std::string atlasPageName(std::string_view group) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_atlas_page_name(given(group)));
}

} // namespace nemi::fledge
