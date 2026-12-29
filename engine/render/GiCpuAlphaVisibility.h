// CPU reference only: filtered cutout visibility without texel tessellation.
// Explicit alpha mip bytes/LOD are caller inputs, NOT proof of raster sampling.
// Never publish this BVH as ordinary alpha-blind GPU geometry.
#pragma once
#include "engine/render/GiGpuBvh.h"
#include "engine/render/GiCpuAlphaImage.h"
#include "engine/render/MacroRayGrainVisibility.h"
#include "engine/render/MacroRayReliefVisibility.h"
#include <memory>
#include <span>
#include <optional>
#include <utility>

namespace nemi::render {
// One sidecar per original triangle. UVs must already include the actual
// submitted material transform. An opaque triangle has no image index.
struct GiCpuAlphaTriangle {
    static constexpr uint32_t Opaque=UINT32_MAX;
    static constexpr uint32_t Grain=UINT32_MAX-1u; // opaque analytical grain, UV is metric
    static constexpr uint32_t Relief=UINT32_MAX-2u; // continuous/composite, UV is normalized
    uint32_t image=Opaque;
    std::array<float2,3> uv{};
    std::array<float,3> vertexAlpha{1,1,1};
    float baseAlpha=1.f,cutoff=.5f;
    macro::RayGrainProfile grain{};
    uint32_t reliefSource=UINT32_MAX; // index into immutable CPU-only relief sources
};
class GiCpuAlphaVisibility {
public:
    static constexpr size_t kMaxImages=256;
    static constexpr size_t kMaxGrainTriangles=8192; // shared analytical/relief triangle cap
    static constexpr size_t kMaxReliefSources=128;
    static constexpr size_t kMaxReliefBytes=32u*1024u*1024u;
    static constexpr size_t kMaxAlphaBytes=64u*1024u*1024u;
    static constexpr uint32_t kMaxDimension=4096;
    // Complete immutable reference snapshot; invalid input returns no
    // candidate. The same image index may be shared by any triangle.
    static std::optional<GiCpuAlphaVisibility> build(
            std::vector<GiGpuBvhTri> triangles,
            std::vector<GiCpuAlphaTriangle> coverage,
            std::vector<GiCpuAlphaImage> images,
            std::vector<macro::RayReliefSource> reliefSources={});
    // Retained source generations can be shared without copying alpha bytes.
    // The caller must guarantee immutable backing storage.
    static std::optional<GiCpuAlphaVisibility> buildShared(
            std::vector<GiGpuBvhTri> triangles,
            std::vector<GiCpuAlphaTriangle> coverage,
            std::vector<std::shared_ptr<const GiCpuAlphaImage>> images,
            std::vector<macro::RayReliefSource> reliefSources={});
    size_t triangleCount()const noexcept{return coverage_.size();}
    size_t alphaBytes()const noexcept{return alphaBytes_;}
    size_t grainTriangleCount()const noexcept{return grainCount_;}
    float maxGrainRayPadding()const noexcept{return grainPadding_;}
    size_t reliefTriangleCount()const noexcept{return reliefCount_;}
    size_t reliefBytes()const noexcept{return reliefBytes_;}
    float maxRayPadding()const noexcept{return std::max(grainPadding_,reliefPadding_);}
    // Alpha reference keeps explicit caller LOD. Grain and relief use a bounded ray
    // cone (world radii at receiver/source), not screen derivatives.
    // Invalid rays return no result, not misleading clear visibility.
    std::optional<GiGpuBvh::RayHit> trace(float3 origin,float3 direction,
            float limit,float lod)const {
        return traceWithCone(origin,direction,limit,lod,{});
    }
    std::optional<GiGpuBvh::RayHit> traceWithCone(float3 origin,float3 direction,
            float limit,float lod,float2 cone)const;
private:
    friend class LumaGpuAlphaPacket;
    friend class LumaGpuReliefPacket;
    friend class LumaGpuTerrainReliefPacket;
    static std::optional<size_t> validateCoverage(std::span<const GiCpuAlphaTriangle> coverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
            std::span<const macro::RayReliefSource> reliefSources={});
    struct Rows; // what Fledge gets: engine/render/LumaCastRows.cpp
    GiGpuBvh bvh_;
    std::vector<GiCpuAlphaTriangle> coverage_;
    std::vector<std::shared_ptr<const GiCpuAlphaImage>> images_;
    size_t alphaBytes_=0,grainCount_=0;
    float grainPadding_=0;
    std::vector<macro::RayReliefSource> reliefSources_;
    size_t reliefBytes_=0,reliefCount_=0;
    float reliefPadding_=0;
    std::shared_ptr<const Rows> rows_;
};
} // namespace nemi::render
