// Presentation-only, metric material displacement for the existing
// clipmap lattice. No new mesh, physics height source or material owner.
// Host supplies immutable linear CPU height mips of the same PBR assets.
#pragma once
#include "engine/render/TerrainControlPbrBinding.h"
#include <cmath>

namespace aiverse::render {
struct TerrainDisplacementHeightMip {
    uint32_t width=0,height=0;
    std::shared_ptr<const std::vector<uint8_t>> red; // linear UNORM8 scalar, not sRGB
};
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
        bool same=true;
        for(size_t i=0;i<tile.heights.size();++i){
            const uint8_t red=(*mip.red)[i];
            const float expected=(float(red)*(2.f/255.f)-1.f)*d.amplitudeMetres;
            if(!std::isfinite(tile.heights[i])||tile.heights[i]!=expected){same=false;break;}
            // The residual shader reconstructs the original UNORM8 byte
            // from the normalized RG16 code before filtering. The existing
            // slope publication has two code units of headroom per edge.
            // Certify <=1 code error at each endpoint (including tiny
            // physical amplitudes where float underflow might lose bytes).
            const uint16_t code=macro::encodeDerivedRelief(expected,d.amplitudeMetres);
            const double exactCode=(2.0*double(red)/255.0-1.0)*32767.0;
            if(std::abs(double(int(code)-32768)-exactCode)>1.0){same=false;break;}
        }
        if(same)slots|=uint32_t(1)<<slot;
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

inline bool validTerrainDisplacementAssets(const TerrainDisplacementAssets& a,
        const terrain::TerrainMaterialPalette& palette,bool requireDisplacement=true) {
    if(!a.materialAssets||!a.linearHeightSourceCertified)return false;
    size_t total=0;
    bool enabled=false;
    for(size_t slot=0;slot<32;++slot) {
        const auto& m=a.slots[slot];
        if(!std::isfinite(m.amplitudeMetres)||m.amplitudeMetres<0||m.amplitudeMetres>10.f)return false;
        if(!palette[slot]) {
            if(m.amplitudeMetres!=0||!m.mips.empty())return false;
            continue;
        }
        enabled|=m.amplitudeMetres>0;
        // Height-blended neighboring layers need both height sources, even
        // when one contributes no displacement of its own.
        if(m.mips.empty()||m.mips.size()>14)return false;
        uint32_t w=m.mips.front().width,h=m.mips.front().height;
        if(!w||!h||w>8192||h>8192)return false;
        for(size_t i=0;i<m.mips.size();++i) {
            const auto& mip=m.mips[i];
            const size_t count=size_t(w)*h;
            if(mip.width!=w||mip.height!=h||!mip.red||mip.red->size()!=count||
               count>(size_t(64)<<20)-total)return false;
            total+=count;
            if(w==1&&h==1) {
                if(i+1!=m.mips.size())return false;
            }else if(i+1==m.mips.size())return false;
            w=std::max(1u,w/2);h=std::max(1u,h/2);
        }
    }
    return enabled||!requireDisplacement;
}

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
struct SurfaceSample {float height=0.5f,offset=0.f;};
inline SurfaceSample sampleSlot(const TerrainDisplacementMaterial& material,uint32_t repeatCm,
        uint32_t slot,terrain::TerrainControlFields f,int64_t x,int64_t z,int64_t spacingCm) {
    const auto uv=terrainControlUvTransform(repeatCm,f.rotation,f.scale,x,z);
    const double frequency=std::hypot(uv.rowX[0],uv.rowX[1]); // repeats per metre
    const double footprint=double(spacingCm)*0.01*frequency;
    const double texels=footprint*std::max(material.mips.front().width,material.mips.front().height);
    const double lod=std::log2(std::max(1.0,texels));
    // The existing grid cannot express a repeat smaller than its sampling
    // interval. Fade displacement over 4..2 lattice samples per repeat.
    const double resolvable=1.0-smooth((footprint-0.25)/0.25);
    double h=0;
    if(f.noDetile)h=heightSample(material,uv.detilePhase[0],uv.detilePhase[1],lod);
    else {
        const double fx=smooth(uv.detilePhase[0]/4.0),fz=smooth(uv.detilePhase[1]/4.0);
        for(uint32_t i=0;i<4;++i) {
            const int cx=int(i&1),cz=int(i>>1);
            const double weight=(cx?fx:1-fx)*(cz?fz:1-fz);
            if(weight==0)continue;
            const auto hash=terrainControlDetileHash(uv.detilePatch[0]+cx,uv.detilePatch[1]+cz,slot);
            auto p=quarterTurn(uv.detilePhase[0]-cx*4.0,uv.detilePhase[1]-cz*4.0,hash&3u);
            p[0]+=double((hash>>8)&255u)/256.0;p[1]+=double((hash>>16)&255u)/256.0;
            h+=weight*heightSample(material,p[0],p[1],lod);
        }
    }
    h=std::clamp(h,0.0,1.0);
    return {float(h),float((2*h-1)*material.amplitudeMetres*resolvable)};
}
inline uint32_t latticeSeamDistance(const GeometryClipmapPlan& plan,uint32_t level,uint32_t x,uint32_t z) {
    const uint32_t m=4*plan.quarterCells,q=plan.quarterCells;
    uint32_t edge=std::min({x,z,m-x,m-z});
    if(level) {
        const auto variant=uint32_t(plan.levels[level].topology);
        const uint32_t hx=q+((variant-1)&1u),hz=q+((variant-1)>>1u);
        const int dx=std::max({int(hx)-int(x),int(x)-int(hx+2*q),0});
        const int dz=std::max({int(hz)-int(z),int(z)-int(hz+2*q),0});
        edge=std::min(edge,uint32_t(std::max(dx,dz)));
    }
    return edge;
}
inline double pinnedWeight(const GeometryClipmapPlan& plan,uint32_t level,uint32_t gx,uint32_t gz,
        int64_t x,int64_t z,const TerrainControlWindow& near,const TerrainDisplacementSettings& settings) {
    const auto spacing=plan.levels[level].spacingCm;
    const int64_t span=settings.terrainTileSpanCm;
    const int64_t px=terrain::terrainControlMod(x,uint32_t(span)),pz=terrain::terrainControlMod(z,uint32_t(span));
    const int64_t tile=std::min({px,pz,span-px,span-pz});
    const int64_t controlSpacing=near.source->spacingCm();
    const int64_t nx=int64_t(near.origin.x)*controlSpacing,nz=int64_t(near.origin.z)*controlSpacing;
    const int64_t extent=int64_t(near.side)*controlSpacing;
    const int64_t edge=std::min({x-nx,z-nz,nx+extent-x,nz+extent-z});
    if(tile<=0||edge<=0)return 0;
    const double width=double(spacing)*settings.seamFadeCells;
    return smooth(double(latticeSeamDistance(plan,level,gx,gz))/settings.seamFadeCells)*
           smooth(double(tile)/width)*smooth(double(edge)/width);
}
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
inline GeometryClipmapDisplacementLease prepareGeometryClipmapDisplacement(
        const GeometryClipmapPlan& plan,uint64_t observerId,const TerrainControlPbrLease& material,
        const std::shared_ptr<const TerrainDisplacementAssets>& assets,TerrainDisplacementSettings settings,
        const TerrainDisplacementResidualLease& residual={}) {
    using namespace terrain_displacement_detail;
    validateGeometryClipmapHeightPlan(plan,kGeometryClipmapLimitCm);
    if(!observerId||!material||!material->atlas||!material->atlas->window.source||!assets||
       assets->materialAssets!=material->assets||
       !terrainControlPbrMatches(material,material->renderOrigin,observerId)||
       settings.terrainTileSpanCm<=0||settings.terrainTileSpanCm>409600||
       !settings.seamFadeCells||settings.seamFadeCells>8||
       !std::isfinite(settings.strength)||settings.strength<=0||settings.strength>1||
       settings.maxVertices>kGeometryClipmapMaxHeightTexels)return {};
    const auto& near=material->atlas->window;
    const auto& source=*near.source;
    if(near.stamp!=source.stamp()||!validTerrainDisplacementAssets(*assets,source.palette()))return {};
    const std::array<float,16> identity{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
    for(uint32_t level=0;level<plan.count;++level)
        (void)makeGeometryClipmapDrawUniforms(plan,level,identity,{},0);
    const uint32_t n=4*plan.quarterCells+1;
    const size_t count=size_t(n)*n*plan.count;
    if(count>settings.maxVertices)return {};
    GeometryClipmapDisplacement out;out.plan=plan;out.material=material;out.assets=assets;
    out.terrainTileSpanCm=settings.terrainTileSpanCm;out.observerId=observerId;
    out.seamFadeCells=settings.seamFadeCells;out.strength=settings.strength;
    if(terrainDisplacementResidualMatches(residual,assets,material))out.residual=residual;
    out.metres.resize(count,0.f);
    for(uint32_t level=0;level<plan.count;++level) {
        const auto& l=plan.levels[level];
        for(uint32_t z=0;z<n;++z)for(uint32_t x=0;x<n;++x) {
            const int64_t wx=l.originXcm+x*l.spacingCm,wz=l.originZcm+z*l.spacingCm;
            const double pin=pinnedWeight(plan,level,x,z,wx,wz,near,settings);
            if(pin<=0||wx< -terrain::kTerrainControlWorldLimitCm||wx>=terrain::kTerrainControlWorldLimitCm||
               wz< -terrain::kTerrainControlWorldLimitCm||wz>=terrain::kTerrainControlWorldLimitCm)continue;
            const auto f=terrain::unpackTerrainControl(source.sampleCm(wx,wz));
            const auto sample=[&](uint32_t slot){
                return sampleSlot(assets->slots[slot],source.palette()[slot]->repeatCm,slot,f,wx,wz,l.spacingCm);
            };
            float offset=0;
            if(f.blend==255)offset=sample(f.overlay).offset;
            else {
                const auto a=sample(f.base);offset=a.offset;
                if(f.blend&&f.base!=f.overlay) {
                    const auto b=sample(f.overlay);
                    const float w=terrainControlHeightBlend(float(f.blend)/255.f,a.height,b.height,
                                                            material->uniforms.params[0]);
                    offset=a.offset+(b.offset-a.offset)*w;
                }
            }
            offset=float(offset*pin*settings.strength);
            if(!std::isfinite(offset)||std::abs(offset)>10.f)return {};
            out.maxOffsetMetres=std::max(out.maxOffsetMetres,std::abs(offset));
            const auto tx=geometryClipmapPositiveMod(wx/l.spacingCm,n);
            const auto tz=geometryClipmapPositiveMod(wz/l.spacingCm,n);
            out.metres[(size_t(level)*n+tz)*n+tx]=offset;
        }
    }
    if(!out.maxOffsetMetres)return {}; // no geometry benefit; retain normal path
    return std::make_shared<const GeometryClipmapDisplacement>(std::move(out));
}

// A displacement plan is tied to ring/near-control boundaries; it cannot
// be scrolled incrementally using the old height-only delta contract.
// Call only with a full canonical height batch for the same plan.
inline bool combineGeometryClipmapDisplacement(GeometryClipmapHeightBatch& batch,
        const GeometryClipmapDisplacement& displacement) {
    const auto& plan=batch.after.plan;
    const auto material=displacement.material.lock();
    if(plan!=displacement.plan||!material||!material->atlas||!material->atlas->window.source||
       !displacement.assets||displacement.assets->materialAssets!=material->assets||
       displacement.terrainTileSpanCm<=0||displacement.terrainTileSpanCm>409600||
       material->atlas->window.stamp!=material->atlas->window.source->stamp()||
       !terrainControlPbrMatches(material,material->renderOrigin,displacement.observerId))return false;
    const uint32_t n=4*plan.quarterCells+1;
    const size_t count=size_t(n)*n*plan.count;
    if(displacement.metres.size()!=count||batch.metres.size()!=count||
       batch.uploads.size()!=plan.count||!std::isfinite(displacement.maxOffsetMetres)||
       displacement.maxOffsetMetres<=0||displacement.maxOffsetMetres>10.f)return false;
    for(uint32_t l=0;l<plan.count;++l) {
        const auto& r=batch.uploads[l];
        if(r.layer!=l||r.x||r.z||r.width!=n||r.height!=n||r.firstTexel!=size_t(l)*n*n)return false;
    }
    for(size_t i=0;i<count;++i)
        if(!std::isfinite(displacement.metres[i])||std::abs(displacement.metres[i])>displacement.maxOffsetMetres||
           !std::isfinite(batch.metres[i]+displacement.metres[i]))return false;
    // Bounds alone do not certify seams. Check the actual physical texel
    // associated with each boundary lattice vertex before any mutation.
    TerrainDisplacementSettings pins;
    pins.terrainTileSpanCm=displacement.terrainTileSpanCm;pins.seamFadeCells=1;
    const auto& near=material->atlas->window;
    for(uint32_t level=0;level<plan.count;++level) {
        const auto& l=plan.levels[level];
        for(uint32_t z=0;z<n;++z)for(uint32_t x=0;x<n;++x){
            const int64_t wx=l.originXcm+x*l.spacingCm,wz=l.originZcm+z*l.spacingCm;
            const auto tx=geometryClipmapHeightTexel(wx,l.spacingCm,n);
            const auto tz=geometryClipmapHeightTexel(wz,l.spacingCm,n);
            const auto delta=displacement.metres[(size_t(level)*n+tz)*n+tx];
            if(delta!=0.f&&terrain_displacement_detail::pinnedWeight(plan,level,x,z,wx,wz,near,pins)<=0)
                return false;
        }
    }
    for(size_t i=0;i<count;++i)if(displacement.metres[i]!=0.f)batch.metres[i]+=displacement.metres[i];
    return true;
}
} // namespace aiverse::render
