// Post-processing contract between Renderer3D and its hook (Prisma.h): PostFrame and PostProcess.
#pragma once
#include "RenderSettings.h"
#include "CheckedSurfaceReceiverFrame.h"
#include "HybridAoReceiverRegion.h"
#include "LumaWeaveAoMotionRaster.h"
#include "MacroFocus.h"
#include "MacroScreenTiles.h"
#include "MacroSurfaceRayRasterBudget.h"
#include "MacroTemporalReceivers.h"
#include "PrismaMotionTextureInput.h"
#include "StaticSurfaceHistory.h"
#include "../gfx/Gfx.h"
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace aiverse::render {
class Renderer3D;
struct RtFrameResources;                // RtReflections.h (RT reflections, stage 4)

// Post-processing hook (engine/render/Prisma.h; PostFx.h is legacy-compatible). With an active hook, render() draws
// the scene into the hook's offscreen target instead of `screenPass`; resolvePrisma() then runs the
// effect chain into `screenPass` and leaves that pass open (UI and overlays drawn after it are not
// post-processed). Without a hook, or with no active effect, nothing changes and it costs nothing.
struct PostFrame { mat4 viewProj; float3 cameraPos; Lighting lighting; int width = 0, height = 0;
                   gfx::TextureHandle sunShadow; mat4 lightViewProj;
                   // Projection metadata for optional linear view-depth post FX.
                   // Ortho projection uses explicit -200..1000 clip bounds.
                   float depthNear = 0.5f, depthFar = 1000.0f;
                   bool orthographic = false;
                   // NDC projection jitter that an earlier temporal resolve (PrismaScreenLighting legacy TAA)
                   // already removed from the scene colour; viewProj still contains it, the scene depth too.
                   // Passes that add new pixels after that resolve (physical sky) unjitter by it. {0,0}: none.
                   float2 resolvedJitter{0, 0};
                   // The forward model SSR (Shaders.h ssrTrace, Renderer3D modelReflections) already traced the
                   // opaque PBR model pixels of this frame with their own roughness and split-sum weight: a
                   // screen-space reflection pass must not add a second reflection on them.
                   bool forwardModelReflections = false;
                   // Only the encoded main view, never an auxiliary pass.
                   macro::TemporalStamp macroTemporal{};
                   macro::RigidTemporalFrame macroRigidMotion{};
                   // Current-frame native replay, not an accepted temporal history.
                   macro::TemporalReceiverFrame macroReceivers{};
                   // Lens-only hint from the actual main-view detail counters.
                   macro::MacroFocusFrame macroFocus{};
                   // Project camera-relative positions without first multiplying by the world translation.
                   mat4 relativeViewProj{};
                   bool hasRelativeViewProj=false;
                 }; // sunShadow: empty when shadows are off
class PostProcess {
public:
    virtual ~PostProcess() = default;
    virtual bool active() const = 0;
    virtual bool linearScene() const { return false; }
    // Optional native HDR scene owner negotiation. Request applies to the
    // next scenePass only; the published handle must be that actual scene
    // colour with storage usage. Default wrappers/providers stay inert.
    virtual void requestMacroTileComposition(bool) {}
    virtual gfx::TextureHandle macroTileCompositionTarget() const { return {}; }
    // Optional CPU scheduling history owned by the active presentation view.
    // No stable view owner means stateless scheduling, never shared history.
    virtual macro::ScreenTileHistory* macroTileHistory() {return nullptr;}
    // Optional view-owned completed GPU timing policy. Default providers
    // remain stateless and cannot raise the authored analytic budget.
    virtual macro::SurfaceRayBudgetLimits macroSurfaceRayBudgetLimits(uint64_t sites,uint32_t,uint32_t,bool){
        return macro::fixedSurfaceRayLimits(sites);
    }
    // Optional bounded, current-frame receiver replay. Owner keeps scratch
    // alive through the real submission fence; no history allocation here.
    virtual bool wantsMacroReceiverReplay() const {return false;}
    virtual macro::TemporalReceiverTargets macroReceiverReplayTargets(
            int,int,gfx::TextureHandle) {return {};}
    virtual macro::TemporalReceiverTargets macroReceiverNativeTargets(
            int,int,gfx::TextureHandle) {return {};}
    // Optional authored ray of the screen-space reflections (world length, world thickness, screen
    // steps): the renderer's forward water/model SSR then follows the same recipe as the post pass.
    virtual bool screenReflectionRay(float& maxDistance, float& thickness, int& steps) const {
        (void)maxDistance; (void)thickness; (void)steps; return false;
    }
    // True only while the post chain is accumulating a reprojection-validated HDR history.
    // Shadow sample scrambling must never be enabled without a temporal resolve pass.
    virtual bool temporalShadowResolve() const { return false; }
    // True while the post chain resolves the final HDR colour temporally (canonical temporal resolve):
    // stochastic screen-space terms (SSR ray offsets) may then vary per frame and be averaged.
    virtual bool temporalColorResolve() const { return false; }
    // Optional sky for an auxiliary view (planar mirrors outdoors): composite the post chain's own sky
    // (PRISMA physical sky: atmosphere, clouds, sun) over `sceneColor` where `sceneDepth` is empty, into
    // `target` (same size; scratchDepth = a depth target of that size). `view` describes that view.
    virtual bool drawSkyInto(gfx::Device& dev, const PostFrame& view, gfx::TextureHandle sceneColor,
                             gfx::TextureHandle sceneDepth, gfx::TextureHandle target, gfx::TextureHandle scratchDepth) {
        (void)dev; (void)view; (void)sceneColor; (void)sceneDepth; (void)target; (void)scratchDepth; return false;
    }
    // World boxes outside which no receiver can get light from this producer (a bounded light grid, the
    // rooms it is declared for): the renderer draws only models overlapping one of them into the receiver
    // passes. Empty = no bound. Box = {min, max}.
    virtual void receiverBounds(std::vector<std::pair<float3, float3>>& boxes) const { boxes.clear(); }
    // Independent lighting owners must not silently add the same local light twice.
    virtual bool supportsLegacyLocalSurfaceLighting()const{return false;}
    // Legacy direct ownership is independent of sun visibility. A wrapper
    // owning local direct light can refuse the legacy virtual receiver even
    // before negotiating this frame's auxiliary targets.
    virtual bool allowsLegacyLocalVsmDirect()const{return true;}
    // Only a certified material-only auxiliary producer can coexist with
    // the primary directional virtual colour pass.
    virtual bool allowsSunVsmMaterialReceivers()const{return false;}
    // Independent of last frame's negotiated receiver targets. A strict
    // provider certifies the current explicit scene and occluder revision.
    virtual CheckedSurfaceReceiverPlan planCheckedSurfaceReceivers(uint64_t)const{return {};}
    virtual void acceptCheckedSurfaceReceiverFrame(CheckedSurfaceReceiverPlan,bool) {}
    // Only a post owner implementing graph-current-only stamp rejection
    // can opt into this experimental temporal route. Other hosts stay baked.
    virtual bool acceptsMacroSurfaceRayTemporal() const { return false; }
    virtual bool wantsMaterialReceiverPass() const { return false; }
    virtual gfx::PassDesc materialReceiverPass(int,int) { return {}; }
    virtual void materialReceiverPublished(gfx::TextureHandle,int,int) {}
    // Optional HIGH-quality PBR normal+roughness receiver. Independent depth
    // attachment; producer must ensure it belongs to this same frame/view.
    virtual bool wantsSurfaceReceiverPass() const { return false; }
    virtual gfx::PassDesc surfaceReceiverPass(int,int) { return {}; }
    virtual void surfaceReceiverPublished(gfx::TextureHandle,int,int) {}
    // Optional shared surface G-buffer (SurfaceGBuffer.h: oct normal, roughness, metallic) written by
    // the opaque model pass as a second MRT colour. Requested per frame; without any request the
    // renderer allocates nothing and keeps every shader and pass unchanged. Delivered after the
    // opaque models and before resolve(); invalid handle = not written this frame.
    virtual bool wantsSurfaceGBuffer() const { return false; }
    virtual void acceptSurfaceGBuffer(gfx::TextureHandle, int, int) {}
    // Optional opaque-only indirect diffuse sideband, with renderer-owned
    // RGBA16F lobe and storage output (16 logical bytes per full-res pixel).
    // Zero disables. Called outside passes before mirrors/transparency/UI.
    // Outside GPU passes, after scene staging and before RT/MRT admission.
    virtual void prepareOpaqueAoGeometry(Renderer3D&) {}
    // Current-frame opt-in local shadow sidecar handoff outside encoders.
    virtual void acceptLocalVsmShadowPacket(Renderer3D&) {}
    virtual uint64_t opaqueIndirectDiffuseTargetBudget() const { return 0; }
    virtual hybrid::HybridAoReflectionReplayRequest opaqueAoReflectionReplayRequest() const {return {};}
    virtual void acceptOpaqueAoReplayReference(gfx::TextureHandle) {}
    virtual hybrid::HybridAoMotionRasterRequest opaqueAoMotionRasterRequest(int,int) const {return {};}
    // Borrowed CPU rows and same-pass identity texture are valid only until the
    // immediately following resolveOpaqueIndirectDiffuse callback returns.
    virtual void acceptOpaqueAoMotionRaster(gfx::TextureHandle,std::span<const hybrid::HybridAoRigidMotionRow>) {}
    virtual void resolveOpaqueIndirectDiffuse(gfx::Device&,gfx::TextureHandle,gfx::TextureHandle,
        gfx::TextureHandle,gfx::TextureHandle,gfx::TextureHandle,const mat4&,int,int) {}
    // Optional hardware ray-traced reflections (RtReflections.h). True only while the consumer can
    // use them on this device (ray tracing + bindless tables): the renderer then enables its RtScene,
    // the material tables and the specular G-buffer (two more MRT outputs, SurfaceGBuffer.h) and
    // publishes the frame's TLAS/tables before resolve(). acceptRayTracing is called every such
    // frame, with available=false and a reason when nothing can be traced.
    virtual bool wantsRayTracedReflections() const { return false; }
    // Geometry-only consumers (AO, GI) must not disable the forward SSR.
    virtual bool wantsRayTracingScene() const { return wantsRayTracedReflections(); }
    virtual bool wantsSpecularGBuffer() const { return wantsRayTracedReflections(); }
    virtual void acceptRayTracing(const RtFrameResources&) {}
    // Specular G-buffer of the same opaque pass: W (split-sum weight) and E (environment specular
    // radiance the model added). Invalid handles = not written this frame.
    virtual void acceptSpecularGBuffer(gfx::TextureHandle, gfx::TextureHandle, int, int) {}
    virtual gfx::PassDesc scenePass(const gfx::PassDesc& out, int w, int h) = 0;
    virtual void resolve(gfx::Device& dev, const gfx::PassDesc& out, const PostFrame& frame) = 0;
    // Optional read-only presentation bridge for object motion vectors.
    virtual bool wantsObjectMotionVectors() const { return false; }
    // Only post owners that can invalidate their camera/colour history
    // on a static-surface discontinuity explicitly admit this route.
    virtual bool supportsStaticSurfaceHistory()const{return false;}
    // True when this notification invalidated the receiver's history.
    virtual bool acceptStaticSurfaceHistory(std::span<const StaticSurfaceHistoryKey>,bool) {return false;}
    virtual gfx::TextureHandle objectMotionSceneDepth() const { return {}; }
    // Monotonic per-view camera-cut epoch. Default hook remains inert.
    virtual uint64_t objectMotionEpoch(uint64_t viewId) const { (void)viewId; return 0; }
    virtual bool objectMotionContext(uint64_t& viewId, mat4& previousViewProj) const {
        (void)viewId; (void)previousViewProj; return false;
    }
    virtual void acceptObjectMotionVectors(gfx::TextureHandle) {}
    // Typed bridge: newer producers declare full-size signed RGBA16F.
    // By default, forward to old implementations for compatibility.
    virtual void acceptObjectMotionVectors(MotionTextureInput input) {
        acceptObjectMotionVectors(input.texture);
    }
    // Optional borrowed current-frame reactive coverage (R=0..1).
    virtual void acceptMotionReactiveMask(gfx::TextureHandle) {}
    virtual void acceptMotionReactiveMask(MotionTextureInput input) {
        acceptMotionReactiveMask(input.texture);
    }
};

} // namespace aiverse::render
