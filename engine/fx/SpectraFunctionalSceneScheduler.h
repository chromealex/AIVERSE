// Native presentation registry and bounded camera admission. No ECS handles or simulation authority.
#pragma once
#include "SpectraFunctionalBatchTiles.h"
#include <map>
#include <string>
#include <vector>
namespace aiverse::spectra::functional {
struct SceneFunctionalSource {
    std::string identity,effect;
    uint32_t revision=0;
    float3 anchor{};
    float scale=1;
};
struct SceneFunctionalAsset {
    Definition definition;
    float priority=1,level=3;
    bool filtered=false;
    bool valid()const{return definition.valid()&&volume::between(priority,.01f,100)&&volume::between(level,0,3);}
};
struct SceneFunctionalStats {
    size_t tracked=0,inactive=0,invalid=0,candidates=0,visible=0,admitted=0,deferred=0;
    unsigned parts=0,masks=0;
};
struct SceneFunctionalPlan {
    std::array<Definition,kBatchEffects> definitions{};
    std::array<float,kBatchEffects> seconds{},levels{};
    std::array<bool,kBatchEffects> filtered{};
    std::array<std::string,kBatchEffects> identities{};
    size_t count=0;
    unsigned primarySteps=0,shadowSteps=0;
    SceneFunctionalStats stats{};
    // Construct borrowed pointers only after the plan is in its final location.
    std::array<BatchSource,kBatchEffects> sources()const{
        std::array<BatchSource,kBatchEffects> result{};
        for(size_t i=0;i<count;++i)result[i]={&definitions[i],seconds[i],levels[i],filtered[i]};
        return result;
    }
};
// Visibility is a priority hint, not a shadow-culling decision.
// Ambiguous eye-plane projections are always high priority.
inline bool sceneFunctionalOnScreen(float3 lo,float3 hi,const render::mat4& vp){
    bool left=true,right=true,bottom=true,top=true;
    for(unsigned i=0;i<8;++i){
        const auto q=vp*render::float4{(i&1)?hi.x:lo.x,(i&2)?hi.y:lo.y,(i&4)?hi.z:lo.z,1};
        if(!std::isfinite(q.x)||!std::isfinite(q.y)||!std::isfinite(q.w)||q.w<=1e-5f)return true;
        left&=q.x< -1.15f*q.w;right&=q.x>1.15f*q.w;
        bottom&=q.y< -1.15f*q.w;top&=q.y>1.15f*q.w;
    }
    return !(left||right||bottom||top);
}
class SceneFunctionalScheduler {
public:
    static constexpr size_t maxSources=4096,maxAssets=256;
    bool registerAsset(const std::string& name,const SceneFunctionalAsset& a){
        if(name.empty()||name.size()>512||!a.valid()||assets_.size()>=maxAssets)return false;
        return assets_.emplace(name,a).second;
    }
    bool hasAsset(const std::string& name)const{return assets_.count(name)!=0;}
    void unregisterAsset(const std::string& name){
        for(auto it=entries_.begin();it!=entries_.end();)if(it->second.row.effect==name)it=entries_.erase(it);else ++it;
        assets_.erase(name);
    }
    void clear(){entries_.clear();clock_=0;}
    size_t size()const{return entries_.size();}
    // A complete visible snapshot replaces the previous snapshot atomically.
    // Failed snapshots fail closed rather than retaining hidden/stale sources.
    bool synchronize(const std::vector<SceneFunctionalSource>& rows){
        if(rows.size()>maxSources){entries_.clear();return false;}
        std::map<std::string,Entry> next;
        for(const auto& row:rows){
            if(row.identity.empty()||row.identity.size()>512||!hasAsset(row.effect)||
               !volume::bounded(row.anchor,1e6f)||!volume::between(row.scale,.001f,100)){entries_.clear();return false;}
            const auto prior=entries_.find(row.identity);
            const double start=prior!=entries_.end()&&prior->second.row.effect==row.effect&&prior->second.row.revision==row.revision?prior->second.start:clock_;
            if(!next.emplace(row.identity,Entry{row,start}).second){entries_.clear();return false;}
        }
        entries_=std::move(next);return true;
    }
    void advance(float dt){if(std::isfinite(dt)&&dt>=0)clock_+=std::min(dt,.1f);}
    bool plan(const render::mat4& vp,float3 camera,unsigned width,unsigned height,
              const ScreenQualityPolicy& policy,unsigned steps,unsigned shadows,SceneFunctionalPlan& out)const{
        if(!width||!height||!volume::bounded(camera,1e7f)||!policy.valid()||!steps||steps>128||shadows>8)return false;
        struct Candidate {const Entry* entry;const SceneFunctionalAsset* asset;float seconds,level;unsigned parts,masks,steps,shadows;bool visible;double score;};
        std::vector<Candidate> candidates;candidates.reserve(entries_.size());
        SceneFunctionalPlan next;next.stats.tracked=entries_.size();
        for(const auto& kv:entries_){
            const auto& e=kv.second;const auto& asset=assets_.at(e.row.effect);
            const auto d=placed(e.row,asset.definition);
            const float seconds=float(std::min(double(kMaxTime),std::max(0.,clock_-e.start)));
            GpuProgram p;if(!compileGpuProgramContinuous(d,seconds,asset.level,p)){++next.stats.invalid;continue;}
            if(!p.count){++next.stats.inactive;continue;}
            const bool visible=sceneFunctionalOnScreen(p.lo,p.hi,vp);
            const float pixels=projectedVolumePixels(p.lo,p.hi,vp,width,height);
            float level=asset.level;unsigned selectedSteps=steps,selectedShadows=shadows;
            if(policy.enabled){
                ScreenQualityDecision q;
                if(!chooseScreenQuality(policy,pixels,unsigned(std::ceil(level)),steps,shadows,{},q))return false;
                level=std::min(level,q.detailLevel);selectedSteps=q.steps;selectedShadows=q.shadowSteps;
                if(level!=asset.level&&!compileGpuProgramContinuous(d,seconds,level,p)){++next.stats.invalid;continue;}
                if(!p.count){++next.stats.inactive;continue;}
            }
            const auto delta=(p.lo+p.hi)*.5f-camera;
            const double distance=std::sqrt(double(render::dot(delta,delta)));
            const double score=asset.priority*(1.+std::min(double(pixels),4096.))/(1.+.01*distance);
            candidates.push_back({&e,&asset,seconds,level,p.count,p.maskCount,selectedSteps,selectedShadows,visible,score});
            next.stats.visible+=visible;
        }
        next.stats.candidates=candidates.size();
        std::sort(candidates.begin(),candidates.end(),[](const Candidate& a,const Candidate& b){
            if(a.visible!=b.visible)return a.visible>b.visible;
            if(a.score!=b.score)return a.score>b.score;
            return a.entry->row.identity<b.entry->row.identity;
        });
        // Never split overlapping media into approximate separately composited
        // batches. Retain all logical sources; report deferred optical sources.
        for(const auto& c:candidates){
            if(next.count>=kBatchEffects||next.stats.parts+c.parts>kBatchParts||next.stats.masks+c.masks>kBatchMasks){++next.stats.deferred;continue;}
            const auto i=next.count++;
            next.definitions[i]=placed(c.entry->row,c.asset->definition);
            next.seconds[i]=c.seconds;next.levels[i]=c.level;next.filtered[i]=c.asset->filtered;
            next.identities[i]=c.entry->row.identity;next.stats.parts+=c.parts;next.stats.masks+=c.masks;
            next.primarySteps=std::max(next.primarySteps,c.steps);next.shadowSteps=std::max(next.shadowSteps,c.shadows);
        }
        next.stats.admitted=next.count;out=std::move(next);return true;
    }
private:
    struct Entry {SceneFunctionalSource row;double start=0;};
    static Definition placed(const SceneFunctionalSource& row,const Definition& base){
        auto d=base;d.origin=row.anchor+base.origin*row.scale;d.drift=base.drift*row.scale;d.scale=base.scale*row.scale;return d;
    }
    std::map<std::string,SceneFunctionalAsset> assets_;
    std::map<std::string,Entry> entries_;double clock_=0;
};
} // namespace aiverse::spectra::functional
