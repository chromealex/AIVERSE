// Studio-side owner of the Scene SpectraFX runtime status. The render thread
// publishes StudioSpectraSources::status() with each Scene frame; this report
// turns changes into Console lines, answers inspector queries and annotates
// fx_graph_* tool results, so a graph that validates but fails at runtime
// (definition, admission, shader/pipeline compile, HDR draw) is never silent.
#pragma once
#include "engine/data/Json.h"
#include <map>
#include <string>
#include <vector>

namespace aiverse::studio {
class StudioSpectraErrorReport {
public:
    struct Line {std::string text;bool error=true;};
    static constexpr size_t maxEffects=64,maxText=1200;
    // Status: {"error":string,"effects":{name:string}}. Non-object status (no
    // rendered frame) keeps the previous report. Returns true when it changed.
    bool update(const Json& status,std::vector<Line>& lines){
        if(!status.isObject())return false;
        std::map<std::string,std::string> next;
        for(const auto& [name,value]:status["effects"].members()){
            if(next.size()>=maxEffects)break;
            if(!value.isString()||value.str().empty()||name.empty()||name.size()>512)continue;
            next.emplace(name,clip(value.str()));
        }
        const std::string general=status["error"].isString()?clip(status["error"].str()):std::string();
        for(const auto& [name,why]:next){
            const auto old=effects_.find(name);
            if(old==effects_.end()||old->second!=why)lines.push_back({"SpectraFX '"+name+"': "+why,true});
        }
        for(const auto& [name,why]:effects_)
            if(!next.count(name))lines.push_back({"SpectraFX '"+name+"': recovered",false});
        bool attributed=false;
        for(const auto& item:next)attributed=attributed||item.second==general;
        if(!general.empty()&&general!=general_&&!attributed)lines.push_back({"SpectraFX: "+general,true});
        const bool changed=next!=effects_||general!=general_;
        effects_=std::move(next);general_=general;
        return changed;
    }
    std::string effectError(const std::string& effect)const{
        const auto it=effects_.find(effect);
        return it==effects_.end()?std::string():it->second;
    }
    const std::map<std::string,std::string>& effects()const{return effects_;}
    const std::string& general()const{return general_;}
    // Every fx_graph_* result carries the latest Scene runtime status:
    // "sceneErrors" {effect: error}, "sceneError" (general, when set) and
    // "effectSceneError" for the graph named by the request.
    void annotate(const std::string& op,const Json& args,Json& result)const{
        if(op.rfind("fx_graph_",0)!=0||!result.isObject()||result.has("error"))return;
        Json errors=Json::object();
        for(const auto& [name,why]:effects_)errors.set(name,Json::string(why));
        result.set("sceneErrors",std::move(errors));
        if(!general_.empty())result.set("sceneError",Json::string(general_));
        const auto name=args.isObject()?args.getStr("name"):std::string();
        if(const auto why=effectError(name);!name.empty()&&!why.empty())result.set("effectSceneError",Json::string(why));
    }
private:
    static std::string clip(const std::string& text){return text.size()>maxText?text.substr(0,maxText):text;}
    std::map<std::string,std::string> effects_;
    std::string general_;
};
}
