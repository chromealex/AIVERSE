#include "MapTiles.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::span<const uint8_t> of) { // only read
    return {const_cast<uint8_t*>(of.data()), int64_t(of.size())};
}
} // namespace

std::vector<MapTile> mapTiles(const GridShape& shape, std::span<const uint8_t> cells, std::span<const uint8_t> before, uint8_t usual) {
    const EditorMemory memory;
    auto all = texts(nemi_editor_fdg_tiles_of(bytes(cells), shape.w, shape.h, shape.size, bytes(before), usual));
    std::vector<MapTile> out;
    out.reserve(all.size() / 2);
    for (size_t i = 0; i + 1 < all.size(); i += 2) out.push_back({std::move(all[i]), std::move(all[i + 1])});
    return out;
}

bool mapGridFits(int64_t w, int64_t h, int64_t size, int64_t usual) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_tiles_fit(w, h, size, usual);
}

std::string putMapTiles(const GridShape& shape, std::span<uint8_t> cells, std::span<const MapTile> tiles) {
    std::vector<fl_str> names, contents;
    for (const auto& tile : tiles) {
        names.push_back(given(tile.name));
        contents.push_back(given(tile.text));
    }
    const EditorMemory memory;
    return text(nemi_editor_fdg_tiles_put(bytes(cells), shape.w, shape.h, shape.size, items(std::span(names)), items(std::span(contents))));
}

} // namespace nemi::fledge
