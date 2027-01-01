#include "Atlas.h"
#include "Call.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <deque>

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

AtlasDrawing drawAtlases(const JsonRows& rules, std::span<const AtlasSource> sources, const AtlasSettings& settings, const AtlasLimits& limits,
                         const std::function<AtlasPixels(size_t)>& read, const std::function<uint8_t*(int, int)>& page) {
    std::vector<fl_str> paths;
    std::vector<int32_t> sheets;
    for (const auto& s : sources) {
        paths.push_back(given(s.path));
        sheets.insert(sheets.end(), {s.sheet, s.wide, s.tall});
    }
    struct Host {
        const std::function<AtlasPixels(size_t)>& read;
        const std::function<uint8_t*(int, int)>& page;
        AtlasPixels open;
        std::deque<std::string> names;
    } host{read, page, {}, {}};
    const auto size = [](void* to, int32_t i) {
        Host& h = *static_cast<Host*>(to);
        h.open = h.read(size_t(i));
        return int64_t(h.open.w) << 32 | int64_t(h.open.h);
    };
    const auto opened = [](void* to) -> void* { return const_cast<uint8_t*>(static_cast<Host*>(to)->open.rgba); };
    const auto room = [](void* to, int32_t w, int32_t h) -> void* { return static_cast<Host*>(to)->page(w, h); };
    const auto tell = [](void* to, fl_str name) { static_cast<Host*>(to)->names.push_back(text(name)); };
    const EditorMemory memory;
    fl_arr_long made{};
    need(nemi_editor_fdg_atlas_build(letters(rules), spots(rules), items(std::span(paths)), items(std::span(sheets)), value(settings), limits.trim,
                                     limits.mostTexture, limits.mipLevels, {size, &host}, {opened, &host}, {room, &host}, {tell, &host}, &made));
    const int64_t* at = made.ptr;
    const auto next = [&] { return int(*at++); };
    const auto name = [&] {
        std::string first = std::move(host.names.front());
        host.names.pop_front();
        return first;
    };
    AtlasDrawing out;
    out.candidates = next();
    out.copies = next();
    out.gpuBefore = *at++;
    int counts[7]; // warnings, left out, groups, pages, textures, sheets, used
    for (int& n : counts) n = next();
    for (int i = 0; i < counts[0]; ++i) out.warnings.push_back(name());
    for (int i = 0; i < counts[1]; ++i) {
        auto path = name();
        out.leftOut.push_back({std::move(path), name(), next()});
    }
    for (int i = 0; i < counts[2]; ++i, at += 5)
        out.groups.push_back({name(), int(at[0]), int(at[1]), int(at[2]), uint64_t(at[3]), uint64_t(at[4])});
    for (int i = 0; i < counts[3]; ++i, at += 4) {
        auto group = name();
        out.pages.push_back({std::move(group), name(), at[2] != 0, at[3] != 0});
    }
    for (int i = 0; i < counts[4]; ++i) {
        AtlasDrawing::Texture t{name(), int(at[0]), int(at[1]), int(at[2]), int(at[3]), int(at[4]), int(at[5]), int(at[6]), int(at[7]), int(at[8]), at[9] != 0, {}};
        const int64_t corners = at[10];
        at += 11;
        for (int64_t k = 0; k < corners; ++k) t.mesh.push_back(float(*at++) / 16.0f);
        out.textures.push_back(std::move(t));
    }
    for (int i = 0; i < counts[5]; ++i, at += 4) out.sheets.push_back({name(), int(at[0]), int(at[1]), int(at[2]), int(at[3])});
    for (int i = 0; i < counts[6]; ++i) out.used.push_back(next());
    return out;
}

} // namespace nemi::fledge
