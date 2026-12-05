// View-local, presentation-only live tuning. No graphics resource ownership,
// scene mutation, profile replacement, or temporal reset.
#pragma once
#include "PrismaData.h"
#include "PrismaCompositor.h"
#include <memory>
#include <string>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <limits>
#include <map>
#include <optional>
#include <string_view>
#include <vector>

namespace aiverse::render {
inline bool prismaLiveParameter(PrismaType type,std::string_view name) noexcept {
    using T=PrismaType;
    switch(type){
    case T::Bloom: return name=="intensity"||name=="threshold"||name=="knee"||name=="radius"||name=="tint";
    case T::ColorGrade: return name=="exposure"||name=="contrast"||name=="saturation"||
        name=="temperature"||name=="tint"||name=="lift"||name=="gamma"||name=="gain"||name=="filter";
    case T::Vignette: return name=="intensity"||name=="softness"||name=="color";
    case T::Sharpen: return name=="amount";
    case T::Fade: case T::Letterbox: return name=="amount"||name=="color";
    case T::ChromaticAberration: return name=="intensity";
    case T::AmbientOcclusion: return name=="intensity"||name=="radius"||name=="power"||
        name=="bias"||name=="maxDistance"||name=="maxPixels"||name=="color";
    case T::ScreenSpaceReflections: return name=="intensity"||name=="maxDistance"||
        name=="thickness"||name=="minNormalY"||name=="fresnel"||name=="edgeFade"||
        name=="roughness"||name=="roughCutoff";
    default:return false;
    }
}
inline size_t prismaLiveWidth(const PrismaParamDef& p)noexcept{
    return p.kind==PrismaParamKind::Text?0u:p.kind==PrismaParamKind::Color?3u:1u;
}
inline bool validPrismaLiveValues(PrismaType type,const Json& values,bool allowEmpty=false){
    if(!values.isObject()||(!allowEmpty&&values.size()==0)||values.size()>16)return false;
    for(const auto& [key,v]:values.members()){
        if(!prismaLiveParameter(type,key))return false;
        const PrismaParamDef* found=nullptr;
        for(const auto& p:prismaType(type).params)if(key==p.name){found=&p;break;}
        if(!found)return false;
        const auto numeric=[&](const Json& n){
            if(!n.isNumber())return false;
            const double x=n.toDouble();return std::isfinite(x)&&x>=found->lo&&x<=found->hi;
        };
        if(found->kind==PrismaParamKind::Number){
            if(!numeric(v))return false;
            // AO/SSR intentionally omit zero-intensity passes. Disallow
            // this switch in the initial encoded-pass verification contract.
            if(key=="intensity"&&(type==PrismaType::AmbientOcclusion||
                type==PrismaType::ScreenSpaceReflections)&&v.toDouble()<=0)return false;
        }else if(found->kind==PrismaParamKind::Color){
            if(!v.isArray()||v.size()!=3)return false;
            for(const auto& c:v.items())if(!numeric(c))return false;
        }else return false;
    }
    return true;
}
inline bool applyPrismaLiveValues(PrismaEffect& effect,const Json& values){
    if(!validPrismaLiveValues(effect.type,values,true))return false;
    size_t width=0;for(const auto& p:prismaType(effect.type).params)width+=prismaLiveWidth(p);
    if(effect.values.size()!=width)return false;
    size_t offset=0;
    for(const auto& p:prismaType(effect.type).params){
        const auto n=prismaLiveWidth(p);
        if(values.has(p.name)){
            const auto& v=values[p.name];
            for(size_t i=0;i<n;++i)effect.values[offset+i]=float((n==3?v[i]:v).toDouble());
        }
        offset+=n;
    }
    return true;
}
inline Json prismaLiveValues(const PrismaEffect& effect){
    Json values=Json::object();size_t offset=0;
    for(const auto& p:prismaType(effect.type).params){
        const auto n=prismaLiveWidth(p);
        if(offset+n>effect.values.size())return Json::object();
        if(prismaLiveParameter(effect.type,p.name)){
            if(n==3){Json a=Json::array();for(size_t i=0;i<3;++i)a.push(Json::number(double(effect.values[offset+i]),9));values.set(p.name,std::move(a));}
            else if(n==1)values.set(p.name,Json::number(double(effect.values[offset]),9));
        }
        offset+=n;
    }
    return values;
}
inline bool validPrismaOutputValues(const Json& values,bool allowEmpty=false){
    if(!values.isObject()||(!allowEmpty&&values.size()==0)||values.size()>3)return false;
    for(const auto& [key,v]:values.members()){
        if(key=="toneMapping"||key=="manualExposure"){
            if(v.type()!=Json::Type::Bool)return false;
        }else if(key=="manualEV"){
            if(!v.isNumber()||!std::isfinite(v.toDouble())||v.toDouble()<-12||v.toDouble()>12)return false;
        }else return false;
    }
    return true;
}
inline const char* prismaLiveHdrName(HdrMode mode)noexcept{
    return mode==HdrMode::On?"on":mode==HdrMode::Off?"off":"auto";
}
inline std::optional<HdrMode> parsePrismaLiveHdr(std::string_view mode)noexcept{
    if(mode=="on")return HdrMode::On;
    if(mode=="off")return HdrMode::Off;
    if(mode=="auto")return HdrMode::Auto;
    return {};
}
// Deliberately fixed-resolution and topology-compatible. AutoExposure is
// the only HDR-only effect allowed: its absence in SDR is intentional.
inline bool prismaLiveHdrCompatible(const PrismaSettings& s,PrismaQuality q){
    if(!s.enabled||s.compositor||q<=PrismaQuality::Low)return false;
    bool sdrEffect=false;
    for(const auto* effect:s.activeAt(q)){
        switch(effect->type){
        case PrismaType::AutoExposure:break;
        case PrismaType::ColorGrade:case PrismaType::Bloom:case PrismaType::Vignette:
        case PrismaType::Sharpen:case PrismaType::Fade:case PrismaType::Letterbox:
        case PrismaType::ChromaticAberration:case PrismaType::Posterize:
            sdrEffect=true;break;
        default:return false;
        }
    }
    return sdrEffect;
}
inline bool prismaLiveHdrReserveBounded(int w,int h)noexcept{
    // One additional full-size RGBA16F color, at most 64 MiB.
    return w>0&&h>0&&uint64_t(w)*uint64_t(h)<=uint64_t(64)*1024*1024/8;
}
struct PrismaHdrLiveTarget {
    uint64_t publication=0,version=0,view=0;
    HdrMode mode=HdrMode::Auto;
    std::optional<HdrMode> priorOverride;
    bool hdr=false;
    int width=0,height=0;
    PrismaQuality quality=PrismaQuality::Off;
};
struct PrismaHdrReceipt {
    bool hdr=false;int width=0,height=0;
    PrismaQuality quality=PrismaQuality::Off;
    bool matches(bool actual,int w,int h,PrismaQuality q)const noexcept{
        return hdr==actual&&width==w&&height==h&&quality==q;
    }
};
// Post graph target: the view's encoded authored postfx Shader Graph effect
// and/or fully encoded frame compositor. Replacement only; never adds or
// removes a graph, effect, compositor or camera dependency.
struct PrismaGraphLiveTarget {
    uint64_t publication=0,version=0,view=0;
    bool shaderGraph=false,compositor=false;
    uint32_t compositeMask=0;          // final composite variant that encoded the graph
    int compositorPasses=0;
    std::vector<int> cameraInputs;     // dependency indices read by the current compositor
    Json graph;                        // effective graph document (null without shaderGraph)
    std::optional<Json> priorGraph;    // live override before the edit; empty = inherited
    std::shared_ptr<const PrismaCompositor> priorCompositor; // null = inherited
};
inline std::vector<int> prismaCompositorCameraInputs(const PrismaCompositor& c){
    std::vector<int> used;
    for(PrismaGraphId i=1;i<c.graph().resources().size();++i)
        if(c.graph().resources()[i].external&&c.cameraInput(i)>=0)used.push_back(c.cameraInput(i));
    std::sort(used.begin(),used.end());used.erase(std::unique(used.begin(),used.end()),used.end());
    return used;
}
struct PrismaOutputLiveTarget {
    uint64_t publication=0,version=0,view=0;
    Json values,priorOverride;
    bool manualAvailable=false;
};
struct PrismaLiveTarget {
    uint64_t publication=0,version=0,view=0;
    PrismaType type=PrismaType::ColorGrade;
    Json values,priorOverride;
    bool hdr=false;
};
class PrismaLiveTuning {
public:
    void enable(uint64_t view){
        if(publication_&&view_==view)return;
        reset();view_=view;
        auto n=serial_.load(std::memory_order_relaxed);
        while(n!=std::numeric_limits<uint64_t>::max()){
            if(serial_.compare_exchange_weak(n,n+1,std::memory_order_relaxed)){publication_=n+1;return;}
        }
    }
    void reset()noexcept{publication_=0;version_=1;view_=0;applied_=false;overrides_.clear();observed_.clear();pending_.reset();outputOverride_={};outputObserved_.reset();outputPending_=outputManualPending_=false;hdrOverride_.reset();hdrObserved_.reset();hdrPending_.reset();graphOverride_.reset();graphOverrideKey_.clear();compositorOverride_.reset();graphObserved_.reset();graphPending_.reset();}
    void retireView(uint64_t view)noexcept{if(publication_&&view==view_)reset();}
    void invalidateObservation()noexcept{observed_.clear();outputObserved_.reset();hdrObserved_.reset();graphObserved_.reset();applied_=false;}
    const std::vector<PrismaLiveTarget>& targets()const noexcept{return observed_;}
    std::optional<PrismaLiveTarget> target(uint64_t publication,PrismaType type)const{
        for(const auto& t:observed_)if(t.publication==publication&&t.version==version_&&t.type==type)return t;
        return {};
    }
    const std::optional<PrismaOutputLiveTarget>& outputTarget()const noexcept{return outputObserved_;}
    const std::optional<PrismaHdrLiveTarget>& hdrTarget()const noexcept{return hdrObserved_;}
    bool hdrPending()const noexcept{return hdrPending_.has_value();}
    bool hdrExposureHold(uint64_t view)const noexcept{return outputApplies(view)&&(hdrPending_||hdrOverride_);}
    bool publishHdr(uint64_t publication,uint64_t version,HdrMode mode){
        if(!hdrObserved_||hdrObserved_->publication!=publication||version_!=version||version>UINT64_MAX-2||!ready()||
           (mode!=HdrMode::On&&mode!=HdrMode::Off&&mode!=HdrMode::Auto))return false;
        const auto old=*hdrObserved_;
        hdrOverride_=mode;++version_;
        hdrPending_=PrismaHdrReceipt{hdrAtQuality(mode,old.quality,true),old.width,old.height,old.quality};
        invalidateObservation();return true;
    }
    bool restoreHdr(uint64_t publication,uint64_t version,const PrismaHdrLiveTarget& prior){
        if(!publication||publication!=publication_||prior.publication!=publication||prior.view!=view_||
           version!=version_||version==UINT64_MAX)return false;
        hdrOverride_=prior.priorOverride;++version_;
        hdrPending_=PrismaHdrReceipt{prior.hdr,prior.width,prior.height,prior.quality};
        invalidateObservation();return true;
    }
    void completeHdr(uint64_t view,HdrMode mode,bool actual,bool accepted,int w,int h,PrismaQuality q){
        if(!outputApplies(view)||!accepted||!prismaLiveHdrReserveBounded(w,h)||
           actual!=hdrAtQuality(mode,q,true))return;
        if(hdrPending_&&!hdrPending_->matches(actual,w,h,q))return;
        hdrPending_.reset();hdrObserved_=PrismaHdrLiveTarget{publication_,version_,view_,mode,hdrOverride_,actual,w,h,q};
    }
    bool outputApplies(uint64_t view)const noexcept{return applied_&&publication_&&view==view_;}
    bool hasManualOverride(uint64_t view)const noexcept{return outputApplies(view)&&(outputOverride_.has("manualExposure")||outputOverride_.has("manualEV"));}
    bool outputManualMode(uint64_t view,bool inherited)const{
        return outputApplies(view)&&outputOverride_.has("manualExposure")?outputOverride_.getBool("manualExposure"):inherited;
    }
    float outputManualEV(uint64_t view,float inherited)const{
        return outputApplies(view)&&outputOverride_.has("manualEV")?float(outputOverride_["manualEV"].toDouble()):inherited;
    }
    bool outputToneMapping(uint64_t view,bool inherited)const{
        return outputApplies(view)&&outputOverride_.has("toneMapping")?outputOverride_.getBool("toneMapping"):inherited;
    }
    bool outputExposurePending(uint64_t view)const noexcept{return outputApplies(view)&&outputManualPending_;}
    bool publishOutput(uint64_t publication,uint64_t version,const Json& patch){
        if(!outputObserved_||outputObserved_->publication!=publication||version_!=version||version>UINT64_MAX-2||
           !ready()||!validPrismaOutputValues(patch))return false;
        const bool exposure=patch.has("manualExposure")||patch.has("manualEV");
        if(exposure&&!outputObserved_->manualAvailable)return false;
        const bool manual=patch.has("manualExposure")?patch.getBool("manualExposure"):outputObserved_->values.getBool("manualExposure");
        if(patch.has("manualEV")&&!manual)return false;
        Json next=outputOverride_.isObject()?outputOverride_:Json::object();
        for(const auto& [key,v]:patch.members())next.set(key,v);
        outputOverride_=std::move(next);++version_;outputPending_=true;outputManualPending_=exposure;
        invalidateObservation();return true;
    }
    bool restoreOutput(uint64_t publication,uint64_t version,const Json& prior){
        if(!publication||publication!=publication_||version!=version_||version==UINT64_MAX||!validPrismaOutputValues(prior,true))return false;
        outputManualPending_=outputOverride_.has("manualExposure")||outputOverride_.has("manualEV")||prior.has("manualExposure")||prior.has("manualEV");
        outputOverride_=prior;++version_;outputPending_=true;invalidateObservation();return true;
    }
    // Called after the actual HDR composite, before complete() closes the view.
    void completeOutput(uint64_t view,bool hdr,bool composite,bool tone,bool manualAvailable,bool manual,float ev){
        if(!outputApplies(view)||!hdr||!composite)return;
        Json values=Json::object();values.set("toneMapping",Json::fromBool(tone));
        if(manualAvailable){values.set("manualExposure",Json::fromBool(manual));values.set("manualEV",Json::number(double(ev),9));}
        outputObserved_=PrismaOutputLiveTarget{publication_,version_,view_,std::move(values),
            outputOverride_.isObject()?outputOverride_:Json::object(),manualAvailable};
        if(outputPending_&&(!outputManualPending_||manualAvailable)){
            outputPending_=outputManualPending_=false;
        }
    }
    bool publish(uint64_t publication,uint64_t version,PrismaType type,const Json& patch){
        const auto old=target(publication,type);
        if(!old||old->version!=version||version>UINT64_MAX-2||!ready()||
           !validPrismaLiveValues(type,patch))return false;
        Json next=old->priorOverride;
        for(const auto& [key,v]:patch.members())next.set(key,v);
        auto copy=overrides_;copy[type]=std::move(next);overrides_.swap(copy);
        ++version_;pending_=type;invalidateObservation();return true;
    }
    bool restore(uint64_t publication,uint64_t version,PrismaType type,const Json& prior){
        if(!publication||publication!=publication_||version!=version_||version==UINT64_MAX||
           !validPrismaLiveValues(type,prior,true))return false;
        auto copy=overrides_;
        if(prior.size())copy[type]=prior;else copy.erase(type);
        overrides_.swap(copy);++version_;pending_=type;invalidateObservation();return true;
    }
    // Call only after resolving the authored volume stack. Never replace
    // the base profile or other views' settings.
    void apply(uint64_t view,PrismaSettings& settings){
        applied_=false;
        if(!publication_||view!=view_)return;
        observed_.clear();outputObserved_.reset();hdrObserved_.reset();applied_=true;
        if(hdrOverride_)settings.hdr=*hdrOverride_;
        // Replace only an existing graph/compositor of the resolved profile.
        if(graphOverride_)for(auto& effect:settings.effects)
            if(effect.type==PrismaType::ShaderGraph)effect.shaderGraph=*graphOverride_;
        if(compositorOverride_&&settings.compositor)settings.compositor=compositorOverride_;
        for(auto& effect:settings.effects){
            const auto it=overrides_.find(effect.type);
            if(it!=overrides_.end()&&!applyPrismaLiveValues(effect,it->second))applied_=false;
        }
    }
    void endView()noexcept{applied_=false;}
    template<class Encoded> void complete(uint64_t view,const PrismaSettings& settings,bool hdr,Encoded encoded){
        if(!publication_||view!=view_||!applied_)return;
        applied_=false;
        for(const auto& effect:settings.effects){
            if(!effect.enabled||!encoded(effect.type))continue;
            auto values=prismaLiveValues(effect);
            if(!values.size()||!validPrismaLiveValues(effect.type,values))continue;
            const auto it=overrides_.find(effect.type);
            observed_.push_back({publication_,version_,view_,effect.type,std::move(values),
                it==overrides_.end()?Json::object():it->second,hdr});
            if(pending_&&*pending_==effect.type)pending_.reset();
        }
    }
    bool ready()const noexcept{return !pending_&&!outputPending_&&!hdrPending_&&!graphPending_;}
    const std::optional<PrismaGraphLiveTarget>& graphTarget()const noexcept{return graphObserved_;}
    bool graphPending()const noexcept{return graphPending_.has_value();}
    // Exactly one of graph/compositor. The candidate was already compiled by
    // the existing graph::compile / PrismaCompositor::compile owners.
    bool publishGraph(uint64_t publication,uint64_t version,const Json* graph,
                      std::shared_ptr<const PrismaCompositor> compositor){
        if(!graphObserved_||graphObserved_->publication!=publication||version_!=version||
           version>UINT64_MAX-2||!ready()||bool(graph)==bool(compositor))return false;
        if(graph){
            if(!graphObserved_->shaderGraph||!graph->isObject())return false;
            graphOverride_=*graph;graphOverrideKey_=graph->dump(-1);
            graphPending_=GraphReceipt{true,graphOverrideKey_,nullptr,0};
        }else{
            if(!graphObserved_->compositor)return false;
            const auto passes=compositor->commands().size();
            compositorOverride_=std::move(compositor);
            graphPending_=GraphReceipt{false,{},compositorOverride_.get(),passes};
        }
        ++version_;invalidateObservation();return true;
    }
    bool restoreGraph(uint64_t publication,uint64_t version,const PrismaGraphLiveTarget& prior,bool compositor){
        if(!publication||publication!=publication_||prior.publication!=publication||prior.view!=view_||
           version!=version_||version==UINT64_MAX)return false;
        if(compositor){
            compositorOverride_=prior.priorCompositor;
            graphPending_=GraphReceipt{false,{},nullptr,0,true};
        }else{
            graphOverride_=prior.priorGraph;
            graphOverrideKey_=graphOverride_?graphOverride_->dump(-1):std::string();
            graphPending_=GraphReceipt{true,{},nullptr,0,true};
        }
        ++version_;invalidateObservation();return true;
    }
    // Call after the final composite and compositor of this view, before
    // complete(). graphKey is the encoded graph text (empty when omitted).
    void completeGraph(uint64_t view,const PrismaSettings& settings,bool graphEncoded,
                       const std::string& graphKey,uint32_t mask,int compositorPasses){
        if(!outputApplies(view))return;
        const auto* graphEffect=settings.find(PrismaType::ShaderGraph);
        const bool shader=graphEncoded&&graphEffect&&graphEffect->enabled&&!graphKey.empty();
        const bool comp=settings.compositor&&compositorPasses>0&&
            size_t(compositorPasses)==settings.compositor->commands().size();
        if(graphPending_){
            const auto& r=*graphPending_;
            const bool ok=r.graph?(shader&&(r.restore?(!graphOverride_||graphKey==graphOverrideKey_):graphKey==r.key)):
                (comp&&(r.restore?(!compositorOverride_||settings.compositor==compositorOverride_):
                    (settings.compositor.get()==r.compositor&&size_t(compositorPasses)==r.passes)));
            if(!ok)return;
            graphPending_.reset();
        }
        if(!shader&&!comp)return;
        PrismaGraphLiveTarget t{publication_,version_,view_,shader,comp,mask,comp?compositorPasses:0,{},
            shader?graphEffect->shaderGraph:Json(),graphOverride_,compositorOverride_};
        if(comp)t.cameraInputs=prismaCompositorCameraInputs(*settings.compositor);
        graphObserved_=std::move(t);
    }
private:
    inline static std::atomic<uint64_t> serial_{0};
    uint64_t publication_=0,version_=1,view_=0;
    bool applied_=false;
    std::map<PrismaType,Json> overrides_;
    std::vector<PrismaLiveTarget> observed_;
    std::optional<PrismaType> pending_;
    Json outputOverride_;
    std::optional<PrismaOutputLiveTarget> outputObserved_;
    bool outputPending_=false,outputManualPending_=false;
    std::optional<HdrMode> hdrOverride_;
    std::optional<PrismaHdrLiveTarget> hdrObserved_;
    std::optional<PrismaHdrReceipt> hdrPending_;
    struct GraphReceipt {
        bool graph=false;std::string key;const PrismaCompositor* compositor=nullptr;size_t passes=0;
        bool restore=false;
    };
    std::optional<Json> graphOverride_;
    std::string graphOverrideKey_;
    std::shared_ptr<const PrismaCompositor> compositorOverride_;
    std::optional<PrismaGraphLiveTarget> graphObserved_;
    std::optional<GraphReceipt> graphPending_;
};
} // namespace aiverse::render
