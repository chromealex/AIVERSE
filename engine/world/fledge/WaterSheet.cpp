#include "engine/world/fledge/WaterSheet.h"
#include "engine/fledge/Call.h"
#include "engine/world/nereid/NereidCascades.h"
#include "engine/world/nereid/NereidWaterSurfaceMesh.h"

namespace nemi::fledge {
using namespace lib::nereid;
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::items;

static void keepFace(void* user, TreeFace f) {
    auto& corners = *static_cast<std::vector<uint32_t>*>(user);
    corners.insert(corners.end(), {uint32_t(f.a), uint32_t(f.b), uint32_t(f.c)});
}
static void keepPart(void* user, SheetPart p) {
    static_cast<std::vector<WaterTileRange>*>(user)->push_back(
        {uint32_t(p.first), uint32_t(p.count), (p.x0 + p.x1) * 0.5, (p.z0 + p.z1) * 0.5, p.x0, p.x1, p.z0, p.z1, p.again});
}

void waterSheet(SheetKind kind, std::span<const double> nodes, const SheetLookNumbers& l, std::span<const double> slope, WaterSurfaceMesh& out) {
    static_assert(sizeof(WaterSurfaceVertex) == sizeof(SheetPoint));
    const ThreadMemory memory;
    out.vertices = detail::copiedAs<WaterSurfaceVertex>(nemi_fdg_water_sheet(int32_t(kind), items(nodes),
        {.x = l.x, .z = l.z, .y = l.y, .uv = l.uv, .foam = l.foam, .detail = l.detail, .parts = l.parts, .morph = l.morph, .most = l.most}, items(slope),
        {keepFace, &out.indices}, {keepPart, &out.tiles}));
}
int32_t seaRingLevels(double cell, int32_t half, double radius) { const SmallMemory memory; return nemi_fdg_water_ring_levels(cell, half, radius); }
double seaRingMiddle(double camera, double step) { const SmallMemory memory; return nemi_fdg_water_ring_middle(camera, step); }

SheetPlaceXZ discMorph(float x, float z, float share) {
    const SmallMemory memory;
    const auto p = nemi_fdg_water_morph(x, z, share);
    return {p.x, p.z};
}
float discMorphShare(int32_t step) { const SmallMemory memory; return nemi_fdg_water_morph_share(step); }
int32_t nextDiscMorph(int32_t detail, int32_t step, int32_t wanted) { const SmallMemory memory; return nemi_fdg_water_morph_next(detail, step, wanted); }
void waterOptics(std::span<float> style) { const SmallMemory memory; nemi_fdg_water_optics(items(style)); }

void waterFall(std::span<const double> points, const FallNumbers& n, WaterCascadeMesh& out) {
    static_assert(sizeof(WaterCascadeVertex) == sizeof(FallPoint));
    const ThreadMemory memory;
    out.vertices = detail::copiedAs<WaterCascadeVertex>(nemi_fdg_water_fall(items(points), n.axisX, n.axisZ, n.foam, n.x, n.y, n.z, n.steps, n.uv));
    out.indices.reserve(out.vertices.size() / 8 * 12);
    for (uint32_t i = 0; i < out.vertices.size(); i += 8)
        for (const uint32_t k : {0, 1, 2, 1, 3, 2, 4, 6, 5, 5, 6, 7}) out.indices.push_back(i + k);
}

std::vector<int32_t> waterBoxes(std::span<const uint8_t> cells, int32_t width, int32_t height, int32_t most) {
    const ThreadMemory memory;
    return detail::copiedAs<int32_t>(nemi_fdg_water_boxes(items(cells), width, height, most));
}
} // namespace nemi::fledge
