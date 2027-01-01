// Calls of view_planet.fdg.
#include "ViewPlanet.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::copiedAs;
using detail::items;
using detail::value;
using render::float3;

namespace {
static_assert(sizeof(float3) == sizeof(::vec3) && sizeof(OrbVertex) == sizeof(::OrbPoint) && offsetof(OrbVertex, duv) == offsetof(::OrbPoint, s));
static_assert(sizeof(OrbPiece) == sizeof(::OrbPiece) && offsetof(OrbPiece, high) == offsetof(::OrbPiece, high));
static_assert(sizeof(OrbRelief) == sizeof(::OrbRelief) && offsetof(OrbRelief, seed) == offsetof(::OrbRelief, seed));

fl_arr_int numbers(const OrbAreas& areas) { return {const_cast<int32_t*>(&areas[0].x0), 24}; }
fl_arr_u32 pixelsOf(std::span<uint8_t> bytes) { return {reinterpret_cast<uint32_t*>(bytes.data()), int64_t(bytes.size() / 4)}; }
float3 out(::vec3 v) { return {v.x, v.y, v.z}; }
} // namespace

void orbCorners(const OrbGround& g, std::span<const Real> edges, std::span<const int16_t> corners) {
    const ThreadMemory memory;
    detail::pick<Real>(nemi_fdg_orb_ways, nemi_fdg_orb_ways_float)(g.cells, items(edges), items(g.ways));
    nemi_fdg_orb_corners(g.cells, g.radius, items(g.ways), items(g.heights), items(g.normals), items(g.same), items(corners));
}

void orbRenewCorners(const OrbGround& g, std::span<const int16_t> corners, const OrbAreas& changed) {
    const ThreadMemory memory;
    nemi_fdg_orb_renew_corners(g.cells, g.radius, items(g.ways), items(g.heights), items(g.normals), items(corners), numbers(changed));
}

void orbFine(const OrbGround& fine, const OrbGround& corners, const OrbSource& from, const OrbAreas* changed) {
    const ThreadMemory memory;
    nemi_fdg_orb_fine(fine.cells, fine.k, fine.radius, items(fine.ways), items(fine.heights), items(fine.normals), items(fine.same), items(corners.ways),
                      items(corners.heights), from.k, items(from.heights), items(from.flags), value(from.relief), changed ? numbers(*changed) : fl_arr_int{});
}

bool orbTaken(const OrbGround& fine, std::span<const int16_t> heights, OrbAreas& changed) {
    const ThreadMemory memory;
    return nemi_fdg_orb_taken(fine.cells, fine.k, fine.radius, items(fine.ways), items(fine.heights), items(fine.normals), items(fine.same), items(heights),
                              numbers(changed));
}

ViewSpan orbSpan(std::span<const float> heights, ViewSpan from) {
    const SmallMemory memory;
    nemi_fdg_orb_span(items(heights), {&from.low, 2});
    return from;
}

float3 orbWay(int cells, int face, float a, float b) {
    const SmallMemory memory;
    return out(nemi_fdg_orb_way(cells, face, a, b));
}

OrbSpot orbSpot(int cells, float3 way) {
    const SmallMemory memory;
    const auto s = nemi_fdg_orb_spot(cells, value(way));
    return {s.face, s.a, s.b};
}

float orbHeight(int cells, int k, std::span<const float> heights, float3 way) {
    const SmallMemory memory;
    return nemi_fdg_orb_height(cells, k, items(heights), value(way));
}

float3 orbNormal(int cells, int k, float radius, std::span<const float> heights, float3 way) {
    const SmallMemory memory;
    return out(nemi_fdg_orb_normal(cells, k, radius, items(heights), value(way)));
}

float orbHit(int cells, int k, float radius, std::span<const float> heights, float3 from, float3 way, float highest, float sea) {
    const SmallMemory memory;
    return nemi_fdg_orb_hit(cells, k, radius, items(heights), value(from), value(way), highest, sea);
}

void orbPicture(const OrbGround& g, std::span<uint8_t> pixels, int face, ViewArea points) {
    const SmallMemory memory;
    nemi_fdg_orb_picture(g.cells, g.k, g.radius, items(g.heights), items(g.normals), pixelsOf(pixels), face, value(points));
}

OrbPiece orbPiece(const OrbGround& g, int face, int x0, int y0, int wide) {
    const SmallMemory memory;
    const auto p = nemi_fdg_orb_piece(g.cells, g.k, g.radius, items(g.ways), items(g.heights), face, x0, y0, wide);
    return {out(p.center), out(p.dir), p.size, p.turn, p.low, p.high};
}

OrbColours orbColours(const OrbLook& look, int cells, int k, int face, int i, int j) {
    const SmallMemory memory;
    const auto c = nemi_fdg_orb_colours(cells, k, items(look.flags), items(std::span(look.kinds)), items(std::span(look.materials)), look.moon, face, i, j);
    return {c.r, c.g, c.b, c.mix};
}

OrbMesh orbMesh(const OrbGround& g, const OrbLook& look, int face, int x0, int y0, int wide, int step, const OrbPiece& middle, float sea) {
    const SmallMemory memory;
    static thread_local std::vector<OrbVertex> points;
    static thread_local std::vector<uint32_t> corners;
    const size_t side = size_t(wide / step + 2), most = side * side + 16 * side;
    if (points.size() < most) points.resize(most);
    if (corners.size() < most * 6) corners.resize(most * 6);
    int32_t told[3]{};
    nemi_fdg_orb_mesh(g.cells, g.k, g.radius, items(g.ways), items(g.heights), items(g.normals), items(look.flags), items(std::span(look.kinds)),
                      items(std::span(look.materials)), look.moon, face, x0, y0, wide, step, value(middle), sea, items(std::span(points)),
                      items(std::span(corners)), {told, 3});
    return {std::span(points).first(size_t(told[0])), std::span(corners).first(size_t(told[1])), told[2] != 0};
}

std::vector<int32_t> orbAround(int w, int base, int cells, int r) {
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_orb_around(w, base, cells, r));
}

void orbBlur(std::span<const uint8_t> was, std::span<uint8_t> field, std::span<const int32_t> around, int w, int base, int cells, int r) {
    const ThreadMemory memory;
    nemi_fdg_orb_blur(items(was), items(field), items(around), w, base, cells, r);
}

} // namespace nemi::fledge
