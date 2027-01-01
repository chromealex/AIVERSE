#include "MeshBrush.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

static_assert(sizeof(BrushPoint) == sizeof(::BrushPoint) && sizeof(BrushTouch) == sizeof(::BrushTouch) &&
              sizeof(BrushStroke) == sizeof(::BrushStroke) && sizeof(Bumps) == sizeof(::Bumps));

std::vector<BrushTouch> brushTouches(const BrushStroke& stroke, std::span<const BrushPoint> points) {
    const ThreadMemory memory;
    return copiedAs<BrushTouch>(nemi_fdg_brush_touches(value(stroke), items(points)));
}

void applyBrush(std::span<render::float4> state, MeshLinks links, std::span<const BrushTouch> touches) {
    const ThreadMemory memory;
    nemi_fdg_brush_apply(items(state), view(links.offsets), view(links.neighbors), items(touches));
}

void smoothPoints(std::span<const render::float3> from, MeshLinks links, std::span<const uint8_t> kept, float factor, std::span<render::float3> to) {
    const ThreadMemory memory;
    nemi_fdg_mesh_smooth(items(from), view(links.offsets), view(links.neighbors), items(kept), factor, items(to));
}

void smoothPoints(std::span<render::float3> points, MeshLinks links, std::span<const uint8_t> kept, int times, float there, float back) {
    const ThreadMemory memory;
    nemi_fdg_mesh_smooth_times(items(points), view(links.offsets), view(links.neighbors), items(kept), times, there, back);
}

std::optional<float> bumpAt(const Bumps& bumps, render::float3 point) {
    float out = 0;
    const SmallMemory memory;
    if (!nemi_fdg_mesh_bump(value(point), value(bumps), {&out, 1})) return {};
    return out;
}

bool raisePoints(std::span<const render::float3> from, std::span<const render::float3> normals, const Bumps& bumps, std::span<render::float3> to) {
    const ThreadMemory memory;
    return nemi_fdg_mesh_raise(items(from), items(normals), value(bumps), items(to));
}

void surfaceBends(std::span<const render::float3> points, std::span<const render::float3> normals, MeshLinks links, std::span<float> bends) {
    const ThreadMemory memory;
    nemi_fdg_mesh_bends(items(points), items(normals), view(links.offsets), view(links.neighbors), items(bends));
}

} // namespace nemi::fledge
