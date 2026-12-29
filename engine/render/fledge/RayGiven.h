#pragma once
// What engine/render gives to ray_mirror.fdg: the scene for rays of a frame and the lights in it.
#include "../LumaWeaveGpuPacket.h"
#include "../RtReflections.h"
#include "../../fledge/Call.h"

namespace nemi::render {

struct RayScene {
    MirrorScene scene{};   // without the pictures of the frame
    MirrorGrid grid{};
    fl_arr_f32 raster, glow, probes;
    fl_arr_u32 lights, cells, order, buffers;

    template<class T> static fl_arr_u32 words(const std::vector<T>& v) {
        return {reinterpret_cast<uint32_t*>(const_cast<T*>(v.data())), int64_t(v.size() * sizeof(T) / 4)};
    }
    template<size_t N> static fl_arr_f32 numbers(const std::array<float, N>& v) { return {const_cast<float*>(v.data()), int64_t(N)}; }

    // `lit`: with the lights of LumaWeave, if the frame has any.
    RayScene(const RtFrameResources& from, bool lit) : raster(numbers(from.lightBlock)), glow(numbers(from.dynamicGiBlock)), probes(numbers(from.probeBlock)) {
        MirrorScene& s = scene;
        s.top = from.available ? int32_t(from.tlas.id) : 0;
        s.materials = int32_t(from.materials.id), s.things = int32_t(from.instances.id), s.table = int32_t(from.textures.id);
        s.around = int32_t(from.environment.id), s.turn = from.environmentRotation, s.strength = from.environmentIntensity;
        s.light_picture = int32_t(from.lightTexture.id), s.glow_picture = int32_t(from.dynamicGiAtlas.id), s.probe_picture = int32_t(from.probeAtlas.id);
        s.lights = from.lights, s.glow = from.dynamicGi, s.probes = from.reflectionProbes;
        s.things_count = from.instanceRecords, s.materials_count = from.materialRecords;
        static const LumaGpuInputPacket none;
        lit = lit && from.luma && !from.luma->lights.empty() && !from.luma->cells.empty();
        const LumaGpuInputPacket& luma = lit ? *from.luma : none;
        if (lit) {
            const auto& g = luma.uniforms;
            grid.origin = {g.origin.x, g.origin.y, g.origin.z}, grid.cell = {g.cellSize.x, g.cellSize.y, g.cellSize.z}, grid.bounded = g.cellSize.w;
            grid.x = g.dims[0], grid.y = g.dims[1], grid.z = g.dims[2];
            grid.lights = int64_t(luma.lights.size()), grid.cells = int64_t(luma.cells.size());
        }
        lights = words(luma.lights), cells = words(luma.cells), order = words(luma.candidateIndices), buffers = words(from.geometry);
    }
};

} // namespace nemi::render
