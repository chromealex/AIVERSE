// Per-scene draw records of Renderer3D shared by its modules: immediate mesh items and selected model primitives.
// Frame-local: they own no GPU or Model resources.
#pragma once
#include "MeshBuilder.h"
#include "ModelDraw.h"
#include "NereidFlowBinding.h"
#include "NereidRangeBounds.h"
#include "NereidRippleGpuSelection.h"
#include "SunVsmResidentRasterPolicy.h"
#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace aiverse::render::strata { class ResidentViewPacket; }
namespace aiverse::render::renderer3d_detail {

struct DrawItem {
    const Mesh* mesh; mat4 model; float4 color;
    uint32_t flags; float specular, emissive;
    float4 selection{0, 0, 0, 0};
    std::array<float4,16> waterRipples{};
    std::array<float4,16> waterWakeShapes{};
    float4 waterWind{};
    float4 waterHydraulics{};
    float4 waterRapidColor{};
    uint32_t waterFirstIndex=0,waterIndexCount=0;
    NereidFlowBinding waterFlow{};
    NereidRangeBounds waterBounds{};
    NereidRippleSelectionQuery rippleSelection{};
    float waterDiscMorph=0.f;
    bool sunVsmExplicitGroundCaster=false;
};

struct ModelItem {
    const Model* model; const Primitive* prim; const Material* mat;
    int32_t materialIndex = -1; // remap material pointers on packet replay
    // Captured at selection time, before colour/LOD batching. Stores
    // real renderer-selected mesh and source primitive ordinals.
    uint32_t nodeIndex=0,meshIndex=0,primitiveIndex=0;
    uint64_t drawInvocation=0;
#if !defined(NDEBUG) || defined(AIVERSE_MARKUP_RELEASE)
    std::optional<std::uint64_t> markupEntity{};
    std::optional<std::uint32_t> markupAuthoredToken{};
#endif
    uint32_t vertexOverrideCount=0;
    bool sunVsmCertifiedVertexStream=false; // current draw's explicit content/bounds certificate
    bool sunVsmCertifiedShaderPose=false;
    bool sunVsmCertifiedWind=false;
    // Set only by the explicit checked borrower entry point, never
    // copied from a public ModelDraw or inferred from a portable alias.
    const strata::ResidentViewPacket* sunVsmResidentPacket=nullptr;
    // Never set the exact marker for a coarse packet. Only the explicit
    // directional diagnostic admission may set this separate receipt.
    const strata::ResidentViewPacket* sunVsmCoarseResidentPacket=nullptr;
    SunVsmResidentRasterRole sunVsmResidentRasterRole=SunVsmResidentRasterRole::Ordinary;
    bool displacedVertexSource=false;
    // Full per-instance ModelVertex buffer; empty for the legacy path.
    gfx::BufferHandle vertexOverride{};
    bool rigid = false, castShadow = false;
    GeometryPolicy geometry;
    // Copied by value from a transient ModelDraw into this frame's
    // renderer-owned item. Never stores a pointer to GeometryScene.
    GpuIndexedSelectionPacket gpuIndexed{};
    GpuIndexedSelectionPacket gpuShadowIndexed{};
    GpuIndexedSelectionPacket gpuSpotShadowIndexed{};
    GpuIndexedSelectionPacket gpuReflectionIndexed{};
    size_t geometryPrimitive = 0;
    uint32_t firstIndex = 0, indexCount = 0;
    // Optional single-primitive GPU LOD chain. Always preserve
    // the CPU-selected primitive for legacy draws and shadow passes.
    bool gpuLodAvailable = false;
    gfx::DrawIndexedIndirectCommand gpuLodNear{};
    uint32_t gpuLodBaseMesh = 0;
    float gpuLodMaxPixels = 0, gpuLodError = 0;
    float gpuLodFadeWidth = 0, gpuLodShadowPixels = 0;
    uint8_t gpuLodPart = 0; // 0: both candidates, 1/2: existing CPU fallback pair
    float3 gpuLodBoundsMin{}, gpuLodBoundsMax{};
    mat4 world; float4 tint; float3 team; float flash; uint32_t flags; uint32_t flashColor = 0;
    uint64_t motionPersistentId = 0; // 0: transient, never tracked
    uint64_t macroReceiverPersistentId = 0; // certified portable receiver domain
    int motionNodeIndex = -1;
    uint32_t opaqueAoMotionRow=0; // transient same-pass row, never a persistent identity
    int32_t joints;     // offset into jointData_ (floats), -1 when not palette-skinned
    bool baked;         // skinned from the baked texture (rows in anim)
    float4 anim;        // baked row A, row B, mix
    float dissolve, teamGlow;
    float lodThreshold=1; bool lodInvert=false;
    float lodTintLevel=0; // LOD-levels debug view colour (selected or incoming level)
    float4 outline;
    int32_t morph;      // offset into morphData_ (sparse weights + channels + count), -1 = none
    int16_t lmPage = -1;  // baked lightmap page (anim = uv2 scale / offset), -1 = none
    uint8_t gi = 0;       // 0 realtime ambient, 1 lightmap, 2 light probes
    const std::vector<Material>* paletteMaterials = nullptr;
    uint8_t particleSide = 0; // 1 primary, 2 secondary, submitted consecutively
    bool particleTraceEligible=false;
    float4 particleParams{}; // shared metric chart scale, fraction/source, seed bits
    uint8_t materialRole = 0; // 1 original colour suppressed, 2 palette batch (colour only)
    uint8_t shadowRole = 0;   // 0 normal, 1 part covered by its mesh's shadow batch, 2 the shadow batch
    bool inView, inShadow; float depth;
    // Current-scene marker; the base-plane motion overlay must not
    // replace depth-derived camera velocity on these analytical hits.
    mutable bool macroTemporalDepthEncoded=false;
    int32_t sourceNode = -1; // producer node for per-view packet replay
};

} // namespace aiverse::render::renderer3d_detail
