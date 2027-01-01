#pragma once
// Bounded CPU certificate for the first history route of direct graph
// samples. No previous-view ray retrace, new texture, GPU wait or model
// ownership. Exact material-local ray grids and separately opted-in bounded
// previous native hit point matching.
#include "MacroRigidMotion.h"
#include "MacroSurfaceRayClusterHistory.h"
#include "engine/gfx/Gfx.h"
#include <memory>
#include <algorithm>
#include <bit>

namespace nemi::render::macro {
struct SurfaceRayPlanarChart;
struct SurfaceRayTrianglePatch;
class SurfaceRayProgram;
struct SurfaceRayHistoryProof {
    // Opaque exact immutable SurfaceRayBinding owner, not a graph hash
    // or a borrowed Model pointer. Keeps only CPU program/provenance
    // alive; the existing Model/RHI still owns all texture resources.
    std::shared_ptr<const void> generation;
    // Stage 20O1: optional exact selected planar chart and aliased CPU
    // program. Neither participates in the existing Stage 20N mappings.
    std::shared_ptr<const SurfaceRayPlanarChart> planarChart;
    std::shared_ptr<const SurfaceRayTrianglePatch> trianglePatch; // Stage 20P1 reference-only indexed geometry proof
    std::shared_ptr<const SurfaceRayProgram> planarProgram;
    mat4 projection{};
    float3 ray{}; // actual ortho toward vector / perspective eye
    float featureMetres=0.f; // immutable program minimum morphology scale
    gfx::BufferHandle vertex{},index{};
    uint64_t geometryRevision=0,materialRevision=0;
    uint32_t firstIndex=0,indexCount=0;
    int32_t baseVertex=0;
    uint32_t width=0,height=0;
    bool orthographic=false,zeroToOne=true;
    bool nativeJitterGrid=false; // distinct colour/depth history route
    float2 jitterUv{}; // actual raster projection NDC jitter / 2
    bool strataPairedOnly=false; // live exact cluster receipt; NEVER approximate/grid history
};
// Strictly inside half a native texel, so stable and native texel
// indices have a one-to-one relationship even at viewport edges.
bool validSurfaceRayNativeJitter(float2 uv,uint32_t width,uint32_t height)noexcept;
bool validSurfaceRayHistoryProof(const SurfaceRayHistoryProof& p)noexcept;
bool sameSurfaceRayHistoryGeneration(const SurfaceRayHistoryProof& a,
        const SurfaceRayHistoryProof& b)noexcept;
// A translated rigid receiver can share the previous material-local ray
// lattice. Keep the 3x3 world basis and all linear clip coefficients
// EXACTLY equal: rotations, scale, shear and zoom are not certified.
// Compare clip translations in double without a rounded mat4 product,
// which could hide a depth delta. The existing per-pixel full-hit/owner
// and two-ULP D32 guard remains mandatory; no subpixel resampling.
bool surfaceRayHistoryPixelShift(const SurfaceRayHistoryProof& previous,
        const SurfaceRayHistoryProof& current,const mat4& previousWorld,const mat4& currentWorld,
        float2& out)noexcept;
// Stage 20N: bounded approximate previous-native-hit matching, not
// a previous-view graph retrace. Reject poorly invertible projections.
bool surfaceRayPointInverse(const mat4& a,mat4& inv)noexcept;
bool surfaceRayHistoryPointProjection(const SurfaceRayHistoryProof& previous,
        const SurfaceRayHistoryProof& current,const mat4& previousWorld,const mat4& currentWorld,
        mat4& mapped,mat4& inverse,float& tolerance,mat4* priorClip=nullptr)noexcept;
// CPU reference of the metric guard. The inverse mapped projection
// reconstructs the prior hit in CURRENT world coordinates. D32, owner
// and full-hit route checks are separate prerequisites.
bool surfaceRayPointUnproject(const mat4& inv,float2 uv,float depth,bool zeroToOne,float3& out,
        float* reserve=nullptr)noexcept;
// CPU reference of the native-centre nearest previous texel lookup.
// Reproject the actual hit, never the bilinear colour sample or velocity.
struct SurfaceRayPointCandidate {
    uint32_t x=0,y=0;
    float2 uv{};
    float expectedDepth=1.f;
};
bool surfaceRayHistoryPointCandidate(const mat4& currentInverse,const mat4& priorMapped,
        float2 currentUv,float currentDepth,bool zeroToOne,uint32_t width,uint32_t height,
        SurfaceRayPointCandidate& out)noexcept;
bool surfaceRayHistoryPointMatch(const mat4& currentInverse,const mat4& priorInverse,
        float2 currentUv,float2 priorUv,float currentDepth,float priorDepth,bool zeroToOne,float limit)noexcept;
} // namespace nemi::render::macro
