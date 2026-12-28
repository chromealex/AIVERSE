#include "Atlas.h"
#include "Call.h"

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

} // namespace nemi::fledge
