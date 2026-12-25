// Virtual shadow maps of the forward renderer: sun and local caster pages, receiver feedback, borrowed publications and
// the programs that light from them.
#pragma once
#include "Renderer3DItems.h"
#include "Renderer3DSunShadow.h"
#include "SunShadowAudience.h"
#include "SunVsmResidentRasterPolicy.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class VirtualShadowPass {
public:
    using ShadowBoundsState = SunShadowMapPass::ShadowBoundsState;
    using ModelItem = renderer3d_detail::ModelItem;
    struct LocalVsmSurfaceStats{
        bool requested=false,admitted=false;
        uint64_t bindingFence=0,meshDraws=0,pipelineFallbacks=0;
        uint64_t modelDraws=0,combinedMeshDraws=0,combinedModelDraws=0;
        uint64_t dynamicGiModelDraws=0,environmentModelDraws=0,predeformedModelDraws=0,animatedModelDraws=0,bakedModelDraws=0,animatedMaskModelDraws=0,windModelDraws=0;
        uint64_t animatedInstancedDraws=0,animatedInstanceMembers=0;
        size_t lights=0,mapLights=0;
    };
    struct SunVsmLightingStats {
        bool requested=false,admitted=false;
        uint64_t bindingFence=0;
        uint64_t meshDraws=0,modelDraws=0;
        uint64_t terrainDraws=0,conventionalTerrainDraws=0;
        uint64_t waterDraws=0,conventionalWaterDraws=0;
        uint64_t conventionalMeshDraws=0,conventionalModelDraws=0;
        uint64_t pipelineFallbacks=0,predeformedModelDraws=0,animatedModelDraws=0,bakedModelDraws=0,animatedMaskModelDraws=0,windModelDraws=0;
        uint64_t animatedInstancedDraws=0,animatedInstanceMembers=0;
        bool borrowedPages=false,secondaryFeedbackPreservedPrimary=false;
        bool borrowCohortChecked=false,borrowCohortMatched=false;
        uint8_t borrowCohortResult=1; // SunVsmCohortComparison::Unavailable
        size_t borrowCohortRecords=0,borrowCohortExclusions=0,borrowCohortCpuBytes=0;
        double borrowCohortCompareUs=0;
        size_t secondaryDemandViews=0,secondaryDemandRejected=0,secondaryDemandOutside=0;
        size_t secondaryDemandDuplicates=0,secondaryDemandOmitted=0;
        uint64_t residentStrataModelDraws=0; // actual exact indexed VSM receiver draws
        // Separate approximate directional experiment; never counted as
        // exact parity. Conventional includes refused/disabled VSM.
        uint64_t coarseResidentVirtualDraws=0,coarseResidentConventionalDraws=0;
    };
    bool setSunVsmAudience(Renderer3D& r, const SunVsmAudience&);
    std::weak_ptr<const SunVsmPagePublication> publishSunVsmForViews(Renderer3D& r, uint64_t ownerPublication);
    bool requestBorrowedSunVsmLighting(Renderer3D& r, std::weak_ptr<const SunVsmPagePublication>,
        const SunVsmAudience&,uint64_t ownerPublication,uint64_t worldEpoch);
    bool requestCheckedBorrowedSunVsmLighting(Renderer3D& r, std::weak_ptr<const SunVsmPagePublication>,
        const SunVsmAudience&,uint64_t ownerPublication,uint64_t worldEpoch,uint64_t alphaEpoch=0);
    bool setSunVsmSecondaryDemand(Renderer3D& r, const SunVsmSecondaryDemand&);
    bool requestSecondarySunVsmFeedback(Renderer3D& r, std::shared_ptr<SunShadowReceiverFeedback>,
        const SunVsmAudience&,const SunVsmWorldBounds&,uint64_t worldEpoch);
    bool configureVirtualShadowPagePools(int totalPages,int directionalPerDomain,int localPages);
    bool requestLocalVsmCasterPages(Renderer3D& r, uint64_t worldEpoch,uint64_t alphaEpoch=0,
        size_t faceBudget=16,int totalPageJobs=kSunVsmMaxPageJobs);
    bool requestLocalVsmSurfaceLighting(Renderer3D& r, uint64_t worldEpoch,uint64_t alphaEpoch=0,
        size_t faceBudget=16,int totalPageJobs=kSunVsmMaxPageJobs);
    bool requestLocalVsmLumaCasterPages(Renderer3D& r, const LumaWeaveRegistry& sources,
        uint64_t worldEpoch,uint64_t alphaEpoch=0,size_t faceBudget=16,
        int totalPageJobs=kSunVsmMaxPageJobs,uint64_t geometryRevision=0);
    bool buildLumaVsmGpuPacket(const Renderer3D& r, const LumaGpuInputPacket& sources,uint64_t geometryRevision,
        LumaVsmGpuPacket& out)const;
    bool setSunVsmSourceBounds(Renderer3D& r, float3 lo,float3 hi);
    bool requestSunVsmCasterPages(Renderer3D& r, uint64_t certifiedWorldEpoch,uint64_t certifiedAlphaEpoch=0,
                                  bool splitStaticDynamic=false,int pageJobs=kSunVsmMaxPageJobs);
    void rejectSunVsmCasterSource() noexcept;
    bool sunVsmContainsSourceBounds(float3 lo,float3 hi)const noexcept;
    bool addSunVsmTerrainCasterSource(Renderer3D& r, const SunVsmCasterDraw& record);
    bool setSunVsmFixedTerrainBase(Renderer3D& r, bool enabled);
    bool excludeSunVsmCasterSource(float3 lo,float3 hi);
    bool requestSunVsmLighting(Renderer3D& r, uint64_t certifiedWorldEpoch,uint64_t certifiedAlphaEpoch=0,
                               bool splitStaticDynamic=false,int pageJobs=kSunVsmMaxPageJobs);
    bool submitCheckedSunVsmResidentPacket(Renderer3D& r, const strata::ResidentViewPacket&,
        const Model& original,const mat4& world,uint32_t layers=1);
    bool submitDiagnosticSunVsmCoarseResidentPacket(Renderer3D& r, const strata::ResidentViewPacket&,
        const Model& original,const mat4& world,uint32_t layers=1,
        SunVsmCoarseReceiverMode mode=SunVsmCoarseReceiverMode::Conventional);
    void captureSunVsmModel(Renderer3D& r, const ModelDraw& d,const strata::PortableSource* portable=nullptr);
    void renderSunVsmCasterPages(Renderer3D& r);
    bool prepareSunVsmColour(Renderer3D& r, const gfx::PassDesc& pass,int width,int height);
    bool bindSunVsmReceiverTextures(Renderer3D& r);
    bool sunVsmColourResourcesCurrent(const Renderer3D& r)const;
    std::shared_ptr<const SunVsmPagePublication> currentBorrowedSunVsm(const Renderer3D& r)const;
    void collectSunVsmImmediateCasters(Renderer3D& r, SunVsmCasterRoster&);
    gfx::PipelineHandle sunVsmLitPipeline(Renderer3D& r, bool combined=false,bool waterBlend=false);
    gfx::PipelineHandle localVsmSurfaceLitPipeline(Renderer3D& r);
    bool localVsmSurfaceModelCurrent(const Renderer3D& r)const;
    bool bindLocalVsmSurfaceModel(Renderer3D& r, bool combined=false);
    uint64_t sunVsmAlphaEpoch() const { return sunVsmAlphaEpoch_; }
    bool sunVsmSplitRequested() const { return sunVsmSplitRequested_; }
    bool sunVsmColourRequested() const { return sunVsmColourRequested_; }
    void countTerrainDraw(bool virtualReceiver) {
        ++(virtualReceiver?sunVsmLightingStats_.terrainDraws:sunVsmLightingStats_.conventionalTerrainDraws);
    }
    void countReceiverFallback() { ++sunVsmLightingStats_.pipelineFallbacks; }
    void resetScene() noexcept;       // requests, demand and statistics of one scene
    void beginScene();
    void discardScene() noexcept;     // the scene was abandoned: caster pages stop collecting
    void shutdown(Renderer3D& r);     // the device is idle

private:
    friend class Renderer3D;   // the frame schedule and the public API

    std::shared_ptr<SunShadowReceiverFeedback> sunVsmReceiverFeedback_;
    std::shared_ptr<const SunVsmSecondaryDemand> sunVsmSecondaryDemand_;
    std::shared_ptr<SunShadowReceiverFeedback> sunVsmSecondaryFeedback_;
    ShadowBoundsState sunVsmSecondaryFeedbackBounds_{};
    SunVsmAudience sunVsmSecondaryFeedbackAudience_{};
    uint64_t sunVsmSecondaryFeedbackEpoch_=0;
    bool sunVsmSecondaryFeedbackPrepared_=false;
    std::shared_ptr<VirtualShadowLightRegistry> localVsmRegistry_;
    std::shared_ptr<LocalShadowReceiverFeedback> localVsmFeedback_;
    std::shared_ptr<LocalVsmCasterPages> localVsmCasterPages_;
    std::shared_ptr<const LumaWeaveRegistry> localVsmLumaSources_;
    uint64_t localVsmLumaGeometryRevision_=0;
    bool localVsmCasterRequested_=false,localVsmOnly_=false;
    bool localVsmSurfaceRequested_=false,localVsmSurfaceAttempted_=false;
    gfx::ShaderHandle localVsmSurfaceShader_{};
    gfx::PipelineHandle localVsmSurfacePipe_{};
    LocalVsmSurfaceStats localVsmSurfaceStats_{};
    // Borrowed only for the synchronous primary opaque model pass.
    const LocalVsmSurfacePacket* localVsmSurfaceModelPacket_=nullptr;
    int vsmDirectionalPhysicalPages_=1024,vsmLocalPhysicalPages_=256;
    uint64_t localVsmFeedbackEpoch_=0;
    size_t localVsmFaceBudget_=16;
    bool localVsmFeedbackPrepared_=false,localVsmGroundPrepared_=false;
    ShadowBoundsState sunVsmSourceBounds_{};
    SunVsmAudience sunVsmAudience_{};
    bool sunVsmAudienceChanged_=false;
    bool sunVsmBorrowRequested_=false,sunVsmBorrowChecked_=false,sunVsmBorrowMatched_=false;
    std::weak_ptr<const SunVsmPagePublication> sunVsmBorrowed_;
    uint64_t sunVsmBorrowOwner_=0,sunVsmBorrowEpoch_=0;
    uint64_t sunVsmFeedbackEpoch_=0;
    bool sunVsmFeedbackPrepared_=false;
    std::shared_ptr<SunVsmCasterPages> sunVsmCasterPages_;
    std::array<gfx::PipelineHandle,2> sunVsmRigidModelPipes_{};
    gfx::ShaderHandle sunVsmTerrainShader_{};
    gfx::PipelineHandle sunVsmTerrainPipe_{};
    bool sunVsmTerrainAttempted_=false,sunVsmFixedTerrainBase_=false;
    bool sunVsmCasterRequested_=false,sunVsmCasterCollecting_=false,sunVsmCasterPipesAttempted_=false;
    uint64_t sunVsmCasterEpoch_=0,sunVsmAlphaEpoch_=0;
    int sunVsmPageJobs_=kSunVsmMaxPageJobs;
    bool sunVsmColourRequested_=false,sunVsmColourPass_=false,sunVsmSplitRequested_=false;
    std::array<bool,6> sunVsmLitAttempted_{};
    std::array<gfx::ShaderHandle,6> sunVsmLitShader_{};
    std::array<gfx::PipelineHandle,6> sunVsmLitPipe_{};
    SunVsmLightingStats sunVsmLightingStats_{};
};

} // namespace aiverse::render
