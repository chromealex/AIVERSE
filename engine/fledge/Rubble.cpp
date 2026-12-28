#include "Rubble.h"
#include "Call.h"

namespace nemi::fledge {
using detail::ThreadMemory;
using detail::copiedAs;
using detail::items;
using detail::value;

bool soundRubbleRules(const RubbleRules& rules) {
    const ThreadMemory memory;
    return nemi_fdg_rubble_rules(value(rules));
}
bool soundRubbleBody(Ints body) {
    const ThreadMemory memory;
    return nemi_fdg_rubble_body(items(body));
}
bool soundRubbleTurn(Ints turn) {
    const ThreadMemory memory;
    return nemi_fdg_rubble_turn(items(turn));
}
bool soundRubbleBox(Ints box) {
    const ThreadMemory memory;
    return nemi_fdg_rubble_box(items(box));
}
std::array<int32_t, 9> rubbleMatrix(int32_t x, int32_t y, int32_t z, int32_t w) {
    const ThreadMemory memory;
    const auto m = nemi_fdg_rubble_matrix(x, y, z, w);
    std::array<int32_t, 9> out;
    static_assert(sizeof out == sizeof m);
    std::memcpy(&out, &m, sizeof out);
    return out;
}
void rubbleAround(std::span<int32_t> turn, int32_t x, int32_t y, int32_t z) {
    const ThreadMemory memory;
    nemi_fdg_rubble_around(items(turn), x, y, z);
}
void rotateRubble(std::span<int32_t> turn, int32_t x, int32_t y, int32_t z) {
    const ThreadMemory memory;
    nemi_fdg_rubble_rotate(items(turn), x, y, z);
}
void fallRubble(std::span<int32_t> body, std::span<int32_t> turn, const RubbleRules& rules) {
    const ThreadMemory memory;
    nemi_fdg_rubble_fall(items(body), items(turn), value(rules));
}
void stepRubble(std::span<int32_t> bodies, std::span<int32_t> turns, Ints boxes, const RubbleRules& rules) {
    const ThreadMemory memory;
    nemi_fdg_rubble_tick(items(bodies), items(turns), items(boxes), value(rules));
}

std::vector<uint32_t> blastHits(Ints chunks, Ints blasts) {
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_blast_hits(items(chunks), items(blasts)));
}
bool soundBearing(const BearingGraph& g) {
    const ThreadMemory memory;
    return nemi_fdg_bearing_sound(items(g.mass), items(g.anchor), items(g.first), items(g.beside), items(g.height), items(g.box));
}
void bearingLoads(const BearingGraph& g, bool shared, std::span<uint32_t> level, std::span<uint32_t> parent, std::span<uint32_t> load) {
    const ThreadMemory memory;
    nemi_fdg_bearing_loads(items(g.mass), items(g.anchor), items(g.first), items(g.beside), items(g.height), shared, items(level), items(parent), items(load));
}
std::vector<uint32_t> bearingBending(const BearingGraph& g, const BearingLoads& l) {
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_bearing_bending(items(g.mass), items(g.first), items(g.beside), items(g.height), items(g.box), items(l.level), items(l.parent), items(l.load)));
}
std::vector<uint32_t> bearingShares(const BearingGraph& g, const BearingLoads& l, std::span<uint8_t> carries) {
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_bearing_shares(items(g.mass), items(g.first), items(g.beside), items(g.height), items(l.level), items(l.parent), items(l.load), items(carries)));
}

bool soundSplit(int32_t grid, Ints weights, Ints sites) {
    const ThreadMemory memory;
    return nemi_fdg_split_sound(grid, items(weights), items(sites));
}
void splitChunk(int32_t grid, Ints weights, Ints sites, std::span<uint32_t> labels, std::span<uint32_t> cells, std::span<uint32_t> contacts) {
    const ThreadMemory memory;
    nemi_fdg_split(grid, items(weights), items(sites), items(labels), items(cells), items(contacts));
}
std::vector<int32_t> chunkSites(uint64_t key, int32_t grid, int32_t many, Ints focus, int32_t radius) {
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_split_sites(key, grid, many, items(focus), radius));
}
std::vector<double> solidBox(Solid low, Solid high) {
    const ThreadMemory memory;
    return copiedAs<double>(nemi_fdg_solid_box(items(low), items(high)));
}
std::vector<double> solidFromMesh(std::span<const float> points, Counts triangles) {
    const ThreadMemory memory;
    return copiedAs<double>(nemi_fdg_solid_from_mesh(items(points), items(triangles)));
}
std::vector<double> clipSolid(Solid solid, Solid normal, double distance, bool cut) {
    const ThreadMemory memory;
    return copiedAs<double>(nemi_fdg_solid_clip(items(solid), items(normal), distance, cut));
}
std::vector<double> solidCells(Solid solid, Solid sites) {
    const ThreadMemory memory;
    return copiedAs<double>(nemi_fdg_solid_cells(items(solid), items(sites)));
}
std::vector<double> markSolidCuts(Solid piece, Solid whole, double near) {
    const ThreadMemory memory;
    return copiedAs<double>(nemi_fdg_solid_cuts(items(piece), items(whole), near));
}
double solidVolume(Solid solid) {
    const ThreadMemory memory;
    return nemi_fdg_solid_volume(items(solid));
}
void solidMesh(Solid solid, double scale, std::span<float> points, std::span<float> normals, std::span<float> uvs, std::span<uint32_t> outside,
               std::span<uint32_t> inside) {
    const ThreadMemory memory;
    nemi_fdg_solid_mesh(items(solid), scale, items(points), items(normals), items(uvs), items(outside), items(inside));
}
} // namespace nemi::fledge
