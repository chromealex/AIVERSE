// Per-primary-view local-light selection. No GPU allocations, no ECS
// dependency, no lighting changes. Stable table layers for retained maps.
#pragma once
#include "Lights.h"
#include "VirtualShadowLocalRaster.h"
#include <limits>
#include <map>

namespace aiverse::render {
struct VirtualShadowLightRegistryStats {
    size_t submitted=0,eligible=0,selectedLights=0,selectedFaces=0;
    size_t duplicateKeys=0,invalid=0,budgetDeclined=0,retainedFaces=0;
};
class VirtualShadowLightRegistry {
public:
    bool prepare(std::span<const PointLight> lights,float3 focus,uint64_t worldEpoch,
                 size_t faceBudget=kLocalShadowLayers){
        stats_={};stats_.submitted=lights.size();
        if(!worldEpoch||!localShadowFinite(focus)||lights.size()>LightSystem::kMaxLights){
            clear();return false;
        }
        faceBudget=std::min(faceBudget,size_t(kLocalShadowLayers));
        const auto old=worldEpoch==worldEpoch_?set_:LocalShadowProjectionSet{};
        LocalShadowProjectionSet next;
        try{
            std::map<uint32_t,size_t> counts;
            for(const auto& l:lights)if(l.key)++counts[l.key];
            struct Candidate {
                const PointLight* light;
                double score;
                size_t faces;
                std::array<LocalShadowProjection,6> projections{};
            };
            std::vector<Candidate> candidates;
            for(const auto& l:lights){
                if(!l.virtualShadowLifetime)continue;
                if(l.key&&counts[l.key]!=1){++stats_.duplicateKeys;continue;}
                if(!l.key||!localShadowFinite(l.pos)||!localShadowFinite(l.color)||
                   !std::isfinite(l.radius)||l.radius<=.01f||l.radius>32768.f||
                   !std::isfinite(l.intensity)||l.intensity<=0||
                   !std::isfinite(l.rank)||!std::isfinite(l.priority)||
                   !std::isfinite(l.sourceRadius)||!std::isfinite(l.halfLength)||
                   l.sourceRadius!=0||l.halfLength!=0||!std::isfinite(l.cosOuter)){
                    ++stats_.invalid;continue;
                }
                const auto kind=l.spot()?VirtualShadowLightKind::Spot:VirtualShadowLightKind::Point;
                Candidate c{&l,0,l.spot()?size_t(1):size_t(6)};
                const float nearPlane=std::clamp(l.radius*.001f,.001f,.05f);
                bool valid=true;
                for(size_t face=0;face<c.faces;++face){
                    const VirtualShadowMapIdentity id{l.key,l.virtualShadowLifetime,1,kind,uint8_t(face)};
                    valid&=l.spot()?localShadowSpotProjection(id,l.pos,l.dir,l.cosOuter,nearPlane,l.radius,c.projections[face]):
                        localShadowPointProjection(id,l.pos,nearPlane,l.radius,c.projections[face]);
                }
                const double distance=length(l.pos-focus);
                const double lum=std::max(0.,.3*double(l.color.x)+.55*double(l.color.y)+.15*double(l.color.z));
                const double power=l.rank>=0?l.rank:l.intensity;
                c.score=lum*power*l.radius*std::max(0.,1.+double(l.priority))/(1.+distance*.08);
                if(!valid||!std::isfinite(c.score)||c.score<=0){++stats_.invalid;continue;}
                for(const auto& m:old.frame.maps)if(m.valid()&&m.light==l.key&&
                    m.lifetime==l.virtualShadowLifetime&&m.kind==kind){c.score*=1.25;break;}
                candidates.push_back(std::move(c));++stats_.eligible;
            }
            std::sort(candidates.begin(),candidates.end(),[](const auto& a,const auto& b){
                return a.score!=b.score?a.score>b.score:a.light->key<b.light->key;
            });
            struct Face {LocalShadowProjection p;int layer=-1;};
            std::vector<Face> selected;
            size_t remaining=faceBudget;
            for(const auto& c:candidates){
                if(c.faces>remaining){++stats_.budgetDeclined;continue;}
                remaining-=c.faces;++stats_.selectedLights;
                for(size_t i=0;i<c.faces;++i){
                    auto p=c.projections[i];int layer=-1;
                    for(size_t j=0;j<old.frame.maps.size();++j){
                        const auto& m=old.frame.maps[j];
                        if(m.valid()&&m.light==p.map.light&&m.lifetime==p.map.lifetime&&
                           m.kind==p.map.kind&&m.face==p.map.face){
                            layer=int(j);p.map=m;
                            if(localShadowSameProjection(p,old.projections[j]))++stats_.retainedFaces;
                            else{
                                if(revision_==UINT64_MAX){clear();return false;}
                                p.map.projectionRevision=++revision_;
                            }
                            break;
                        }
                    }
                    if(layer<0){
                        if(revision_==UINT64_MAX){clear();return false;}
                        p.map.projectionRevision=++revision_;
                    }
                    selected.push_back({p,layer});
                }
            }
            // Reserve ALL retained slots before assigning new lights, so
            // priority reorder cannot displace an otherwise unchanged map.
            for(const auto& face:selected)if(face.layer>=0){
                const auto i=size_t(face.layer);
                next.frame.maps[i]=face.p.map;next.projections[i]=face.p;
            }
            for(const auto& face:selected)if(face.layer<0){
                size_t i=0;
                while(i<next.frame.maps.size()&&next.frame.maps[i].valid())++i;
                if(i==next.frame.maps.size()){clear();return false;}
                next.frame.maps[i]=face.p.map;next.projections[i]=face.p;
            }
            stats_.selectedFaces=selected.size();
            if(selected.empty()){clear();return false;}
            if(!next.valid()){clear();return false;}
            set_=next;worldEpoch_=worldEpoch;return true;
        }catch(...){clear();return false;}
    }
    void clear(){set_={};worldEpoch_=0;} // never reset projection revision
    const LocalShadowProjectionSet& projections()const{return set_;}
    const VirtualShadowLightRegistryStats& stats()const{return stats_;}
private:
    LocalShadowProjectionSet set_{};
    uint64_t worldEpoch_=0,revision_=0;
    VirtualShadowLightRegistryStats stats_{};
};
} // namespace aiverse::render
