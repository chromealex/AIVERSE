// Presentation-only, metric material displacement for the existing
// clipmap lattice. No new mesh, physics height source or material owner.
// Host supplies immutable linear CPU height mips of the same PBR assets.
#pragma once
#include "engine/render/TerrainControlPbrBinding.h"
#include <cmath>

namespace nemi::render {
struct TerrainDisplacementMaterial {
    float amplitudeMetres=0.f; // signed relief bounded by +/- amplitude
    std::vector<TerrainDisplacementHeightMip> mips;
};
struct TerrainDisplacementAssets {
    // Exact material publication whose height channels these decoded mips
    // represent. No GPU readback or implicit CPU texture reconstruction.
    std::shared_ptr<const TerrainControlPbrAssets> materialAssets;
    std::array<TerrainDisplacementMaterial,32> slots{};
    bool linearHeightSourceCertified=false;
};
// Asset-time proof that a canonical explicit-height MACRO chart and
// the displacement mip chain refer to the SAME full-frequency source.
// The proof retains the immutable publications; it is not a mutable
// per-frame flag or a normal-map heuristic.
class TerrainDisplacementResidualCertificate final {
public:
    const std::shared_ptr<const TerrainDisplacementAssets>& assets()const noexcept{return assets_;}
    const TerrainMacroReliefLease& relief()const noexcept{return relief_;}
    uint32_t slots()const noexcept{return slots_;}
private:
    TerrainDisplacementResidualCertificate(std::shared_ptr<const TerrainDisplacementAssets> a,
            TerrainMacroReliefLease r,uint32_t slots)
        :assets_(std::move(a)),relief_(std::move(r)),slots_(slots){}
    friend std::shared_ptr<const TerrainDisplacementResidualCertificate>
        certifyTerrainDisplacementResidual(const std::shared_ptr<const TerrainDisplacementAssets>&);
    std::shared_ptr<const TerrainDisplacementAssets> assets_;
    TerrainMacroReliefLease relief_;
    uint32_t slots_=0;
};
using TerrainDisplacementResidualLease=std::shared_ptr<const TerrainDisplacementResidualCertificate>;

// Whether the bytes of a picture are these heights (engine/fledge/ground_relief.fdg).
bool terrainReliefIsSame(const std::vector<uint8_t>& red,const std::vector<float>& heights,float amplitudeMetres);

// Call once when publishing the immutable displacement assets, not in
// prepareGeometryClipmapDisplacement or a render callback. Check the
// canonical explicit bake formula against every actual level-zero red
// byte, identical metric amplitude and logical dimensions. Derived
// normal-only or granular fields are NOT assumed to be the same source.
inline TerrainDisplacementResidualLease certifyTerrainDisplacementResidual(
        const std::shared_ptr<const TerrainDisplacementAssets>& assets) {
    if(!assets||!assets->linearHeightSourceCertified||!assets->materialAssets)return {};
    const auto& material=*assets->materialAssets;
    const auto& relief=material.macroRelief;
    if(!relief||relief->layout.palette!=material.macroPalette||
       !validTerrainMacroReliefLayout(relief->layout))return {};
    uint32_t slots=0;
    for(uint32_t slot=0;slot<32;++slot){
        if(!relief->layout.layer[slot])continue;
        const auto& s=*relief->layout.palette->slots[slot];
        const auto& d=assets->slots[slot];
        if(s.profile.mode!=macro::MaterialMode::NormalHeight||!s.relief->explicitHeight||
           d.amplitudeMetres!=s.profile.maxDisplacementMetres||d.mips.empty()||
           !std::isfinite(d.amplitudeMetres)||d.amplitudeMetres<=0.f)continue;
        const auto& mip=d.mips.front();const auto& tile=*s.relief;
        if(!mip.red||mip.width!=tile.width||mip.height!=tile.height||
           mip.red->size()!=tile.heights.size())continue;
        if(terrainReliefIsSame(*mip.red,tile.heights,d.amplitudeMetres))slots|=uint32_t(1)<<slot;
    }
    if(!slots)return {};
    return TerrainDisplacementResidualLease(new TerrainDisplacementResidualCertificate(assets,relief,slots));
}
inline bool terrainDisplacementResidualMatches(const TerrainDisplacementResidualLease& proof,
        const std::shared_ptr<const TerrainDisplacementAssets>& assets,const TerrainControlPbrLease& material) {
    return proof&&proof->slots()&&assets&&material&&material->assets&&proof->assets()==assets&&
        assets->materialAssets==material->assets&&proof->relief()==material->assets->macroRelief&&
        proof->relief()->layout.palette==material->assets->macroPalette;
}

struct TerrainDisplacementSettings {
    int64_t terrainTileSpanCm=0; // required, preserves existing mesh ownership seams
    uint32_t seamFadeCells=2;
    float strength=1.f;
    size_t maxVertices=kGeometryClipmapMaxHeightTexels;
};

bool validTerrainDisplacementAssets(const TerrainDisplacementAssets& a,const terrain::TerrainMaterialPalette& palette,bool requireDisplacement=true);

namespace terrain_displacement_detail {
inline double smooth(double t) {t=std::clamp(t,0.0,1.0);return t*t*(3.0-2.0*t);}
inline double fract(double x){return x-std::floor(x);}
inline std::array<double,2> quarterTurn(double x,double z,uint32_t turn) {
    switch(turn&3u){case 1:return {-z,x};case 2:return {-x,-z};case 3:return {z,-x};default:return {x,z};}
}
inline float mipSample(const TerrainDisplacementHeightMip& mip,double u,double v) {
    const double x=fract(u)*mip.width-0.5,z=fract(v)*mip.height-0.5;
    const auto ix=int64_t(std::floor(x)),iz=int64_t(std::floor(z));
    const double fx=x-ix,fz=z-iz;
    const auto at=[&](int64_t a,int64_t b){
        return double((*mip.red)[size_t(terrain::terrainControlMod(b,mip.height))*mip.width+
                                terrain::terrainControlMod(a,mip.width)])/255.0;
    };
    return float((at(ix,iz)*(1-fx)+at(ix+1,iz)*fx)*(1-fz)+
                 (at(ix,iz+1)*(1-fx)+at(ix+1,iz+1)*fx)*fz);
}
inline float heightSample(const TerrainDisplacementMaterial& material,double u,double v,double lod) {
    const double level=std::clamp(lod,0.0,double(material.mips.size()-1));
    const size_t lo=size_t(std::floor(level)),hi=std::min(lo+1,material.mips.size()-1);
    const auto a=mipSample(material.mips[lo],u,v),b=mipSample(material.mips[hi],u,v);
    return float(double(a)+(double(b)-a)*(level-lo));
}
// How many points of the lattice it is from the edges of the ring.
uint32_t latticeSeamDistance(const GeometryClipmapPlan& plan,uint32_t level,uint32_t x,uint32_t z);
} // namespace terrain_displacement_detail

// Immutable CPU displacement snapshot in exactly the existing atlas's
// physical toroidal order. All passes consume the same combined R32F
// heights, not independently evaluated vertex-material shaders.
struct GeometryClipmapDisplacement {
    GeometryClipmapPlan plan;
    // Geometry cache slots must not pin all near/far/phase atlas slots.
    // The color callback already retains its material lease; depth needs
    // only the combined heights. Keep exact material identity weak here.
    std::weak_ptr<const TerrainControlPbrView> material;
    std::shared_ptr<const TerrainDisplacementAssets> assets;
    int64_t terrainTileSpanCm=0;
    uint64_t observerId=0;
    float maxOffsetMetres=0;
    uint32_t seamFadeCells=0;
    float strength=0;
    TerrainDisplacementResidualLease residual;
    std::vector<float> metres;
};
using GeometryClipmapDisplacementLease=std::shared_ptr<const GeometryClipmapDisplacement>;

inline bool geometryClipmapDisplacementCurrent(const GeometryClipmapDisplacementLease& p,
        const GeometryClipmapPlan& plan,uint64_t observerId) {
    if(!p||p->plan!=plan||p->observerId!=observerId||!p->assets)return false;
    const auto material=p->material.lock();
    return material&&material->atlas&&material->atlas->window.source&&
           (!p->residual||terrainDisplacementResidualMatches(p->residual,p->assets,material))&&
           material->atlas->window.source->stamp()==material->atlas->window.stamp&&
           p->assets->materialAssets==material->assets&&
           terrainControlPbrMatches(material,material->renderOrigin,observerId);
}
GeometryClipmapDisplacementLease prepareGeometryClipmapDisplacement(const GeometryClipmapPlan& plan,uint64_t observerId,
        const TerrainControlPbrLease& material,const std::shared_ptr<const TerrainDisplacementAssets>& assets,
        TerrainDisplacementSettings settings,const TerrainDisplacementResidualLease& residual={});

// A displacement plan is tied to ring/near-control boundaries; it cannot
// be scrolled incrementally using the old height-only delta contract.
// Call only with a full canonical height batch for the same plan.
bool combineGeometryClipmapDisplacement(GeometryClipmapHeightBatch& batch,const GeometryClipmapDisplacement& displacement);
} // namespace nemi::render
