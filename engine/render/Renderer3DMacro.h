// MACRO micro-surface side of the forward renderer: selected opaque commands, local tile replay, surface rays, temporal
// receivers and the checked receiver group.
#pragma once
#include "CheckedSurfaceReceiverFrame.h"
#include "MacroAnalytic.h"
#include "MacroFocus.h"
#include "MacroScreenDemand.h"
#include "MacroSelectedCommands.h"
#include "MacroSurfaceRayRasterBudget.h"
#include "MacroTemporalReceivers.h"
#include "MacroTileScratchPool.h"
#include "Renderer3DItems.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class MacroSurfacePass {
public:
    using DrawItem = renderer3d_detail::DrawItem;
    using ModelItem = renderer3d_detail::ModelItem;
    // Experimental per-view replay hook. Registered after beginScene and
    // before render, consumed once after the final opaque draw (including
    // mirrors) and before transparency. No default producer is installed.
    // The producer MUST replay the same selected geometry, projection and
    // every occluder, publish native centre metadata and use the exact
    // fence/epoch/viewport below. The borrowed scene depth is READ ONLY.
    // Callback may encode its own offscreen passes/compute; it must return
    // with all encoders closed and keep resources alive through the fence.
    struct MacroOpaqueTileContext {
        uint64_t fence=0,viewEpoch=0;
        gfx::TextureHandle sceneColor{},sceneDepth{};
        mat4 viewProjection{};
        bool clipDepthZeroToOne=true;
        const macro::ScreenTilePlan& plan;
        // Actual encoded main-opaque command members, including occluders.
        // Borrowed only for this callback; never retain source slots or GPU handles across views.
        std::span<const macro::SelectedOpaqueCommand> selectedCommands{};
        float sceneClear[4]{}; // actual scene-linear opaque clear colour
        macro::ScreenTileHistory* schedulingHistory=nullptr; // borrowed for this callback only
    };
    using MacroOpaqueTilePass=std::function<void(gfx::Device&,const MacroOpaqueTileContext&)>;
    struct MacroLocalTileStats {
        uint32_t planned=0,encoded=0,failed=0,scratchUnavailable=0;
        uint32_t surfaceRayBudgetSkipped=0; // no scratch/pass was attempted
        uint32_t retainedTiles=0,deferredPromotions=0,submissionJobLimit=0;
        uint64_t drawAttempts=0;
        // Planned/encoded work counters, not GPU completion or refined-pixel coverage.
        uint32_t replayJobLimit=0,drawLimitedJobs=0,uniqueDemands=0,skippedTiles=0,downgradedTiles=0;
        uint64_t replayDrawsPerPass=0,plannedSamples=0,plannedPixels=0,encodedSamples=0,encodedPixels=0;
        macro::AdaptiveReplayLimits adaptive{};
        uint64_t adaptiveSampleBudget=0;
        macro::ReplayFairGrant fairness{};
        macro::TileScratchAcquireStats scratch{};
        bool unsupportedScene=false;
    };
    // Only the explicit checked MACRO route keeps a bounded per-view
    // snapshot of the actual selected direct primitive. No new GPU mesh.
    struct CheckedModelMacroItem {
        uint32_t slot=0;
        uint8_t mode=0,seen=0;
        ModelItem selected{};
        Material material{};
        uint64_t geometryRevision=0,materialRevision=0;
        gfx::BufferHandle vb{},ib{};
        uint32_t gpuFirstIndex=0,gpuBaseVertex=0;
        std::array<gfx::TextureHandle,6> textures{};
        std::shared_ptr<const UploadedMacroHeightGeneration> height;
        macro::AnalyticGpuParams params{};
    };
    // GPU ICB group index refers to the current frame's prepared token,
    // never to a CPU draw reconstructed from its source range.
    struct MacroReceiverBatch {
        uint32_t count=0; bool cpuMdi=false; bool gpuStrata=false;
        uint32_t gpuIcbGroup=UINT32_MAX;
    };
    bool prepareCheckedReceivers(Renderer3D& r, CheckedSurfaceReceiverPlan plan,
        const std::function<bool(const Model&,const Material&)>& retainedSource);
    void cancelCheckedReceivers()noexcept;
    bool beginTileDemandCollection(Renderer3D& r,
            uint32_t demandCap=macro::maxScreenTileDemands,
            uint32_t visitCap=macro::maxScreenDemandVisits);
    bool setOpaqueTilePass(Renderer3D& r, uint64_t tileSampleBudget,uint32_t maxJobs,MacroOpaqueTilePass fn,
                               macro::ScreenTileOrder order=macro::ScreenTileOrder::Scanline,
                               gfx::PixelFormat sampleFormat=gfx::PixelFormat::RGBA16F);
    bool bindModel(Renderer3D& r, const macro::TileReplayContext& context,
                            const macro::SelectedOpaqueCommand& command);
    bool enableLocalTiles(Renderer3D& r, uint64_t sampleBudget=8ull*32u*32u*16u,
                               uint32_t maxJobs=macro::maxTileScratchSlots);
    static bool modelReceiverCandidate(const ModelItem&)noexcept;
    bool checkedItemCurrent(const Renderer3D& r, const CheckedModelMacroItem&)const;
    bool checkedViewCurrent(const Renderer3D& r)const;
    bool checkedReceiversComplete(const Renderer3D& r)const noexcept;
    bool encodeCheckedReceivers(Renderer3D& r);
    bool slabCandidate(const Renderer3D& r, const ModelItem& item)const;
    void noteTileDemand(Renderer3D& r, const ModelItem& item,int phase,uint8_t appliedMacro,bool gpuSelection=false,
                            bool surfaceGraph=false);
    void recordSelectedModel(Renderer3D& r, uint32_t sourceSlot,int phase,
            macro::SelectedOpaqueCommand command);
    bool canBindModel(const Renderer3D& r, const macro::SelectedOpaqueCommand& command)const;
    bool canBindCustom(const Renderer3D& r, const macro::SelectedOpaqueCommand& command)const;
    bool canBindMesh(const Renderer3D& r, const macro::SelectedOpaqueCommand& command)const;
    bool bindMesh(Renderer3D& r, const macro::TileReplayContext& context,
                          const macro::SelectedOpaqueCommand& command);
    bool initTileMeshPipelines(Renderer3D& r);
    void runLocalTiles(Renderer3D& r, const MacroOpaqueTileContext& context);
    void replayTemporalReceivers(Renderer3D& r, PostProcess& post,const gfx::PassDesc& mainPass,int w,int h);
    uint32_t strataRayBound(const Renderer3D& r, const ModelItem& item,const GpuIndexedSelectionPacket& packet)const;
    bool portableReceiverCandidate(const Renderer3D& r, const ModelItem& item) const;
    bool makeTemporalReceiverSource(const Renderer3D& r, const macro::SelectedOpaqueCommand& cmd,
            macro::TemporalReceiverSource& source,bool allowFrameLocal=false) const;
    bool batchAnalyticEligible(const Renderer3D& r, const uint32_t* items,uint32_t count,int phase) const;
    uint8_t batchScreenDetail(const Renderer3D& r, const uint32_t* items,uint32_t count,int phase) const;
    bool icbMaterialEligible(const Renderer3D& r, const ModelItem& item) const;
    bool canSubmitHomogeneousIcbGroup(const Renderer3D& r, uint32_t group,std::span<const uint32_t> members,
            bool requireReceiverOwners)const;
    uint64_t icbRayIndices(const Renderer3D& r, uint32_t group,std::span<const uint32_t> members)const;
    bool renderReceiverMrt(Renderer3D& r, const gfx::PassDesc& mainPass,int w,int h,
            std::span<const uint32_t> sorted,std::span<const MacroReceiverBatch> batches);
    // MACRO opaque finalize of render() (Renderer3DOpaqueReplay.cpp): temporal proof / receiver replay, local tiles.
    void finishTemporalOpaque(Renderer3D& r, const gfx::PassDesc& mainPass, int sw, int sh,
                                   bool rigidInventory, bool receiverInventory, bool macroCommandsComplete);
    void renderOpaqueTiles(Renderer3D& r, const gfx::PassDesc& mainPass, int sw, int sh, bool macroCommandsComplete);
    const MacroOpaqueTilePass& macroOpaqueTilePass() const { return macroOpaqueTilePass_; }
    const gfx::PassDesc* macroReceiverMrtPass() const { return macroReceiverMrtPass_; }
    const macro::SelectedOpaqueCommands& macroSelectedCommands() const { return macroSelectedCommands_; }
    bool macroSlabCaptureReady() const { return macroSlabCaptureReady_; }
    bool macroSurfaceRayEnabled() const { return macroSurfaceRayEnabled_; }
    bool macroSurfaceRayMainPass() const { return macroSurfaceRayMainPass_; }
    bool macroTemporalTracking() const { return macroTemporalTracking_; }
    void countRefusal(const char* reason) { ++macroRefusals_[reason]; }
    void dropSurfaceRaySources() { macroSurfaceRaySources_.reset(); }
    bool macroAutoDetail() const { return macroAutoDetail_; }
    void shutdownTilePrograms(gfx::Device& dev);
    void clearScene() noexcept;   // selections, receivers, tile requests and counters of one scene

private:
    friend class Renderer3D;   // the frame schedule and the public API
    std::array<gfx::ShaderHandle,3> macroTileMeshShaders_{};
    std::array<gfx::PipelineHandle,3> macroTileMeshPipes_{};
    bool macroTileMeshAttempted_=false;
    CheckedSurfaceReceiverPlan checkedModelMacroPlan_{};
    std::vector<CheckedModelMacroItem> checkedModelMacroItems_;
    uint64_t checkedModelMacroFrame_=0,checkedModelMacroFence_=0;
    mat4 checkedModelMacroVP_{};
    float3 checkedModelMacroEye_{},checkedModelMacroToward_{};
    bool checkedModelMacroOrtho_=false;
    int checkedModelMacroQuality_=0;
    macro::ScreenDemandCollector macroTileDemandCollector_;
    macro::SelectedOpaqueCommands macroSelectedCommands_;
    MacroOpaqueTilePass macroOpaqueTilePass_;
    uint64_t macroOpaqueTileSampleBudget_=0;
    uint32_t macroOpaqueTileMaxJobs_=0;
    macro::ScreenTileOrder macroOpaqueTileOrder_=macro::ScreenTileOrder::Scanline;
    gfx::PixelFormat macroOpaqueTileSampleFormat_=gfx::PixelFormat::RGBA16F;
    bool macroLocalTilesRequested_=false;
    uint64_t macroTileActiveViewEpoch_=0;
    macro::TileScratchPool macroTileScratch_;
    macro::ReplayViewScheduler macroReplayViewScheduler_;
    MacroLocalTileStats macroLocalTileStats_{};
    bool macroAutoDetail_=false;
    const Model* macroInspectedModel_=nullptr;
    std::vector<std::array<uint64_t,4>> macroInspectedTiers_;
    std::map<std::string,uint64_t> macroRefusals_;
    std::array<uint64_t,4> macroDetailDraws_{},macroThinDetailDraws_{},macroGranularDetailDraws_{},macroWindDetailDraws_{};
    bool macroSlabCaptureReady_=false;
    uint64_t macroSlabDraws_=0;
    bool macroSurfaceRayEnabled_=false,macroSurfaceRayMainPass_=false,macroSurfaceRayAdaptive_=false;
    bool macroSurfaceRayTemporal_=false,macroSurfaceRayHistory_=false;
    uint32_t macroSurfaceRayWidth_=0,macroSurfaceRayHeight_=0;
    macro::SurfaceRayRasterBudget macroSurfaceRayBudget_;
    std::shared_ptr<macro::SurfaceRaySourceCache> macroSurfaceRaySources_;
    macro::TemporalStamp macroTemporalStamp_{},macroTemporalIdentityStamp_{};
    macro::RigidTemporalFrame macroRigidMotion_{};
    std::vector<macro::TemporalReceiverSource> macroReceiverSources_;
    macro::TemporalReceiverFrame macroReceiverFrame_{};
    // Armed only around the original main opaque renderModels invocation.
    const gfx::PassDesc* macroReceiverMrtPass_=nullptr;
    bool macroTemporalTracking_=false;
    bool macroPortableReplaySeen_=false; // always veto canonical fallback after local replay
};

} // namespace aiverse::render
