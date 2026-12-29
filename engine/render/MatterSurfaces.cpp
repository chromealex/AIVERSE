// Skins of matter that changes its shape: calls engine/fledge/matter_skins.fdg for HeatSurface.h and GroundSurface.h.
#include "engine/render/GroundSurface.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::render {
using namespace fledge::detail;
namespace {
auto corners(std::span<MeshVertex> list) { return items(std::span(reinterpret_cast<SolidCorner*>(list.data()), list.size())); }
} // namespace

float3 heatColour(uint32_t rgb) { return std::bit_cast<float3>(nemi_fdg_skin_light(int32_t(rgb & 0xffffff))); }

void heatSurface(const heat::HeatField& f, HeatSurface& out) {
    for (auto& p : out.parts) p.clear();
    const ThreadMemory memory;
    const auto field = [&](auto call, auto... more) { return call(value(f.config()), items(f.laws()), items(f.matter()), items(f.energies()), items(f.airTemperature()), more...); };
    std::array<int32_t, HeatSurface::Count> sides{};
    field(nemi_fdg_skin_heat_sides, items(std::span(sides)));
    size_t all = 0;
    for (int32_t n : sides) all += size_t(n);
    if (!all) return;
    // Kept from frame to frame: hot matter gets a new skin several times a second.
    thread_local std::vector<MeshVertex> points;
    thread_local std::vector<uint32_t> triangles;
    if (points.size() < all * 4) points.resize(all * 4), triangles.resize(all * 6);
    std::array<int32_t, HeatSurface::Count * 2> used{};
    field(nemi_fdg_skin_heat, items(std::span(sides)), corners(std::span(points).first(all * 4)), items(std::span(triangles).first(all * 6)), items(std::span(used)));
    size_t from = 0;
    for (size_t k = 0; k < out.parts.size(); from += size_t(sides[k++])) {
        const size_t n = size_t(used[k * 2]), m = size_t(used[k * 2 + 1]);
        const auto room = out.parts[k].grow(n, m);
        std::copy_n(points.begin() + std::ptrdiff_t(from * 4), n, room.vertices.begin());
        std::copy_n(triangles.begin() + std::ptrdiff_t(from * 6), m, room.indices.begin());
    }
}

void groundTile(const ground::GroundField& f, int tx, int tz, MeshBuilder& out) {
    const auto [w, d] = f.config().size;
    const auto size = nemi_fdg_skin_tile_size(w, d, tx, tz);
    const int32_t first = int32_t(out.vertexCount());
    const auto room = out.grow(size_t(size.corners), size_t(size.sides));
    const auto& m = f.material();
    const ThreadMemory memory;
    nemi_fdg_skin_tile(w, d, f.config().cell, m.stiff, int32_t(m.colour), int32_t(m.packedColour), items(f.heights()), items(f.tops()), tx, tz, first, corners(room.vertices), items(room.indices));
}

void softBodySurface(const ground::SoftBody& b, MeshBuilder& out) {
    const auto [x, y, z] = b.config().cells;
    const auto size = nemi_fdg_skin_body_size(x, y, z);
    const int32_t first = int32_t(out.vertexCount());
    const auto room = out.grow(size_t(size.corners), size_t(size.sides));
    const auto points = b.points();
    const ThreadMemory memory;
    nemi_fdg_skin_body(x, y, z, items(std::span(points.data()->data(), points.size() * 3)), int32_t(b.material().colour), first, corners(room.vertices), items(room.indices));
}

} // namespace nemi::render
