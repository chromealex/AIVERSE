#include "engine/world/fledge/WorldTiles.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <cstddef>
#include <memory>

namespace nemi::fledge {
using detail::items;
using detail::SmallMemory;
using detail::ThreadMemory;
using terraweave::kWorldLimitCm;
using terraweave::RectCm;

namespace {
fl_arr_long flat(std::span<const RectCm> areas) {
    static_assert(sizeof(RectCm) == 4 * sizeof(int64_t) && offsetof(RectCm, minZ) == 8 && offsetof(RectCm, maxX) == 16);
    return {const_cast<int64_t*>(reinterpret_cast<const int64_t*>(areas.data())), int64_t(4 * areas.size())};
}
std::vector<RectCm> rects(const fl_arr_long& from) {
    std::vector<RectCm> out(size_t(from.len / 4));
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), from.ptr, out.size() * sizeof(RectCm));
    return out;
}
std::span<const Real> numbers(std::span<const world::Bounds> boxes) {
    static_assert(sizeof(world::Bounds) == 6 * sizeof(Real));
    return {reinterpret_cast<const Real*>(boxes.data()), 6 * boxes.size()};
}
::vec3 vec(render::float3 v) { return {v.x, v.y, v.z}; }
} // namespace

bool goodAreas(std::span<const RectCm> areas) {
    const SmallMemory memory;
    return nemi_fdg_chunk_good(flat(areas), kWorldLimitCm);
}
std::vector<RectCm> tidyAreas(std::span<const RectCm> areas) {
    const ThreadMemory memory;
    return rects(nemi_fdg_chunk_tidy(flat(areas)));
}
std::vector<RectCm> tileArea(world::Cell cell, int32_t side) {
    const ThreadMemory memory;
    return rects(nemi_fdg_chunk_piece(cell.x, cell.z, side, kWorldLimitCm));
}
std::vector<RectCm> coveredGround(std::span<const world::Bounds> boxes, int64_t x, int64_t z) {
    const ThreadMemory memory;
    return rects(detail::pick<Real>(nemi_fdg_chunk_covered, nemi_fdg_chunk_covered_float)(items(numbers(boxes)), x, z, kWorldLimitCm));
}
std::vector<int32_t> heightsCm(std::span<const Real> heights) {
    const SmallMemory memory;
    std::vector<int32_t> out(heights.size());
    detail::pick<Real>(nemi_fdg_chunk_heights, nemi_fdg_chunk_heights_float)(items(heights), items(std::span(out)));
    return out;
}
std::vector<int64_t> tileCornersCm(int32_t side, uint32_t count) {
    const ThreadMemory memory;
    return detail::copiedAs<int64_t>(detail::pick<Real>(nemi_fdg_chunk_corners, nemi_fdg_chunk_corners_float)(side, int32_t(count)));
}
void groundMesh(std::span<render::ModelVertex> triangles, float scale, float u, float v) {
    static_assert(sizeof(render::ModelVertex) == 15 * sizeof(float) && offsetof(render::ModelVertex, nrm) == 12 && offsetof(render::ModelVertex, uv) == 24);
    const SmallMemory memory;
    nemi_fdg_chunk_ground({reinterpret_cast<float*>(triangles.data()), int64_t(15 * triangles.size())}, scale, u, v);
}
render::mat4 placedModel(render::float3 place, render::float3 degrees, render::float3 scale) {
    const SmallMemory memory;
    return std::bit_cast<render::mat4>(nemi_fdg_chunk_put(vec(place), vec(degrees), vec(scale)));
}
bool staysOnTile(const render::mat4& at, render::float3 low, render::float3 high, float side, float overhang) {
    const SmallMemory memory;
    return nemi_fdg_chunk_stays(std::bit_cast<::mat4>(at), vec(low), vec(high), side, overhang);
}
bool regionThere(std::span<const std::pair<world::Cell, bool>> pieces, int32_t side, double x0, double z0, double x1, double z1) {
    std::vector<int32_t> cells;
    const std::unique_ptr<bool[]> there(new bool[pieces.size()]);
    cells.reserve(2 * pieces.size());
    for (size_t i = 0; i < pieces.size(); ++i) cells.push_back(pieces[i].first.x), cells.push_back(pieces[i].first.z), there[i] = pieces[i].second;
    const SmallMemory memory;
    return nemi_fdg_chunk_region(items(std::span(cells)), {there.get(), int64_t(pieces.size())}, side, x0, z0, x1, z1);
}
} // namespace nemi::fledge
