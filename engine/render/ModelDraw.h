// One model submission: ModelDraw, its GPU selection packets, baked sample, static cache and draw flags.
#pragma once
#include "Geometry.h"
#include "Math3D.h"
#include "Model.h"
#include "../gfx/Gfx.h"
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

namespace nemi::render {
namespace strata { class GpuClusterCulling; }
struct NodePose;

// Baked skinning sample (Animator::baseSample()): clip A blends to clip B by `mix`; clip -1 = bind pose.
struct BakedSample { int clipA = -1, clipB = -1; float timeA = 0, timeB = 0, mix = 1; bool loopA = true, loopB = true; };

// One model instance. Node matrices come from an animated pose (Animation.h) or the bind pose.
// Rigid parts and baked-skinned meshes of identical instances are drawn instanced (28 with 4 KB uniforms / up to 256 with large uniform buffers).
// Immutable rigid source cache. Rebuild after changing the model or its transform.
struct StaticModelCache {
    const Model* model=nullptr;
    mat4 world;
    float3 min,max;
    std::vector<mat4> transforms;
    std::vector<size_t> primitiveOffsets;
    bool displaced=false;
    void prepare(const Model& source,const mat4& transform);
};
// Optional Stage 16.3 GPU-authored indexed selection packet. All shading,
// transforms, visibility and final draw ownership remain Renderer3D's.
// GeometryScene supplies this ONLY for validated one-primitive Vulkan
// sources, and keeps the buffer/metadata alive through the render epoch.
// Failure to consume this packet falls back to the same Legacy ModelDraw.
enum class GpuIndexedPass : uint8_t {
    MainOpaque=0, SunShadow=1, PlanarReflection=2, SpotShadow=3
};
struct GpuIndexedSelectionPacket {
    gfx::BufferHandle commands{};
    gfx::BufferHandle vertex{}, index{};
    mat4 selectedWorld{};
    // Each GPU selection has its own camera. Shadow or reflection passes
    // must NEVER consume another camera's main-view cluster list.
    mat4 viewProjection{};
    GpuIndexedPass pass=GpuIndexedPass::MainOpaque;
    int viewWidth=0, viewHeight=0;
    uint64_t frameSerial=0, geometryRevision=0, materialRevision=0;
    uint32_t commandCapacity=0, sourceFirstIndex=0, sourceIndexCount=0;
    // Source-local primitive identity, NOT GPU atomic output order.
    uint32_t sourceMesh=0, sourcePrimitive=0, expectedMaterial=0;
    int32_t sourceBaseVertex=0;
    // Borrowed index metadata/selector for JUST-IN-TIME spot/reflection
    // dispatch before those camera-specific graphics encoders begin.
    // GeometryScene must outlive Renderer3D::render() as for source Model.
    gfx::BufferHandle metadata{};
    strata::GpuClusterCulling* selector=nullptr;
    uint32_t instanceToken=0;
    float errorThresholdPixels=2.f;
    // Scene-staged GPU temporal history identity; the source Culling owner
    // holds per-instance/pass triple-buffer masks. Auxiliary cameras use
    // the same source revision but DIFFERENT pass IDs (3/4).
    float lodHysteresisFraction=0.f;
    uint32_t temporalNodeCount=0;
    uint64_t temporalRevision=0;
    bool allowSpotShadow=false, allowReflection=false;
    bool exclusive=false;
    bool spatialBatch=false; // appended: requires exact selector-owned current-fence receipt
    bool valid() const {
        return exclusive && commands.valid() && vertex.valid() &&
               index.valid() && frameSerial && commandCapacity &&
               commandCapacity<=2048 && sourceIndexCount &&
               viewWidth>0 && viewHeight>0;
    }
    // Exact camera identity guard; sun / spot / reflection matrices must
    // NEVER share a cluster selection simply because they share geometry.
    bool matchesView(GpuIndexedPass expected,const mat4& projection,
                     int width,int height) const {
        if(!valid() || pass!=expected ||
           viewWidth!=width || viewHeight!=height)return false;
        for(unsigned i=0;i<16;++i)
            if(viewProjection.m[i]!=projection.m[i])return false;
        return true;
    }
};
struct ModelDraw {
    const StaticModelCache* staticCache=nullptr;
    GeometryPolicy geometry;
    const Model* model = nullptr;
    // Optional: ray tracing collects this model instead of `model` (same world, nodes, materials and
    // filters). For a model whose index stream changes from frame to frame (STRATA cluster cuts): its
    // uploaded, unchanging source, so the BLAS is not rebuilt on every change. Null: `model`.
    const Model* rayTracingModel = nullptr;
    // Optional stable entity identity; 0 means transient/immediate draw.
    // Attachments and multiple draws per entity need distinct IDs.
    uint64_t persistentId = 0;
    // Explicit revision/opt-in for immutable CPU render packets: zero disables
    // packet reuse. Increase when any caller-owned material/appearance state
    // changes in-place (including pointer-stable material vectors).
    uint64_t staticPacketRevision = 0;
    // Optional versioned material-owner contract (both must be nonzero).
    // Independent static objects sharing one immutable material set can
    // reuse its GPU-state signature across draws, without hashing every
    // material per instance. Owner ID is namespaced within a Model.
    // Advance materialOwnerRevision on any override changes, including
    // edits behind a stable pointer, texture content or shader graph edits.
    // Also advance Model::materialRevision for model-owned state changes.
    // Without this explicit contract the renderer retains exact GPU state
    // equality checks on every packet candidate.
    uint64_t materialOwnerKey = 0;
    uint64_t materialOwnerRevision = 0;
    mat4 world;                                    // model space -> world
    const std::vector<mat4>* nodeWorld = nullptr;  // pose, model space; null = bind pose
    const std::vector<Material>* materials = nullptr; // per-instance override (model->materials first, extra ones after)
    const std::vector<int>* nodeMaterial = nullptr;   // per node: index into materials for its meshes (-1 = own)
    float4 tint{1, 1, 1, 1};                       // rgb multiply (linear), a = opacity (< 1 draws blended)
    float3 team{1, 1, 1};                          // team colour, linear
    float flash = 0;                               // additive highlight (hit feedback)
    float teamGlow = 0;                            // emission = team colour (linear) * teamGlow on team-coloured surfaces
    int variant = -1;                              // KHR_materials_variants index
    uint32_t flags = 0;                            // DrawFlags (no cast / no receive shadow)
    const std::vector<NodePose>* pose = nullptr;   // morph weights (node weights when null)
    const BakedSample* baked = nullptr;            // skin from Model::baked instead of nodeWorld
    float dissolve = 0;                            // 0..1: burn away (spawn, death, construction)
    float4 outline{0, 0, 0, 0};                    // rgb (linear) + width in world units; a = 0: none
    // Appended to preserve existing positional aggregate ModelDraw callers.
    GpuIndexedSelectionPacket gpuIndexed{};
    // Stage16.4a: one independent packet per original material/primitive.
    // Appended to keep every preexisting ModelDraw aggregate initializer
    // backwards compatible. Copies into renderer-owned ModelItems by value.
    std::vector<GpuIndexedSelectionPacket> gpuIndexedPrimitives;
    // Stage16.4b: distinct sun-shadow camera selections. Spot shadows and
    // water reflections retain CPU/Legacy until their own view epochs
    // can be selected before render passes.
    std::vector<GpuIndexedSelectionPacket> gpuShadowPrimitives;
    // Main branch ShaderGraph/source material selector; append to keep
    // all prior positional ModelDraw initializers backward-compatible.
    int primitiveMaterialFilter = -1;
    // Optional per-material draw mask (index = Primitive::material, 0 = skip).
    // Used to draw only the parts of a model another path does not cover.
    const std::vector<uint8_t>* materialMask = nullptr;
    bool useVertexParameters = false;
    float4 vertexParameters{0, 0, 0, 0};
    // Bounded vertexOffset (metres), zero means unknown displacement.
    float maxVertexOffsetMetres = 0;
    // Host-chosen level of every node's MeshDef::lods chain (0 = base mesh,
    // n = lods[n-1], clamped). Skips projected-size selection and crossfade;
    // used by hosts with their own distance tiers (TerraWeave FloraView).
    // -1 = renderer picks by projected size.
    int lodLevel = -1;
    // Opt-in full ModelVertex (60 bytes) dynamic GPU stream for THIS instance.
    // Bind only on the same gfx::Device, after compute submission and before
    // render passes. Owner keeps resource alive through all colour/shadow draws.
    // Experimental Metal/Vulkan dedicated per-model buffers. Vulkan needs
    // immutable storage+vertex usage and a checked model-relative extent.
    // No pooled geometry, GPU ICB/MDI, instancing, LOD or legacy morph blending.
    gfx::BufferHandle vertexOverride{};
    uint32_t vertexOverrideCount = 0;
    // Visibility layers (bit set) of this draw. A camera draws it only when
    // (layers & Renderer3D::visibilityMask()) != 0; skipped draws also cast
    // no shadow in that view. Default layer 0 (bit 1).
    uint32_t layers = 1;
    // Explicit all-pass visibility for ephemeral rigid draws. Caller must
    // certify visibility in every view (including shadow/reflection).
    const std::vector<uint8_t>* nodeMask = nullptr;
    uint32_t flashColor = 0; // 0 = legacy warm highlight, otherwise packed RGB8 + 1
    // LOD-levels debug view (studio debug mode 10) only: the level this draw
    // shows when another owner selected its detail (e.g. a STRATA cluster
    // frontier, 0 = finest, fractional allowed). -1 = the renderer's own
    // MeshDef::lods choice. Never changes geometry, LOD choice or batching.
    float debugLodLevel = -1;
    // Explicit rigid owner selects the same authored mesh in every raster
    // pass even when automatic model LOD is off. See ModelHostRigidLod.h.
    bool hostSelectedRigidLod = false;
    // Stable per-instance identity ONLY for certified CPU STRATA receiver replay.
    // Does not enable ordinary motion, static packet or persistent GPU scene caches.
    uint64_t macroReceiverPersistentId = 0;
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
    // Explicit ECS identity for debug ownership; never infer from cache/attachment IDs.
    std::optional<std::uint64_t> markupEntity{};
    std::optional<std::uint32_t> markupAuthoredToken{};
#endif
    // VSM-only static/dynamic classification; does not opt ordinary
    // rendering into a static cache, batching path or different LOD.
    bool sunVsmStaticCaster=false;
    // Optional distinct immutable publication identity, for owners that
    // replace Models and may recycle their GPU handle IDs/revision values.
    // Advance on every new actual source generation, never on a camera pan.
    uint64_t sunVsmSourceGeneration=0;
    // Explicit VSM-only certificate for the actual dedicated predeformed
    // vertexOverride stream. Advance revision on every content change,
    // including recycled buffers; keep bytes stable through GPU submission.
    // Bound is a conservative maximum absolute displacement on EACH local
    // axis from original primitive bounds, not a world-space radius.
    // Zero revision disables admission; zero displacement is permitted.
    uint64_t sunVsmVertexStreamRevision=0;
    float sunVsmVertexStreamLocalOffset=0;
    // Explicit certificate for GPU palette skinning, baked clips, morph deltas and WindRig.
    // Bounds cover all final deformed positions BEFORE the shader's instance
    // transform (model space for skinning, node-local for morph-only and wind).
    // Host owns conservative bounds and advances revision on animation
    // texture content changes/republication; exact pose values are compared.
    // WindRig may also certify hostSelectedRigidLod with the same exact
    // authored mesh selected in all passes, and bounds for THAT tier.
    // Zero disables the certificate. No static or pooled source admission.
    // With vertexOverride, both revisions certify morph-then-palette skinning.
    // Animation bounds cover final model-space skin positions; nodeWorld must
    // remain the same immutable current pose until synchronous capture.
    // Unskinned primitives in a mixed model retain the stream local offset.
    uint64_t sunVsmAnimationRevision=0;
    float3 sunVsmAnimationBoundsMin{},sunVsmAnimationBoundsMax{};
    // Explicit owner-issued finite alpha impostor certificate, including
    // exact current camera-facing world/UV and optional canonical canopy.
    bool sunVsmImpostorCaster=false;
    // Optional strict same-submission owner provenance. Neither field is a
    // content revision or part of the persistent VSM page cache key.
    uint64_t sunVsmVertexStreamFrame=0,sunVsmVertexStreamFence=0;
    uint64_t sunVsmVertexStreamGeometryRevision=0;
    // Immutable exact pose used to certify owner-issued skin bounds.
    std::shared_ptr<const std::vector<mat4>> sunVsmVertexStreamSkinPose;
    // Capture-only provenance: GeometryScene already enumerated the original
    // caster separately from this colour packet. Never a source certificate.
    bool cameraSceneGeometryPacket=false;
};

enum DrawFlags : uint32_t {
    kDrawUnlit = 1,
    kDrawNoCastShadow = 2,
    kDrawNoReceiveShadow = 4,
    // drawn blended because of its opacity (tint.w < 1) but still writing depth: a faded solid object (view.entity_fx)
    // stays in front of the ground layers drawn after the translucent pass (paint layers, ground canvas, sprites)
    kDrawFadeDepth = 8,
    kDrawActorReveal = 128, // local main-view cutaway; never changes sun shadows
    // transparent object (Unity's transparent queue, ZWrite Off): every primitive goes to the blended pass even when opaque,
    // sorted back to front one by one (ortho cameras: depth along the view direction), without depth write, so a nearer
    // part drawn earlier is painted over by a farther part drawn later; casts no shadow. Its depth is written afterwards
    // (colour mask off), so ground layers drawn after the translucent pass stay under it. Also per material: "transparent"
    kDrawTransparent = 16,
    // static scenery (does not move for the whole map): receives a baked lightmap and is part of the scene
    // the light baker captures (Renderer3D::setModelCapture). Dynamic objects get light probes instead.
    kDrawStatic = 32,
    kDrawKeepShadow = 64, // preserve opaque shadow casting while the camera image fades
    kDrawWaterSurface = 256, // opt-in NEREID water shader at arbitrary world Y; not a game flag
    kDrawNereidCascade = 512, // opt-in vertically flowing water; never a planar reflection source
    // Ray tracing source class Foliage (grass, flowers, dense small plants): traced only with
    // Renderer3D::setRayTracingFoliage(true). No effect on rasterization.
    kDrawRtFoliage = 1024,
    // excluded from the seasonal snow coat (Lighting::snowCoat): animals, characters, anything that shakes snow off
    kDrawNoSnowCoat = 2048,
    // Use the same morph shader at rest and in motion on animated models.
    // Requires an uploaded morph stream. Trades rigid batching for stable
    // colour and shadow pipelines across zero-weight poses.
    kDrawKeepMorphPipeline = 4096,
};

} // namespace nemi::render
