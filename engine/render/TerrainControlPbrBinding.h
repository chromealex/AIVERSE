// Per-view terrain material publication. Phase tables use the same Device
// allocation ledger and real completion timeline as the geometry/control atlases.
#pragma once
#include "engine/render/TerrainControlAtlasPool.h"
#include "engine/render/TerrainControlFarPool.h"
#include "engine/render/TerrainControlMacroRelief.h"
#include "engine/render/TerrainControlMaterial.h"
#include "engine/render/TerrainControlVirtualBinding.h"
#include "engine/render/GeometryClipmapDrawData.h"
#include <functional>
#include <limits>

namespace aiverse::render {
struct TerrainControlPhaseKey {
    int64_t originXcm=0,originZcm=0;
    std::array<uint32_t,32> repeats{};
    bool operator==(const TerrainControlPhaseKey&)const=default;
};
inline constexpr uint32_t kTerrainControlPhaseWidth=384,kTerrainControlPhaseHeight=32;
inline constexpr size_t kTerrainControlPhaseBytes=size_t(kTerrainControlPhaseWidth)*kTerrainControlPhaseHeight*16;

inline TerrainControlPhaseKey terrainControlPhaseKey(const terrain::TerrainMaterialPalette& palette,
        GeometryClipmapRenderOriginCm origin) {
    terrain::validateTerrainMaterialPalette(palette);
    TerrainControlPhaseKey key{origin.x,origin.z,{}};
    for(size_t i=0;i<32;++i)if(palette[i])key.repeats[i]=palette[i]->repeatCm;
    return key;
}
inline std::vector<std::array<float,4>> buildTerrainControlPhaseTable(const TerrainControlPhaseKey& key) {
    std::vector<std::array<float,4>> out(size_t(kTerrainControlPhaseWidth)*kTerrainControlPhaseHeight);
    for(uint32_t slot=0;slot<32;++slot)if(key.repeats[slot])
        for(uint8_t r=0;r<16;++r)for(uint8_t s=0;s<8;++s) {
            const auto v=terrainControlUvTransform(key.repeats[slot],r,s,key.originXcm,key.originZcm);
            const size_t i=size_t(slot)*kTerrainControlPhaseWidth+(uint32_t(r)*8+s)*3;
            out[i]={float(v.rowX[0]),float(v.rowX[1]),float(v.rowZ[0]),float(v.rowZ[1])};
            // Store phase separately from the absolute detile anchor. Split
            // signed patch indices into exactly representable float parts.
            auto phase=v.detilePhase;auto patch=v.detilePatch;
            for(size_t k=0;k<2;++k)if(float(phase[k])>=4.f){phase[k]=0;++patch[k];}
            out[i+1]={float(phase[0]),float(phase[1]),0,0};
            out[i+2]={float(patch[0]/65536),float(patch[1]/65536),
                      float(patch[0]%65536),float(patch[1]%65536)};
        }
    return out;
}
inline gfx::TextureDesc terrainControlPhaseTextureDesc() {
    gfx::TextureDesc d{};d.width=kTerrainControlPhaseWidth;d.height=kTerrainControlPhaseHeight;
    d.format=gfx::PixelFormat::RGBA32F;d.filter=gfx::Filter::Nearest;d.mipLevels=1;
    d.label="Terrain control UV phase table";return d;
}

struct TerrainControlPhaseView {TerrainControlPhaseKey key;};
using TerrainControlPhaseLease=std::shared_ptr<const TerrainControlPhaseView>;

class TerrainControlPhasePool final {
    struct Slot {
        gfx::TextureHandle texture{};
        TerrainControlPhaseLease lease;
        uint64_t fence=0;
        bool charged=false;
    };
public:
    explicit TerrainControlPhasePool(uint32_t capacity=6){
        if(!capacity||capacity>32)throw std::invalid_argument("TerrainControl phase capacity");
        slots_.resize(capacity);
    }
    TerrainControlPhasePool(const TerrainControlPhasePool&)=delete;
    TerrainControlPhasePool& operator=(const TerrainControlPhasePool&)=delete;
    ~TerrainControlPhasePool(){assert(!device_&&"TerrainControl phase explicit shutdown required");}
    TerrainControlPhaseLease prepare(gfx::Device& d,const TerrainControlPhaseKey& key) {
        const auto fence=d.gpuSubmissionFence();
        if(!fence||!d.gpuHealthy()||!d.canUpdateSharedBuffers()||
           !d.supports(gfx::PixelFormat::RGBA32F)||(device_&&device_!=&d))return {};
        for(const auto& slot:slots_)if(slot.lease&&slot.lease->key==key)return slot.lease;
        Slot* selected=nullptr;
        for(auto& slot:slots_) {
            if(slot.lease&&slot.lease.use_count()>1)continue;
            if(slot.fence>d.gpuCompletedFence())continue;
            selected=&slot;if(!slot.texture.valid())break;
        }
        if(!selected)return {};
        auto data=buildTerrainControlPhaseTable(key);
        auto lease=std::make_shared<const TerrainControlPhaseView>(TerrainControlPhaseView{key});
        if(!device_) {
            auto budget=d.acquireGpuAllocationBudget();if(!budget)return {};
            budget_=std::move(budget);device_=&d;
        }
        auto& slot=*selected;
        if(!slot.texture.valid()) {
            if(!budget_->reserve(kTerrainControlPhaseBytes))return {};
            try{slot.texture=d.createTexture(terrainControlPhaseTextureDesc());}
            catch(...){budget_->retire(kTerrainControlPhaseBytes,0);throw;}
            if(!slot.texture.valid()){budget_->retire(kTerrainControlPhaseBytes,0);return {};}
            slot.charged=true;
        }
        slot.lease.reset();slot.fence=fence;lastFence_=std::max(lastFence_,fence);
        gfx::TextureUploadDesc upload{};
        upload.width=kTerrainControlPhaseWidth;upload.height=kTerrainControlPhaseHeight;
        upload.rowPitchBytes=kTerrainControlPhaseWidth*16;upload.slicePitchBytes=int(kTerrainControlPhaseBytes);
        upload.data=data.data();
        if(!d.updateTextureRegion(slot.texture,upload)||!d.gpuHealthy())return {};
        slot.lease=std::move(lease);return slot.lease;
    }
    bool owns(const TerrainControlPhaseLease& lease)const noexcept {
        return lease&&std::any_of(slots_.begin(),slots_.end(),[&](const auto& s){
            return s.lease==lease&&s.texture.valid();
        });
    }
    gfx::TextureHandle textureForDraw(gfx::Device& d,const TerrainControlPhaseLease& lease) {
        const auto fence=d.gpuSubmissionFence();
        if(device_!=&d||!fence||!d.gpuHealthy()||!owns(lease))return {};
        for(auto& slot:slots_)if(slot.lease==lease){
            slot.fence=std::max(slot.fence,fence);lastFence_=std::max(lastFence_,fence);
            return slot.texture;
        }
        return {};
    }
    bool shutdown(gfx::Device& d,bool allowIdle=false) {
        if(!device_)return true;
        if(device_!=&d||d.gpuSubmissionFence())return false;
        for(const auto& s:slots_)if(s.lease&&s.lease.use_count()>1)return false;
        if(lastFence_>d.gpuCompletedFence()&&(!allowIdle||!d.waitForResourceIdle()))return false;
        for(auto& s:slots_){
            if(s.texture.valid())d.destroyTexture(s.texture);
            if(s.charged)budget_->retire(kTerrainControlPhaseBytes,0);
            s={};
        }
        budget_.reset();device_=nullptr;lastFence_=0;return true;
    }
private:
    gfx::Device* device_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    std::vector<Slot> slots_;
    uint64_t lastFence_=0;
};

// External asset owner is responsible for texture content and all GPU
// retirement. retain keeps its immutable publication alive; markUsed must
// record the actual current submission fence on the owning asset system.
// This does not pretend a shared_ptr alone proves GPU completion.
struct TerrainControlPbrAssets {
    TerrainControlMaterialArrays arrays{};
    std::vector<TerrainControlResolvedMaterial> resolved;
    std::shared_ptr<const void> retain;
    std::function<bool(gfx::Device&,uint64_t)> markUsed;
    bool repeatSamplingCertified=false; // actual array samplers, not a guess
    TerrainControlTextureMode textureMode=TerrainControlTextureMode::Direct;
    std::shared_ptr<const TerrainControlVirtualAssets> virtualAssets;
    std::shared_ptr<const TerrainControlMacroPalette> macroPalette;
    // Optional immutable signed-height publication from this SAME asset
    // owner. retain/markUsed must also cover its actual texture lifetime.
    TerrainMacroReliefLease macroRelief;
    // Asset owner certifies that the existing normalized height array
    // uses repeat, translation-invariant linear/trilinear sampling with
    // fixed explicit gradients (no nonlinear sampler or custom graph).
    // Only needed for nonzero height-contrast blend during a combined
    // relief ray. False preserves pure/paint-only relief and ordinary PBR.
    bool macroHeightBlendLinearCertified=false;
    // Explicit stable-height policy for the selected immutable terrain
    // palette slots. Only applied when the direct array has the above
    // certificate AND actual normalized live resource metadata. Legacy
    // material publications default to retaining authored VT height.
    uint32_t macroStableDirectHeightMask=0;
};

// One certificate/metadata check for both the actual PBR routing and
// analytical combined-field slope preparation. No sampler inference
// from format alone; the original owner must attest the immutable source.
inline float terrainControlMacroBlendExtent(const TerrainControlPbrAssets& assets,
        std::span<const gfx::TextureResourceInfo> resources) {
    if(!assets.macroHeightBlendLinearCertified||!assets.repeatSamplingCertified)return 0.f;
    const auto* height=terrainControlTextureResource(resources,assets.arrays.height);
    if(!terrainControlSampledArray(height)||
       (height->format!=gfx::PixelFormat::R8&&height->format!=gfx::PixelFormat::RGBA8)||
       height->width>16384||height->height>16384)return 0.f;
    return float(std::max(height->width,height->height));
}
struct alignas(16) TerrainControlPbrUniforms {
    std::array<std::array<float,4>,32> palette{};
    std::array<int32_t,4> control{}; // window origin X/Z cells, side, spacing cm
    std::array<int32_t,4> origin{}; // render origin cell X/Z and local phase cm
    std::array<uint32_t,4> flags{}; // outside control word, used slot mask, stochastic tiling slot mask, reserved
    std::array<float,4> params{}; // blend contrast, base/normal/height last mip
};
static_assert(sizeof(TerrainControlPbrUniforms)==576);

struct TerrainControlPbrView {
    std::shared_ptr<TerrainControlAtlasPool> atlasOwner;
    TerrainControlAtlasLease atlas;
    std::shared_ptr<TerrainControlPhasePool> phaseOwner;
    TerrainControlPhaseLease phase;
    std::shared_ptr<const TerrainControlPbrAssets> assets;
    GeometryClipmapRenderOriginCm renderOrigin{};
    TerrainControlPbrUniforms uniforms{};
    TerrainControlVirtualLease virtualTexture;
    std::shared_ptr<TerrainControlFarPool> farOwner;
    TerrainControlFarLease farControl;
    uint8_t macroDetailCap=0;
    std::optional<TerrainControlMacroGpuUniforms> macroAppearance;
};
using TerrainControlPbrLease=std::shared_ptr<const TerrainControlPbrView>;

inline TerrainControlPbrLease prepareTerrainControlPbr(gfx::Device& d,const TerrainControlMap& source,
        const std::shared_ptr<TerrainControlAtlasPool>& atlasOwner,const TerrainControlAtlasLease& atlas,
        const std::shared_ptr<TerrainControlPhasePool>& phaseOwner,
        const std::shared_ptr<const TerrainControlPbrAssets>& assets,
        GeometryClipmapRenderOriginCm origin,float heightBlendStrength=2.f,
        const std::shared_ptr<TerrainControlFarPool>& farOwner={},
        const TerrainControlFarLease& farControl={},uint8_t macroDetailCap=3) {
    if(!d.gpuSubmissionFence()||!d.gpuHealthy()||!d.canUpdateSharedBuffers()||
       d.maxFragmentTextureSlots()<7||d.maxUniformBytes()<sizeof(TerrainControlPbrUniforms)||
       !atlasOwner||!atlasOwner->owns(atlas)||atlas->window.source!=&source||
       atlas->window.stamp!=source.stamp()||!phaseOwner||!assets||!assets->retain||
       !assets->markUsed||!assets->repeatSamplingCertified||
       !std::isfinite(heightBlendStrength)||heightBlendStrength<0||heightBlendStrength>8)return {};
    // Far pages and the near control texture describe ONE source revision
    // and observer. Requested far coverage may never silently degrade to
    // the default-only path because of a stale/foreign lease.
    if(bool(farOwner)!=bool(farControl)||(farControl&&
       (!farOwner->owns(farControl)||farControl->window.source!=&source||
        farControl->window.stamp!=atlas->window.stamp||farControl->observerId!=atlas->observerId||
        d.maxFragmentTextureSlots()<8||d.maxUniformBytes()<sizeof(TerrainControlFarUniforms))))return {};
    if(macroDetailCap>3||(assets->macroPalette&&
       !validTerrainControlMacroPalette(*assets->macroPalette,source.palette())))return {};
    auto macroAppearance=assets->macroPalette?
        packTerrainControlMacroAppearance(*assets->macroPalette,origin,macroDetailCap):
        std::optional<TerrainControlMacroGpuUniforms>{};
    // U5 is optional; unsupported geometry/appearance must not suppress ordinary PBR.
    if(macroAppearance&&d.maxUniformBytes()<sizeof(TerrainControlMacroGpuUniforms))macroAppearance.reset();
    const auto resources=d.textureResources();
    const auto palette=resolveTerrainControlPalette(source.palette(),assets->resolved,assets->arrays,resources);
    if(!palette)return {};
    if(assets->textureMode!=TerrainControlTextureMode::Direct&&assets->textureMode!=TerrainControlTextureMode::Auto&&
       assets->textureMode!=TerrainControlTextureMode::Virtual)return {};
    TerrainControlVirtualLease virtualTexture;
    if(assets->textureMode!=TerrainControlTextureMode::Direct) {
        const uint32_t stableMask=terrainControlMacroBlendExtent(*assets,resources)>0.f?
            (assets->macroStableDirectHeightMask&palette->usedMask):0u;
        virtualTexture=prepareTerrainControlVirtual(d,source.palette(),assets->virtualAssets,resources,stableMask,
            &*palette,assets->retain.get(),terrainControlTextureResource(resources,assets->arrays.height));
        if(virtualTexture&&farControl&&d.maxFragmentTextureSlots()<14)virtualTexture.reset();
        if(!virtualTexture&&assets->textureMode==TerrainControlTextureMode::Virtual)return {};
    }
    const auto phaseKey=terrainControlPhaseKey(source.palette(),origin);
    const auto phase=phaseOwner->prepare(d,phaseKey);
    if(!phase)return {};
    TerrainControlPbrView out;
    out.atlasOwner=atlasOwner;out.atlas=atlas;out.phaseOwner=phaseOwner;out.phase=phase;
    out.assets=assets;out.renderOrigin=origin;out.virtualTexture=std::move(virtualTexture);
    out.farOwner=farOwner;out.farControl=farControl;
    out.macroDetailCap=assets->macroPalette?macroDetailCap:0;out.macroAppearance=macroAppearance;
    auto& u=out.uniforms;
    for(size_t i=0;i<32;++i)u.palette[i]=palette->slots[i].values;
    const auto& w=atlas->window;
    u.control={w.origin.x,w.origin.z,int32_t(w.side),int32_t(source.spacingCm())};
    const auto cellX=terrain::terrainControlFloorDiv(origin.x,source.spacingCm());
    const auto cellZ=terrain::terrainControlFloorDiv(origin.z,source.spacingCm());
    u.origin={int32_t(cellX),int32_t(cellZ),int32_t(terrain::terrainControlMod(origin.x,source.spacingCm())),
              int32_t(terrain::terrainControlMod(origin.z,source.spacingCm()))};
    u.flags={source.defaultWord(),palette->usedMask,palette->stochasticMask,0};
    u.params={heightBlendStrength,
        float(terrainControlTextureResource(resources,assets->arrays.baseAo)->mipLevels-1),
        float(terrainControlTextureResource(resources,assets->arrays.normalRoughness)->mipLevels-1),
        float(terrainControlTextureResource(resources,assets->arrays.height)->mipLevels-1)};
    return std::make_shared<const TerrainControlPbrView>(std::move(out));
}

inline bool terrainControlPbrMatches(const TerrainControlPbrLease& p,GeometryClipmapRenderOriginCm origin,
                                     uint64_t observerId) {
    return p&&p->atlasOwner&&p->phaseOwner&&p->assets&&p->assets->retain&&p->assets->markUsed&&
           p->atlasOwner->owns(p->atlas)&&p->phaseOwner->owns(p->phase)&&p->atlas->observerId==observerId&&
           p->renderOrigin.x==origin.x&&p->renderOrigin.y==origin.y&&p->renderOrigin.z==origin.z&&
           bool(p->farOwner)==bool(p->farControl)&&(!p->farControl||
           (p->farOwner->owns(p->farControl)&&p->farControl->observerId==observerId&&
            p->farControl->window.source==p->atlas->window.source&&
            p->farControl->window.stamp==p->atlas->window.stamp));
}

// Slots: 0 shadow (Renderer3D), 1 height (clipmap owner), 2 control,
// 3 base/AO, 4 normal/roughness, 5 height material, 6 UV phase.
struct TerrainControlPbrDrawTextures {
    gfx::TextureHandle control{},phase{},far{};
};
inline std::optional<TerrainControlPbrDrawTextures> pinTerrainControlPbr(
        gfx::Device& d,const TerrainControlPbrLease& p) {
    if(!p||!p->assets||!p->assets->retain||!p->assets->markUsed||!p->atlasOwner||!p->phaseOwner||
       !d.gpuSubmissionFence()||!d.gpuHealthy()||
       !p->assets->markUsed(d,d.gpuSubmissionFence()))return std::nullopt;
    const auto control=p->atlasOwner->textureForDraw(d,p->atlas);
    const auto phase=p->phaseOwner->textureForDraw(d,p->phase);
    if(!control.valid()||!phase.valid())return std::nullopt;
    gfx::TextureHandle far{};
    if(p->farControl){
        if(!p->farOwner)return std::nullopt;
        far=p->farOwner->textureForDraw(d,p->farControl);
        if(!far.valid())return std::nullopt;
    }
    return TerrainControlPbrDrawTextures{control,phase,far};
}
inline void bindTerrainControlPbr(gfx::Device& d,const TerrainControlPbrView& p,
                                  TerrainControlPbrDrawTextures textures,bool virtualColor=false) {
    d.setTexture(2,textures.control);d.setTexture(3,p.assets->arrays.baseAo);
    d.setTexture(4,p.assets->arrays.normalRoughness);d.setTexture(5,p.assets->arrays.height);
    d.setTexture(6,textures.phase);d.setUniforms(2,&p.uniforms,sizeof p.uniforms);
    if(p.farControl){
        d.setTexture(virtualColor?13:7,textures.far);
        d.setUniforms(4,&p.farControl->uniforms,sizeof p.farControl->uniforms);
    }
}
inline void bindTerrainControlMacroAppearance(gfx::Device& d,const TerrainControlPbrView& p) {
    if(p.macroAppearance)d.setUniforms(5,&*p.macroAppearance,sizeof(TerrainControlMacroGpuUniforms));
}
} // namespace aiverse::render
