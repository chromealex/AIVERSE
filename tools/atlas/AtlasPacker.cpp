#include "AtlasPacker.h"

#include <stdexcept>

#include "apps/editor/fledge/Atlas.h"
#include "engine/atlas/AtlasFormat.h"

namespace nemi::atlas {

RowMask writtenMask(const PackItem& item, const PackSettings& s, bool rotated) {
    std::vector<int> rows;
    if (!item.mesh.empty()) meshRows(item.mesh, item.w, item.h, rows);
    rows = fledge::atlasShape(item.w, item.h, rows, s.extrude, rotated);
    return {rows.front(), {rows.begin() + 1, rows.end()}};
}

PackedPages packRects(const std::vector<PackItem>& items, const PackSettings& s) {
    std::vector<fledge::AtlasItem> list;
    std::vector<std::string> clusters, keys;
    std::vector<int> rows, own;
    for (const PackItem& item : items) {
        const int first = int(rows.size());
        if (s.tight && !item.mesh.empty()) {
            meshRows(item.mesh, item.w, item.h, own);
            rows.insert(rows.end(), own.begin(), own.end());
        }
        list.push_back({item.w, item.h, item.allowRotate, first, int(rows.size())});
        clusters.push_back(item.cluster);
        keys.push_back(item.key);
    }
    PackedPages out;
    out.placements.resize(items.size());
    try {
        const auto made = fledge::packAtlas(list, rows, clusters, keys,
                                            {s.maxPage, s.padding, s.extrude, s.align, s.minPage, s.pow2, s.tight});
        for (size_t i = 0; i < made.sizes.size(); i += 2) out.pages.push_back({0, 0, made.sizes[i], made.sizes[i + 1]});
        for (size_t i = 0; i < items.size(); ++i) {
            const auto& at = made.places[i];
            out.placements[i] = {at.page, at.x, at.y, at.turned == 1};
        }
        out.ok = true;
    } catch (const std::runtime_error& e) {
        out.error = e.what();
    }
    return out;
}

} // namespace nemi::atlas
