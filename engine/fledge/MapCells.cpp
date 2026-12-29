// Calls of map_cells.fdg.
#include "MapCells.h"
#include "Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::items;
using detail::pick;
using detail::value;

void mapLook(const MapCells& m, MapWalker who, MapArea p, std::span<const int32_t> cells, std::span<uint8_t> open, std::span<uint8_t> ramp) {
    const SmallMemory memory;
    nemi_fdg_map_look(m.w, items(m.flags), items(m.blocked), items(m.slope), who.body, who.steep, who.rock, p[0], p[1], p[2], p[3], items(cells), items(open), items(ramp));
}
void mapRoom(const MapCells& m, int32_t steep, std::span<const int32_t> beside, std::span<uint8_t> room) {
    const ThreadMemory memory;
    nemi_fdg_map_room_round(m.w, items(m.flags), items(m.blocked), items(m.slope), steep, items(beside), items(room));
}
void mapRoom(const MapCells& m, int32_t steep, MapArea p, std::span<uint8_t> room) {
    const SmallMemory memory;
    nemi_fdg_map_room_in(m.w, items(m.flags), items(m.blocked), items(m.slope), steep, p[0], p[1], p[2], p[3], items(room));
}
void mapHeights(int32_t w, int32_t h, std::span<const int16_t> corner, Real step, std::span<uint16_t> slope, std::span<int8_t> level) {
    const SmallMemory memory;
    pick<Real>(nemi_fdg_map_heights, nemi_fdg_map_heights_float)(w, h, items(corner), value(step), items(slope), items(level));
}

} // namespace nemi::fledge
