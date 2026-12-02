// Selected terrain MACRO2 / MACRO3 CPU visibility reference.
// Reuses exact masked lattice triangles and immutable material receipts.
// No GPU upload, extra mesh, persistent grains or native ALR2 admission.
#pragma once
#include "engine/render/GeometryClipmapLumaOccluders.h"
#include "engine/render/MacroReliefRay.h"
#include "engine/render/MacroRayGrainVisibility.h"
#include "engine/render/MacroBoundedReliefSearch.h"
#include <bit>

namespace aiverse::render {
class TerrainControlMacroRayVisibility final {
    struct Slot {
        macro::MaterialProfile profile;
        std::optional<macro::NormalHeightTile> tile;
        std::array<float,2> slope{};
        bool grain=false,composite=false;
    };
    struct Phase {
        std::array<float,4> rows{};
        std::array<double,2> phase{};
        std::array<int32_t,2> patch{};
        double frequency=0;
        std::array<double,2> uv(double x,double z)const noexcept{
            return {phase[0]+rows[0]*x+rows[1]*z,phase[1]+rows[2]*x+rows[3]*z};
        }
    };
    struct Prepared {
        const Slot* slot=nullptr;
        Phase phase;
        uint32_t index=0;
        double amplitude=0,bound=0,slope=0,blendSlope=0,lod=0,fade=0;
    };
public:
    TerrainControlMacroRayVisibility(TerrainControlMacroRayVisibility&&)=default;
    TerrainControlMacroRayVisibility& operator=(TerrainControlMacroRayVisibility&&)=default;
    TerrainControlMacroRayVisibility(const TerrainControlMacroRayVisibility&)=delete;
    static constexpr size_t kMaxDecodedBytes=32u*1024u*1024u;
    size_t triangleCount()const noexcept{return bvh_.triangles.size();}
    size_t sceneTriangleCount()const noexcept{return firstTerrain_;}
    size_t decodedBytes()const noexcept{return decodedBytes_;}
    float maxPadding()const noexcept{return padding_;}

    // Exact current selected base + all ordinary remaining casters. Only
    // the selected terrain suffix receives this special field. The
    // normalized blend mips must come from the SAME imported publication.
    static std::optional<TerrainControlMacroRayVisibility> build(
            const gfx::Device& dev,const GeometryClipmapGpuRenderer& owner,
            GeometryClipmapHeightPages& pages,const GeometryClipmapGpuLease& view,
            const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask,
            const TerrainControlPbrLease& material,const GeometryClipmapMacroGrainLease& grain,
            const GeometryClipmapLumaSceneCasters& scene,
            const std::shared_ptr<const TerrainDisplacementAssets>& contrast={},
            size_t maxTriangles=GiGpuBvh::kMaxPagedTriangles){
        try{
            if(!view||!mask||!material||!grain||view->displacement||grain->residual||
               !material->assets||!material->assets->macroPalette||!material->macroAppearance||
               material->macroDetailCap<2||material->macroDetailCap>3||
               material->virtualTexture||material->farControl||
               material->assets->textureMode!=TerrainControlTextureMode::Direct||
               !owner.ownsHeightSource(pages)||!owner.ownsMasked(view,*mask)||
               !owner.macroRaySourceCurrent(dev,view,material,grain))return {};
            TerrainControlMacroRayVisibility out;
            out.dev_=&dev;out.owner_=&owner;out.pages_=&pages;out.view_=view;out.mask_=mask;
            out.material_=material;out.grain_=grain;out.contrast_=contrast;out.fence_=grain->fence;
            out.frame_=dev.frameSerial();
            const auto resources=dev.textureResources();
            const auto& map=*material->atlas->window.source;
            const auto& palette=*material->assets->macroPalette;
            const auto& w=material->atlas->window;
            const auto& u=material->uniforms;
            const auto origin=material->renderOrigin;
            const auto spacing=map.spacingCm();
            if(!validTerrainControlWindow(w,map)||w.stamp!=map.stamp()||
               u.control!=std::array<int32_t,4>{w.origin.x,w.origin.z,int32_t(w.side),int32_t(spacing)}||
               u.origin!=std::array<int32_t,4>{
                   int32_t(terrain::terrainControlFloorDiv(origin.x,spacing)),
                   int32_t(terrain::terrainControlFloorDiv(origin.z,spacing)),
                   int32_t(terrain::terrainControlMod(origin.x,spacing)),
                   int32_t(terrain::terrainControlMod(origin.z,spacing))}||
               u.flags[0]!=map.defaultWord()||!std::isfinite(u.params[0])||u.params[0]<0||u.params[0]>8)return {};
            if(!validTerrainControlMacroPalette(palette,map.palette())||
               material->phase->key!=terrainControlPhaseKey(map.palette(),material->renderOrigin))return {};
            const auto resolved=resolveTerrainControlPalette(map.palette(),material->assets->resolved,
                                                            material->assets->arrays,resources);
            if(!resolved||resolved->usedMask!=material->uniforms.flags[1])return {};
            for(size_t i=0;i<32;++i)if(resolved->slots[i].values!=material->uniforms.palette[i])return {};
            if(contrast){
                const auto* height=terrainControlTextureResource(resources,material->assets->arrays.height);
                if(contrast->materialAssets!=material->assets||
                   !validTerrainDisplacementAssets(*contrast,map.palette(),false)||
                   terrainControlMacroBlendExtent(*material->assets,resources)<=0.f||!height)return {};
                for(size_t i=0;i<32;++i)if(map.palette()[i]){
                    const auto& m=contrast->slots[i].mips;
                    if(m.front().width!=uint32_t(height->width)||m.front().height!=uint32_t(height->height)||
                       m.size()!=size_t(height->mipLevels))return {};
                }
            }
            const auto& published=grain->relief;
            // Do not admit a grain-only fallback for an active retained
            // height chart when the optional raster relief preflight failed.
            for(size_t i=0;i<32;++i)if(palette.slots[i]&&palette.slots[i]->relief&&
                palette.slots[i]->profile.maxDetail>=2&&
                (!published||!published->layout.layer[i]||!grain->uniforms.slots[i].appearance.keys[3]))return {};
            if(published&&(!terrainMacroReliefPublicationMatches(published,material->assets->macroPalette,
                     material->assets->arrays,resources)||!published->rayHeight||
                     published->rayHeight->device!=&dev||published->rayHeight->texture!=published->texture))return {};
            size_t rawBytes=0;
            bool any=false;
            for(size_t i=0;i<32;++i){
                const auto& q=grain->uniforms.slots[i];
                auto& slot=out.slots_[i];
                const auto layer=published?published->layout.layer[i]:0u;
                if(layer){
                    const auto& src=*palette.slots[i];const auto& authored=*src.relief;
                    const auto& rg=published->rayHeight->rg[i];
                    const size_t count=size_t(authored.width)*authored.height;
                    if(rg.size()!=count*2u||rg.size()>kTerrainMacroRayHeightBytes-rawBytes)return {};
                    rawBytes+=rg.size();
                    if(q.appearance.keys[3]){
                        const bool composite=q.pigment[2]==1.f;
                        const float bound=composite?q.shape[3]:q.grain[3];
                        const auto& slopes=published->slopeUv[i];
                        const float blendExtent=terrainControlMacroBlendExtent(*material->assets,resources);
                        const float width=composite?q.appearance.detail[0]:q.shape[0];
                        const float height=composite?q.appearance.detail[1]:q.shape[1];
                        const float slopeU=composite?q.appearance.detail[2]:q.grain[1];
                        const float slopeV=composite?q.appearance.detail[3]:q.grain[2];
                        const float extent=composite?q.pigment[3]:q.shape[3];
                        if(q.appearance.keys[3]!=layer||q.appearance.keys[2]<2u||
                           q.appearance.keys[2]!=std::min(uint32_t(src.profile.maxDetail),uint32_t(material->macroDetailCap))||
                           bound!=src.profile.maxDisplacementMetres||
                           width!=float(authored.width)||height!=float(authored.height)||
                           q.appearance.metric[0]!=src.profile.tileMetresU||q.appearance.metric[1]!=src.profile.tileMetresV||
                           slopeU!=slopes[0]||slopeV!=slopes[1]||extent!=blendExtent||
                           (!composite&&(q.pigment[2]!=0.f||q.grain[0]!=1.f))||
                           (composite&&(!macro::analyticSurfaceEnabled(src.profile)||q.appearance.keys[2]!=3u)))return {};
                        const auto decoded=count*(sizeof(float)+sizeof(float3));
                        if(decoded>kMaxDecodedBytes-out.decodedBytes_)return {};
                        slot.profile=src.profile;slot.profile.maxDetail=uint8_t(q.appearance.keys[2]);
                        slot.tile.emplace();
                        auto& tile=*slot.tile;tile.width=authored.width;tile.height=authored.height;
                        tile.explicitHeight=authored.explicitHeight;
                        tile.heights.resize(count);tile.normals.assign(count,float3{0,0,1});
                        for(size_t j=0;j<count;++j){
                            const auto code=macro::encodeDerivedRelief(authored.heights[j],bound);
                            if(rg[2*j]!=uint8_t(code>>8)||rg[2*j+1]!=uint8_t(code))return {};
                            tile.heights[j]=std::clamp(macro::decodeDerivedRelief(rg[2*j],rg[2*j+1],bound),-bound,bound);
                        }
                        slot.slope=published->slopeUv[i];
                        if(!std::isfinite(slot.slope[0])||!std::isfinite(slot.slope[1])||
                           slot.slope[0]<=0||slot.slope[1]<=0)return {};
                        slot.composite=composite;slot.grain=composite;
                        out.decodedBytes_+=decoded;
                    }
                }else if(published&&!published->rayHeight->rg[i].empty())return {};
                if(!q.appearance.keys[3]&&q.appearance.keys[2]==3u&&q.grain[0]>0&&q.grain[3]>0){
                    if(!palette.slots[i]||palette.slots[i]->relief||
                       !macro::analyticSurfaceEnabled(palette.slots[i]->profile)||material->macroDetailCap!=3)return {};
                    if(q.appearance.metric[0]!=1.f||q.appearance.metric[1]!=1.f)return {};
                    slot.profile=palette.slots[i]->profile;slot.grain=true;
                }
                if(q.appearance.keys[3]&&!slot.tile)return {};
                if(slot.grain){
                    const auto& p=slot.profile;
                    if(q.appearance.keys[0]!=macro::appearanceSeed(p.grain.seed,0)||
                       q.grain[0]!=p.grain.cellMetres||q.grain[1]!=p.grain.minDiameter||
                       q.grain[2]!=p.grain.maxDiameter||q.grain[3]!=std::min(p.grain.maxHeight,p.maxDisplacementMetres)||
                       q.shape[0]!=p.grain.minAspect||q.shape[1]!=p.density)return {};
                    TerrainMacroGrainChart chart;
                    if(!splitTerrainMacroGrainAxis(material->renderOrigin.x-palette.chartXcm,p.grain.cellMetres,chart.cell[0],chart.phase[0])||
                       !splitTerrainMacroGrainAxis(material->renderOrigin.z-palette.chartZcm,p.grain.cellMetres,chart.cell[1],chart.phase[1])||
                       chart.cell!=grain->uniforms.charts[i].cell||chart.phase!=grain->uniforms.charts[i].phase)return {};
                }
                if(slot.tile||slot.grain){
                    any=true;out.padding_=std::max(out.padding_,2.f*slot.profile.maxDisplacementMetres);
                }
            }
            if(!any||(published&&rawBytes!=published->rayHeight->bytes))return {};
            // Snapshot only the exact near atlas. Canonical words stay in
            // row-major logical order, independent of GPU toroidal storage.
            out.words_.reserve(size_t(w.side)*w.side);
            for(uint32_t z=0;z<w.side;++z)for(uint32_t x=0;x<w.side;++x)
                out.words_.push_back(map.wordAt({int32_t(int64_t(w.origin.x)+x),int32_t(int64_t(w.origin.z)+z)}));
            out.phase_=buildTerrainControlPhaseTable(material->phase->key);
            auto packed=collectGeometryClipmapLumaOccluders(owner,view,*mask,pages,material->renderOrigin,scene,maxTriangles);
            if(!packed||packed->size()<mask->clipmapTriangles)return {};
            const size_t firstTerrain=packed->size()-size_t(mask->clipmapTriangles);
            std::vector<uint32_t> order;
            out.bvh_=GiGpuBvh::fromPackedTrianglesWithSourceOrder(std::move(*packed),order);
            if(!giValidateGpuBvh(out.bvh_,GiGpuBvh::kMaxPagedTriangles).valid||order.size()!=out.bvh_.triangles.size())return {};
            // Preserve the exact canonical collector permutation. The
            // staged native packet can now bind sorted or fixed CPU
            // coverage without a second terrain extraction or sort.
            out.firstTerrain_=firstTerrain;out.sourceOrder_=std::move(order);
            if(!out.current())return {};
            return out;
        }catch(const std::exception&){return {};}
    }

    bool current()const noexcept{
        try{
            return dev_&&owner_&&pages_&&view_&&material_&&grain_&&fence_==dev_->gpuSubmissionFence()&&
                (!frame_||frame_==dev_->frameSerial())&&
                pages_->stamp()==view_->window.stamp&&owner_->ownsHeightSource(*pages_)&&
                owner_->macroRaySourceCurrent(*dev_,view_,material_,grain_)&&
                (!contrast_||contrast_->materialAssets==material_->assets)&&reliefTextureCurrent();
        }catch(...){return false;}
    }
    // Cone radii at origin and segment end, in metres. The projected
    // isotropic cone chooses reference mip/fade; this is not a camera
    // derivative or native receiver-parity certificate.
    std::optional<GiGpuBvh::RayHit> trace(float3 origin,float3 direction,float limit,float2 cone={})const{
        if(!current()||!macro::rayGrainFinite(origin)||!macro::rayGrainFinite(direction)||
           std::abs(dot(direction,direction)-1.f)>1e-3f||
           !std::isfinite(limit)||limit<=.001f||!std::isfinite(cone.x)||!std::isfinite(cone.y)||
           cone.x<0||cone.y<0)return {};
        return bvh_.traceAdjusted(origin,direction,limit,padding_,
            [&](uint32_t i,float u,float v,float baseHit){
                return sourceOrder_[i]>=firstTerrain_?distance(bvh_.triangles[i],direction,u,v,baseHit,limit,cone):baseHit;
            });
    }
private:
    friend class LumaGpuTerrainReliefPacket;
    TerrainControlMacroRayVisibility()=default;
    bool reliefTextureCurrent()const{
        if(!grain_->relief)return true;
        gfx::TextureInfo info{};
        const auto& relief=*grain_->relief;
        return relief.rayHeight&&relief.rayHeight->device==dev_&&
            relief.rayHeight->texture==relief.texture&&dev_->textureInfo(relief.texture,info)&&
            info.format==gfx::PixelFormat::RGBA8&&info.width==int(relief.layout.width)&&info.height==int(relief.layout.height);
    }
    static double smooth(double t){return terrain_displacement_detail::smooth(t);}
    static double fract(double t){return terrain_displacement_detail::fract(t);}
    Phase phase(uint32_t slot,terrain::TerrainControlFields f)const{
        const size_t i=size_t(slot)*kTerrainControlPhaseWidth+(uint32_t(f.rotation)*8u+f.scale)*3u;
        Phase q;q.rows=phase_[i];q.phase={phase_[i+1][0],phase_[i+1][1]};
        q.patch={int32_t(int64_t(phase_[i+2][0])*65536+int64_t(phase_[i+2][2])),
                 int32_t(int64_t(phase_[i+2][1])*65536+int64_t(phase_[i+2][3]))};
        q.frequency=std::hypot(double(q.rows[0]),double(q.rows[1]));
        return q;
    }
    static double height(const macro::NormalHeightTile& tile,double u,double v){
        macro::ReliefSample s;
        return macro::sampleNormalHeight(tile,{float(fract(u)),float(fract(v))},s)?
            double(s.heightMetres):std::numeric_limits<double>::quiet_NaN();
    }
    static bool detailed(const Phase& q,double x,double z,double footprint,double travel=0){
        const auto uv=q.uv(x,z);
        return q.frequency>0&&std::isfinite(q.frequency)&&std::isfinite(uv[0])&&std::isfinite(uv[1])&&
            std::max(std::abs(uv[0]),std::abs(uv[1]))+travel*q.frequency<1024.0&&footprint*q.frequency<=1.0;
    }
    bool prepare(uint32_t index,terrain::TerrainControlFields f,double x,double z,double fp,double precision,
                 Prepared& out)const{
        const auto& slot=slots_[index];if(!slot.tile)return false;
        Prepared q;q.slot=&slot;q.index=index;q.phase=phase(index,f);
        if(!detailed(q.phase,x,z,fp))return false;
        const auto uv=q.phase.uv(x,z);
        const double scale=std::exp2((3.0-double(f.scale))*.5);
        const auto& p=slot.profile;const auto& t=*slot.tile;
        const double pitch=std::min(double(p.tileMetresU)/t.width,double(p.tileMetresV)/t.height)*scale;
        if(!(pitch>0)||precision>=pitch*.125||
           std::max(std::abs(uv[0]),std::abs(uv[1]))*0.0000002384185791015625*std::max(t.width,t.height)>=.125)return false;
        q.fade=1.0-smooth((std::max(fp,precision)/pitch-.25)/.75);
        q.amplitude=scale*q.fade;q.bound=p.maxDisplacementMetres*std::min(1.0,q.amplitude);
        q.slope=((slot.slope[0]+slot.slope[1])*q.amplitude+(f.noDetile?0.0:1.5*q.bound))*q.phase.frequency*1.0001;
        if(contrast_){
            const auto& m=contrast_->slots[index];
            const double extent=std::max(m.mips.front().width,m.mips.front().height);
            q.blendSlope=(2.0*extent+(f.noDetile?0.0:.75))*q.phase.frequency*1.0001;
            q.lod=std::log2(std::max(1.0,fp*q.phase.frequency*extent));
        }
        out=q;return std::isfinite(q.bound)&&std::isfinite(q.slope)&&std::isfinite(q.blendSlope);
    }
    std::array<double,2> sample(const Prepared& q,bool noDetile,bool blend,double x,double z)const{
        const auto uv=q.phase.uv(x,z);
        const int32_t ax=int32_t(std::floor(uv[0]/4)),az=int32_t(std::floor(uv[1]/4));
        const double u=uv[0]-4.0*ax,v=uv[1]-4.0*az,fx=smooth(u/4),fz=smooth(v/4);
        double h=0,b=0;
        for(uint32_t i=0;i<4;++i){
            const int cx=int(i&1u),cz=int(i>>1u);
            const double w=noDetile?(i==0?1.:0.):(cx?fx:1-fx)*(cz?fz:1-fz);
            if(w<=0)continue;
            const auto hash=noDetile?0u:terrainControlDetileHash(
                std::bit_cast<int32_t>(uint32_t(q.phase.patch[0])+uint32_t(ax)+uint32_t(cx)),
                std::bit_cast<int32_t>(uint32_t(q.phase.patch[1])+uint32_t(az)+uint32_t(cz)),q.index);
            auto p=terrain_displacement_detail::quarterTurn(u-cx*4.0,v-cz*4.0,hash&3u);
            p[0]+=double((hash>>8)&255u)/256.0;p[1]+=double((hash>>16)&255u)/256.0;
            h+=w*std::clamp(height(*q.slot->tile,p[0],p[1])*q.amplitude,-q.bound,q.bound);
            if(blend)b+=w*terrain_displacement_detail::heightSample(contrast_->slots[q.index],p[0],p[1],q.lod);
        }
        return {std::clamp(h,-q.bound,q.bound),std::clamp(b,0.0,1.0)};
    }
    static bool cellMargin(double fx,double fz,double metres,double spacing){
        const double margin=metres/spacing;
        return margin<.5&&fx>margin&&fz>margin&&fx<1-margin&&fz<1-margin;
    }
    float distance(const GiGpuBvhTri& t,float3 direction,float u,float v,float baseHit,float limit,float2 cone)const{
        const auto& uniforms=material_->uniforms;
        const double spacing=uniforms.control[3]*.01;
        if(!(spacing>0))return baseHit;
        const float3 a{t.a.x,t.a.y,t.a.z},b{t.b.x,t.b.y,t.b.z},c{t.c.x,t.c.y,t.c.z};
        const auto point=a*(1.f-u-v)+b*u+c*v;
        const auto face=cross(b-a,c-a);const float n2=dot(face,face);
        if(!std::isfinite(n2)||n2<=1e-20f)return baseHit;
        const auto n=face*(1.f/std::sqrt(n2)),toward=direction*(-1.f);
        const double nd=dot(toward,n);
        if(n.y<=.99f||nd<.6)return baseHit;
        const double x=point.x,z=point.z;
        const double localX=(x+uniforms.origin[2]*.01)/spacing,localZ=(z+uniforms.origin[3]*.01)/spacing;
        const double ix=std::floor(localX),iz=std::floor(localZ);
        const double cx=ix+uniforms.origin[0]-uniforms.control[0],cz=iz+uniforms.origin[1]-uniforms.control[1];
        const auto side=uint32_t(uniforms.control[2]);
        if(!std::isfinite(cx)||!std::isfinite(cz)||cx<0||cz<0||cx>=side||cz>=side)return baseHit;
        const auto f=terrain::unpackTerrainControl(words_[size_t(cz)*side+size_t(cx)]);
        const bool mixed=f.blend>0&&f.blend<255&&f.base!=f.overlay;
        const uint32_t primary=f.blend==255?f.overlay:f.base;
        const auto& slot=slots_[primary];
        const double fractionX=localX-ix,fractionZ=localZ-iz;
        const double precision=std::max(std::abs(x),std::abs(z))*0.0000002384185791015625;
        const double fp=std::max(2.0*(double(cone.x)+(double(cone.y)-cone.x)*
            std::clamp(double(baseHit)/limit,0.0,1.0))/nd,precision);
        const double maxRay=double(baseHit)-.001;
        if(!(maxRay>0)||!std::isfinite(fp))return baseHit;
        double positive=0;
        const bool combined=mixed||!f.noDetile||f.scale!=3;
        if(combined){
            Prepared pa,pb;
            if(!prepare(primary,f,x,z,fp,precision,pa))return baseHit;
            pb=pa;if(mixed&&!prepare(f.overlay,f,x,z,fp,precision,pb))return baseHit;
            const double strength=mixed?uniforms.params[0]:0;
            if(!std::isfinite(strength)||strength<0||strength>8||(strength>0&&!contrast_))return baseHit;
            const double slope=std::max(pa.slope,pb.slope)+(pa.bound+pb.bound)*.174*strength*(pa.blendSlope+pb.blendSlope);
            const macro::CombinedReliefRay ray{std::max(pa.bound,pb.bound),slope,nd/n.y,
                                               std::hypot(double(toward.x),double(toward.z)),maxRay};
            macro::CombinedReliefInterval monotone;
            macro::BoundedReliefSearchParams general;
            const double error=ray.amplitude*2e-6+(4*precision+2e-6/std::min(pa.phase.frequency,pb.phase.frequency))*slope+4*precision*ray.rise;
            double extent=0;
            if(macro::prepareCombinedReliefRay(ray,monotone))extent=monotone.limit;
            else if(macro::prepareBoundedReliefSearch(ray,error,general))extent=general.limit;
            else return baseHit;
            const double travel=extent*ray.travelRate;
            if(!cellMargin(fractionX,fractionZ,travel+fp+precision,spacing)||
               !detailed(pa.phase,x,z,fp,travel)||!detailed(pb.phase,x,z,fp,travel))return baseHit;
            macro::CombinedReliefIntersection hit;
            const auto field=[&](double d){
                const double px=x+toward.x*d,pz=z+toward.z*d;
                const auto a=sample(pa,f.noDetile,strength>0,px,pz);
                if(!mixed)return a[0];
                const auto b=sample(pb,f.noDetile,strength>0,px,pz);
                if(!std::isfinite(a[0])||!std::isfinite(b[0])||!std::isfinite(a[1])||!std::isfinite(b[1]))
                    return std::numeric_limits<double>::quiet_NaN();
                const double w=terrainControlHeightBlend(float(f.blend)/255.f,float(a[1]),float(b[1]),float(strength));
                return std::clamp(a[0]*(1-w)+b[0]*w,-ray.amplitude,ray.amplitude);
            };
            if(macro::intersectBoundedCombinedRelief(ray,field,hit,error)==macro::CombinedReliefStatus::Hit)positive=hit.distance;
            // Same existing terrain policy: combined/detiled/scale-changed
            // fields do not manufacture a mixed grain lattice.
        }else if(slot.tile||slot.grain){
            const auto ph=phase(primary,f);
            const auto uv=ph.uv(x,z);
            double substrateFade=0;
            if(slot.tile){
                const auto& p=slot.profile;const auto& tile=*slot.tile;
                const double pitch=std::min(double(p.tileMetresU)/tile.width,double(p.tileMetresV)/tile.height);
                if(precision>=pitch*.125||!cellMargin(fractionX,fractionZ,p.maxDisplacementMetres/.6+fp+precision,spacing)||
                   !detailed(ph,x,z,fp,p.maxDisplacementMetres/.6))return baseHit;
                std::array<float2,3> metric{};
                for(size_t i=0;i<3;++i){
                    const auto q=ph.uv(i==0?a.x:i==1?b.x:c.x,i==0?a.z:i==1?b.z:c.z);
                    metric[i]={float(q[0]*p.tileMetresU),float(q[1]*p.tileMetresV)};
                }
                macro::RayGrainAxes axes;
                if(!macro::prepareRayGrainAxes(b-a,c-a,metric,axes))return baseHit;
                macro::ReliefRay ray;
                ray.u=uv[0];ray.v=uv[1];ray.toward={dot(toward,axes.u),dot(toward,axes.v),dot(toward,axes.n)};
                ray.footprintMetres=std::max(fp,std::max(std::abs(uv[0]*p.tileMetresU),std::abs(uv[1]*p.tileMetresV))*0.0000002384185791015625);
                ray.maxRayMetres=maxRay;ray.maxCells=64;
                substrateFade=1.0-smooth((ray.footprintMetres/pitch-.25)/.75);
                macro::ReliefRayHit hit;
                const auto status=macro::intersectContinuousRelief(p,tile,ray,hit);
                if(status==macro::ReliefRayStatus::Invalid||status==macro::ReliefRayStatus::BudgetLimited)return baseHit;
                if(status==macro::ReliefRayStatus::Hit)positive=hit.rayMetres;
            }
            // MACRO3: same split integer world X/Z chart as U6, not
            // wrapped material UV. Use existing bounded grain solver.
            if(slot.grain&&f.rotation==0&&n.y>.99999f){
                const auto& p=slot.profile;const double cell=p.grain.cellMetres;
                const double guard=2*cell+(slot.composite?p.maxDisplacementMetres/.6:0);
                if(precision<cell*.125&&cellMargin(fractionX,fractionZ,guard+fp+precision,spacing)){
                    const std::array<float2,3> metric{{{a.x,a.z},{b.x,b.z},{c.x,c.z}}};
                    macro::RayGrainAxes axes;
                    if(macro::prepareRayGrainAxes(b-a,c-a,metric,axes)){
                        const auto& chart=grain_->uniforms.charts[primary];
                        macro::AnalyticSample s;
                        s.lattice={point.x/p.grain.cellMetres+chart.phase[0],point.z/p.grain.cellMetres+chart.phase[1]};
                        s.originCell=chart.cell;s.toward={dot(toward,axes.u),dot(toward,axes.v),dot(toward,axes.n)};
                        s.footprintCells=float(fp/cell);s.maxRayCells=float(maxRay/cell);
                        const auto anchor=[&](int32_t gx,int32_t gz,float jx,float jz,float& h){
                            h=0;if(!slot.composite||substrateFade<=0)return true;
                            const double dx=(double(std::bit_cast<int32_t>(uint32_t(gx)-chart.cell[0]))+jx-s.lattice.x)*cell;
                            const double dz=(double(std::bit_cast<int32_t>(uint32_t(gz)-chart.cell[1]))+jz-s.lattice.y)*cell;
                            const auto delta=ph.uv(x+axes.u.x*dx+axes.v.x*dz,z+axes.u.z*dx+axes.v.z*dz);
                            if(std::max(std::abs(delta[0]*slot.tile->width),std::abs(delta[1]*slot.tile->height))>=1048576.0)return false;
                            const double value=height(*slot.tile,delta[0],delta[1])*substrateFade/cell;
                            if(!std::isfinite(value))return false;
                            const float bound=p.maxDisplacementMetres/p.grain.cellMetres;
                            h=std::clamp(float(value),-bound,bound);return true;
                        };
                        bool complete=true;
                        const auto hit=macro::intersectAnalyticGrainsAnchored(p,s,slot.composite,
                            float(positive/cell),float(substrateFade),anchor,complete);
                        if(complete&&hit.hit)positive=std::max(positive,double(hit.rayCells)*cell);
                    }
                }
            }
        }
        if(!std::isfinite(positive)||positive<=0||positive>padding_)return baseHit;
        const float corrected=float(double(baseHit)-positive);
        return corrected>.001f&&corrected<=baseHit?corrected:baseHit;
    }

    const gfx::Device* dev_=nullptr;
    const GeometryClipmapGpuRenderer* owner_=nullptr;
    GeometryClipmapHeightPages* pages_=nullptr;
    GeometryClipmapGpuLease view_;
    std::shared_ptr<const GeometryClipmapMaskedPlan> mask_;
    TerrainControlPbrLease material_;
    GeometryClipmapMacroGrainLease grain_;
    std::shared_ptr<const TerrainDisplacementAssets> contrast_;
    uint64_t fence_=0,frame_=0;
    std::array<Slot,32> slots_{};
    std::vector<uint32_t> words_;
    std::vector<std::array<float,4>> phase_;
    GiGpuBvh bvh_;
    std::vector<uint32_t> sourceOrder_;
    size_t firstTerrain_=0;
    size_t decodedBytes_=0;
    float padding_=0;
};
} // namespace aiverse::render
