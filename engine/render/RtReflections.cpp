// RT reflections stage 4: adapter RtScene -> material tables; the pass itself is engine/fledge/ray_mirror.fdg.
#include "RtReflections.h"

#include "Lights.h"
#include "Model.h"
#include "RtScene.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/render/shaders/generated/ray_mirror.h"
#include "engine/fledge/Call.h"
#include "fledge/RayGiven.h"

#include <algorithm>

namespace nemi::render {

static_assert(sizeof(LightUniforms) == sizeof(float) * 332, "RtFrameResources::lightBlock mirrors LightUniforms");

float rtSrgbDecode(float c) {
    return nemi_fdg_ray_mirror_light(c);
}

void rtDrawObjectsFromScene(const RtScene& scene, std::vector<rt::RtDrawObject>& out) {
    out.clear();
    const auto& records = scene.instances();
    out.reserve(records.size());
    for (const RtInstanceRecord& r : records) {
        if (!r.objectId || r.userId >= rt::kRtMaxInstanceSlots) continue;
        rt::RtDrawObject o;
        o.objectId = r.objectId;
        o.row = r.userId;
        o.meshVertices = r.vertexLayout == uint8_t(RtVertexLayout::Mesh);
        if (!o.meshVertices) {
            o.model = static_cast<const Model*>(r.owner);
            o.material = static_cast<const Material*>(r.material);
            if (!o.model || !o.material) continue;
            const bool own = r.materialIndex >= 0 && size_t(r.materialIndex) < o.model->materials.size() &&
                             &o.model->materials[size_t(r.materialIndex)] == o.material;
            o.materialIndex = own ? r.materialIndex : -1;   // overrides are keyed by the Material object
        } else {
            // Custom renderers may give their mesh material an identity (one table entry per pointer);
            // never dereferenced for mesh-layout sources.
            o.material = static_cast<const Material*>(r.material);
            o.meshRoughness = r.meshRoughness;
            o.meshMetallic = r.meshMetallic;
        }
        // Row-major 3x4 -> column-major 4x4 (mat4::m[c * 4 + r]).
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 4; ++col) o.world.m[col * 4 + row] = r.transform[row * 4 + col];
        o.world.m[3] = o.world.m[7] = o.world.m[11] = 0.0f; o.world.m[15] = 1.0f;
        o.tint = float4{r.tint[0], r.tint[1], r.tint[2], r.tint[3]};
        o.transparent = (r.mask & gfx::kAccelMaskTransparent) != 0;
        o.vertexBuffer = r.geometry.vertexBuffer;
        o.indexBuffer = r.geometry.indexBuffer;
        const uint32_t stride = std::max<uint32_t>(r.geometry.vertexStride, 1u);
        if (o.meshVertices && r.geometry.vertexStride != 28u) o.vertexStride = r.geometry.vertexStride;
        o.baseVertex = uint32_t(r.geometry.vertexOffset / stride);
        o.firstIndex = uint32_t(r.geometry.indexOffset / sizeof(uint32_t));
        o.indexCount = r.geometry.indexCount;
        out.push_back(o);
    }
}

rt::RtMaterialSource rtDrawObjectMaterial(const rt::RtDrawObject& o) {
    if (!o.meshVertices && o.model && o.material) return rt::materialSource(*o.model, *o.material);
    // Renderer3D meshes: lit vertex-coloured surfaces; the draw tint is per instance.
    rt::RtMaterialSource s;
    s.constants.roughness = o.meshRoughness >= 0.0f ? std::min(o.meshRoughness, 1.0f) : 0.6f;
    s.constants.metallic = o.meshMetallic >= 0.0f ? std::min(o.meshMetallic, 1.0f) : 0.0f;
    s.constants.flags = rt::kRtMatVertexColors;
    return s;
}

std::string rtReflectionKernelGlsl(uint32_t textureCapacity) { return compute::withTextures(compute::ray_mirror::mirror(), textureCapacity).glsl; }
bool RtReflectionPass::lumaShaderAvailable() const {
#if defined(__EMSCRIPTEN__)
    return false;
#else
    return true;
#endif
}

std::string rtReflectionKernelMsl(uint32_t textureCapacity) { return compute::withTextures(compute::ray_mirror::mirror(), textureCapacity).metal; }

namespace {
fl_arr_long row(std::array<int64_t, 5>& s) { return {s.data(), int64_t(s.size())}; }
vec3 three(const float* v) { return {v[0], v[1], v[2]}; }
static_assert(sizeof(LumaGpuLight) == 80 && sizeof(LumaGpuClusterEntry) == 16, "ray_mirror.fdg has the same sizes");
std::string told(int code) {
    const fledge::detail::SmallMemory small;
    return fledge::detail::text(nemi_fdg_ray_mirror_error(code));
}
} // namespace

bool RtReflectionPass::init(gfx::Device& dev, uint32_t textureCapacity) {
    if (dev_ == &dev && capacity_ == textureCapacity && (ready() || failed_)) return ready();
    shutdown();
    dev_ = &dev;
    capacity_ = textureCapacity;
    const auto fail = [&](std::string why) { error_ = std::move(why); failed_ = true; return false; };
#if defined(__EMSCRIPTEN__)
    return fail("hardware ray queries unavailable in WebGL2");
#else
    gfx::DeviceDoor door(dev);
    if (const int code = nemi_fdg_ray_mirror_refusal(door.door(), textureCapacity)) {
        const gfx::TextureTableCaps caps = dev.textureTableCaps();
        return fail(told(code) + (code == 8 && caps.reason ? caps.reason : ""));
    }
    const std::string glsl = rtReflectionKernelGlsl(textureCapacity);
    const std::string msl = rtReflectionKernelMsl(textureCapacity);
    if (const int code = nemi_fdg_ray_mirror_open(door.door(), row(state_), fledge::detail::given(msl), fledge::detail::given(glsl), int32_t(textureCapacity))) {
        if (code > 10) capacity_ = 0;   // no memory: the next frame tries again
        return fail(told(code) + dev.lastError());
    }
    error_.clear();
    return true;
#endif
}

void RtReflectionPass::shutdown() {
    if (dev_) {
        gfx::DeviceDoor door(*dev_);
        nemi_fdg_ray_mirror_close(door.door(), row(state_));
    }
    failed_ = false;
    capacity_ = 0;
}

bool RtReflectionPass::dispatch(const RtFrameResources& scene, const RtReflectionView& v, const RtReflectionTargets& t) {
    if (!dev_) { error_ = told(1); return false; }
    MirrorView m{};
    m.width = v.width, m.height = v.height, m.full_width = v.sceneWidth, m.full_height = v.sceneHeight;
    m.rays = v.samplesPerPixel, m.bounces = v.bounces, m.glass_layers = v.glassLayers, m.corner_rays = v.hitAoRays;
    m.frame = v.frameIndex;
    m.most_rough = v.maxRoughness, m.distance = v.rayDistance, m.mirror = v.mirrorRoughness, m.screen_enough = v.ssrAccept;
    m.bounce_rough = v.bounceMaxRoughness, m.faintest = v.minThroughput;
    m.sun = three(v.sunDir), m.sun_strength = v.sunIntensity, m.sun_colour = three(v.sunColor);
    m.sky = three(v.skyColor), m.ground = three(v.groundColor), m.ambient = v.ambientScale;
    m.fog = three(v.fogColor), m.fog_density = v.fogDensity;
    m.glass_tint = v.glassTint, m.corner_radius = v.hitAoRadius, m.corner_strength = v.hitAoStrength;
    m.flipped = v.flipY, m.from_zero = v.zeroToOne, m.mixed = v.hybrid, m.shadows = v.shadowRays, m.falls_back = v.ssrFallback;
    m.glass = v.glass, m.luma = v.lumaLights, m.names = v.debugInstances;
    const RayScene from(scene, v.lumaLights && lumaShaderAvailable());
    MirrorScene s = from.scene;
    s.depth = int32_t(t.depth.id), s.surface = int32_t(t.surfaceGbuffer.id), s.screen = int32_t(t.ssrHit.id);
    s.colour = int32_t(t.reflection.id), s.distances = int32_t(t.aux.id);
    gfx::DeviceDoor door(*dev_);
    const int code = nemi_fdg_ray_mirror(door.door(), row(state_), m, s, {const_cast<float*>(v.invViewProj), 16}, three(v.eye), from.raster, from.glow, from.probes,
                                         from.grid, from.lights, from.cells, from.order, from.buffers);
    if (code) {
        error_ = told(code);
        if (code >= 4) error_ += dev_->lastError();
        if (code == 5) dev_->endCompute();
        return false;
    }
    ++dispatches_;
    return true;
}

} // namespace nemi::render
