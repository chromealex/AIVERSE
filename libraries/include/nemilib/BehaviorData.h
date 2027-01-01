#pragma once
#include <nemilib/BehaviorRuntime.h>
#include <nemilib/BehaviorAdaptive.h>
#include <nemilib/BehaviorContext.h>
#include <nemilib/BehaviorCapture.h>
#include <nemilib/BehaviorPersonality.h>
#include "engine/data/fledge/RuleRows.h"
#include <charconv>
#include <initializer_list>
#include <set>
#include <string>
#include <string_view>

namespace nemi::lib {

namespace ai_data {
[[noreturn]] inline void fail(const std::string& path,const char* message) {
    throw JsonError(path+": "+message);
}
inline void keys(const Json& j,const std::string& path,
                 std::initializer_list<std::string_view> allowed) {
    if (!j.isObject()) fail(path,"expected object");
    std::set<std::string> seen;
    for (const auto& [key,value]:j.members()) {
        (void)value;
        if (std::find(allowed.begin(),allowed.end(),key)==allowed.end())
            fail(path+"."+key,"unknown field");
        if (!seen.insert(key).second) fail(path+"."+key,"duplicate field");
    }
}
inline const Json& required(const Json& j,const std::string& path,const char* key) {
    if (!j.has(key)) fail(path+"."+key,"required field");
    return j[key];
}
inline const std::vector<Json>& array(const Json& j,const std::string& path,std::size_t cap) {
    if (!j.isArray() || j.size()>cap) fail(path,"expected bounded array");
    return j.items();
}
inline std::string at(const std::string& path,std::size_t index) {
    return path+"["+std::to_string(index)+"]";
}
template<class T>
T decimal(std::string_view text,T lo,T hi,const std::string& path) {
    T n{};
    const auto parsed=std::from_chars(text.data(),text.data()+text.size(),n);
    if (text.empty() || parsed.ec!=std::errc{} || parsed.ptr!=text.data()+text.size() ||
        n<lo || n>hi || std::to_string(n)!=text) fail(path,"expected canonical bounded integer");
    return n;
}
template<class T>
T integer(const Json& j,T lo,T hi,const std::string& path) {
    if (!j.isNumber()) fail(path,"expected integer");
    return decimal<T>(j.numberLiteral(),lo,hi,path);
}
inline std::uint32_t u32(const Json& j,const std::string& path,std::uint32_t lo=1,
                        std::uint32_t hi=UINT32_MAX) {
    return integer(j,lo,hi,path);
}
inline std::uint32_t field(const Json& j,const std::string& p,const char* k,
                           std::uint32_t lo=1,std::uint32_t hi=UINT32_MAX) {
    return u32(required(j,p,k),p+"."+k,lo,hi);
}
// 64-bit masks and stable sample IDs use decimal strings to survive JS editors.
inline std::uint64_t mask(const Json& j,const std::string& p,std::uint64_t lo=0) {
    if (!j.isString()) fail(p,"expected decimal string");
    return decimal<std::uint64_t>(j.str(),lo,UINT64_MAX,p);
}
inline AiCondition condition(const Json& j,const std::string& p) {
    keys(j,p,{"yes","no"});
    AiCondition c{};
    if (j.has("yes")) c.yes=mask(j["yes"],p+".yes");
    if (j.has("no")) c.no=mask(j["no"],p+".no");
    if (!c.valid()) fail(p,"conflicting fact masks");
    return c;
}
inline AiCondition optionalCondition(const Json& j,const std::string& p,const char* k) {
    return j.has(k)?condition(j[k],p+"."+k):AiCondition{};
}
inline std::string string(const Json& j,const std::string& p) {
    if (!j.isString()) fail(p,"expected string");
    return j.str();
}
inline AiFeatures vector8(const Json& j,const std::string& p,std::int32_t limit) {
    const auto& rows=array(j,p,aiFeatureCount);
    if (rows.size()!=aiFeatureCount) fail(p,"expected eight values");
    AiFeatures result{};
    for (std::size_t i=0;i<rows.size();++i)
        result[i]=integer(rows[i],-limit,limit,at(p,i));
    return result;
}
inline Json number(std::int64_t n) {return Json::number(n);}
inline Json vector8Json(const AiFeatures& values) {
    auto out=Json::array();
    for (auto v:values) out.push(number(v));
    return out;
}
inline void version(const Json& j,const std::string& p) {
    (void)field(j,p,"schema",1,1);
}
} // namespace ai_data

// Optional settings are part of the same planning document; no second
// configuration owner. No capture is enabled simply by loading an asset.
struct AiAuthoredCapture {
    std::uint32_t capacity{4096};
    std::vector<std::uint32_t> labels;
};
inline constexpr std::array<const char*,aiChannelCount> aiChannelNames{
    "planning","environment","influence","director","learned","social","negotiation","motivation","group","prediction","dialogue","story","intelligence","organization","culture","counterfactual","creativity","llmBridge","evolution"};
// Reusable setup-time profiles contain configuration only, not observed
// episodes, emotions, revisions or live entity references.
struct AiAuthoredLivingProfile {
    std::uint32_t id{};
    AiMemoryConfig memory;
    std::array<std::uint16_t,aiTraitCount> traits{500,500,500,500,500,500};
    std::uint16_t recoveryPerTick=1;
};
inline bool validAiLivingProfile(const AiAuthoredLivingProfile& p) {
    AiMemory m;m.config=p.memory;
    AiPersonality person;person.traits=p.traits;person.recoveryPerTick=p.recoveryPerTick;
    return p.id&&validAiMemory(m)&&validAiPersonality(person);
}
namespace ai_data {
inline AiAuthoredLivingProfile livingProfile(fledge::RuleRows& in,const std::string& p) {
    AiAuthoredLivingProfile out;auto& m=out.memory;
    in(out.id);for(auto& t:out.traits)in(t);
    in(out.recoveryPerTick,m.capacity,m.decayInterval,m.decayPerInterval);
    if(!validAiLivingProfile(out))fail(p,"invalid profile");
    return out;
}
} // namespace ai_data
inline AiAuthoredLivingProfile readAiLivingProfile(const Json& j,const std::string& p) {
    fledge::RuleRows in(j,fledge::RuleFile::LivingProfile,p);
    return ai_data::livingProfile(in,p);
}
inline Json writeAiLivingProfile(const AiAuthoredLivingProfile& p) {
    using namespace ai_data;
    if(!validAiLivingProfile(p))fail("ai.livingProfiles","invalid profile");
    auto out=Json::object(),traits=Json::array(),memory=Json::object();
    out.set("id",number(p.id));for(auto v:p.traits)traits.push(number(v));
    out.set("traits",std::move(traits));out.set("recoveryPerTick",number(p.recoveryPerTick));
    memory.set("capacity",number(p.memory.capacity));memory.set("decayInterval",number(p.memory.decayInterval));
    memory.set("decayPerInterval",number(p.memory.decayPerInterval));out.set("memory",std::move(memory));
    return out;
}
struct AiAuthoredPlanning {
    std::uint32_t tickCredits{65536},desiredPeriod{1};
    std::vector<AiPlanningDefinition> definitions;
    std::optional<AiSharedBudgetConfig> sharedBudget{};
    std::optional<AiAuthoredCapture> capture{};
    std::vector<AiAuthoredLivingProfile> livingProfiles{};
};
inline void validateAiAuthoredSettings(const AiAuthoredPlanning& p) {
    using namespace ai_data;
    if (p.sharedBudget) {
        const auto& c=*p.sharedBudget;
        if (c.tickCredits!=p.tickCredits || c.desiredPeriod!=p.desiredPeriod || !aiVisitCredits(c))
            fail("ai.sharedBudget","channel caps must fit the authored tick budget");
        for (const auto& d:p.definitions)
            if (d.workBudget>c.caps[static_cast<std::size_t>(AiChannel::Planning)])
                fail("ai.sharedBudget.planning","cap smaller than a planner work budget");
        const auto influence=c.caps[static_cast<std::size_t>(AiChannel::Influence)];
        const auto learned=c.caps[static_cast<std::size_t>(AiChannel::Learned)];
        if ((influence && influence<4097) || (learned && learned<32))
            fail("ai.sharedBudget","nonzero influence/learned caps must cover minimum adapter cost");
    }
    if(p.livingProfiles.size()>256)fail("ai.livingProfiles","too many profiles");
    std::set<std::uint32_t> profiles;
    for(const auto& profile:p.livingProfiles)
        if(!validAiLivingProfile(profile)||!profiles.insert(profile.id).second)
            fail("ai.livingProfiles","invalid or duplicate profile ID");
    if (p.capture && !validAiCapture({p.capture->capacity,p.capture->labels,{}}))
        fail("ai.capture","invalid capacity or duplicate/unsorted labels");
}
inline void readAiAuthoredSettings(fledge::RuleRows& in,AiAuthoredPlanning& out) {
    if (in.next()) {
        AiSharedBudgetConfig c;c.tickCredits=out.tickCredits;c.desiredPeriod=out.desiredPeriod;
        for (auto& cap:c.caps) in(cap);
        out.sharedBudget=c;
    }
    if (in.next()) {
        AiAuthoredCapture c;in(c.capacity);in.list(c.labels,[&](auto& id){in(id);});
        out.capture=std::move(c);
    }
    if (in.next()) {
        in.list(out.livingProfiles,[&](auto& p){p=ai_data::livingProfile(in,ai_data::at("ai.livingProfiles",std::size_t(&p-out.livingProfiles.data())));});
        std::sort(out.livingProfiles.begin(),out.livingProfiles.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    }
    validateAiAuthoredSettings(out);
}
inline void writeAiAuthoredSettings(const AiAuthoredPlanning& authored,Json& out) {
    using namespace ai_data;
    validateAiAuthoredSettings(authored);
    if (authored.sharedBudget) {
        auto row=Json::object();
        for (std::size_t i=0;i<aiChannelNames.size();++i)
            if(i<aiLegacyChannelCount || authored.sharedBudget->caps[i])
                row.set(aiChannelNames[i],number(authored.sharedBudget->caps[i]));
        out.set("sharedBudget",std::move(row));
    }
    if(!authored.livingProfiles.empty()){
        auto profiles=authored.livingProfiles;std::sort(profiles.begin(),profiles.end(),[](const auto& a,const auto& b){return a.id<b.id;});
        auto rows=Json::array();for(const auto& p:profiles)rows.push(writeAiLivingProfile(p));out.set("livingProfiles",std::move(rows));
    }
    if (authored.capture) {
        auto row=Json::object(),labels=Json::array();
        row.set("capacity",number(authored.capture->capacity));
        for (auto id:authored.capture->labels) labels.push(number(id));
        row.set("labels",std::move(labels));out.set("capture",std::move(row));
    }
}

namespace ai_data {
// 64 truths: any number is a value.
inline void facts(fledge::RuleRows& in,AiCondition& c) {c.yes=AiFacts(in.next());c.no=AiFacts(in.next());}
inline void planning(fledge::RuleRows& in,AiPlanningDefinition& d,const std::string& p) {
    in(d.id,d.kind,d.stateBudget,d.workBudget);
    in.list(d.actions,[&](AiAction& a){in(a.id,a.cost);facts(in,a.requiresFacts);a.set=AiFacts(in.next());a.clear=AiFacts(in.next());});
    std::sort(d.actions.begin(),d.actions.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    if (d.kind==AiPlannerKind::Htn) {
        in(d.root);
        in.list(d.methods,[&](AiMethod& m){in(m.id,m.task);facts(in,m.requiresFacts);in.list(m.subtasks,[&](auto& t){in(t);});});
        std::sort(d.methods.begin(),d.methods.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    } else if (d.kind==AiPlannerKind::Tree) {
        in.list(d.nodes,[&](AiNode& n){
            in(n.kind);
            if (n.kind==AiNodeKind::Condition) facts(in,n.condition);
            else if (n.kind==AiNodeKind::Intent) in(n.intent);
            else in(n.first,n.count);
        });
        in.list(d.edges,[&](auto& e){in(e);});
    }
    if (!validAiDefinition(d)) fail(p,"invalid graph, action reference or budget");
}
} // namespace ai_data
inline AiPlanningDefinition readAiDefinition(const Json& j,const std::string& p) {
    fledge::RuleRows in(j,fledge::RuleFile::AiPlan,p);AiPlanningDefinition d;
    ai_data::planning(in,d,p);
    return d;
}
inline AiAuthoredPlanning readAiPlanning(const Json& j) {
    using namespace ai_data;
    fledge::RuleRows in(j,fledge::RuleFile::AiPlans);AiAuthoredPlanning out;auto& all=out.definitions;
    in(out.tickCredits,out.desiredPeriod);
    in.list(all,[&](AiPlanningDefinition& d){planning(in,d,at("ai.definitions",std::size_t(&d-all.data())));});
    std::sort(all.begin(),all.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    if (std::adjacent_find(all.begin(),all.end(),[](const auto& a,const auto& b){return a.id==b.id;})!=all.end())
        fail("ai.definitions","duplicate definition ID");
    readAiAuthoredSettings(in,out);
    return out;
}
inline AiFrozenPolicy readAiModel(const Json& j) {
    fledge::RuleRows in(j,fledge::RuleFile::AiWeights);AiFrozenPolicy out;
    in.list(out.actions,[&](AiLearnedAction& a){in(a.id);for(auto& w:a.weights)in(w);});
    std::sort(out.actions.begin(),out.actions.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    if (!validFrozenPolicy(out)) ai_data::fail("model","invalid model or duplicate action ID");
    return out;
}
inline Json writeAiModel(const AiFrozenPolicy& model) {
    using namespace ai_data;
    if (!validFrozenPolicy(model)) fail("model","invalid frozen model");
    auto out=Json::object();out.set("schema",number(1));
    auto rows=Json::array();
    for (const auto& a:model.actions) {
        auto row=Json::object();row.set("id",number(a.id));row.set("weights",vector8Json(a.weights));
        rows.push(std::move(row));
    }
    out.set("actions",std::move(rows));return out;
}
inline std::vector<AiTrainingSample> readAiDataset(const Json& j,const AiFrozenPolicy& model) {
    using namespace ai_data;
    if (!validFrozenPolicy(model)) fail("dataset","invalid reference model");
    std::vector<std::int64_t> known;for (const auto& a:model.actions) known.push_back(a.id);
    fledge::RuleRows in(j,fledge::RuleFile::AiSamples,{},known);std::vector<AiTrainingSample> out;
    in.list(out,[&](AiTrainingSample& s){s.id=std::uint64_t(in.next());for(auto& f:s.features)in(f);in(s.demonstrated);});
    std::sort(out.begin(),out.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    if (std::adjacent_find(out.begin(),out.end(),[](const auto& a,const auto& b){return a.id==b.id;})!=out.end())
        fail("dataset.samples","duplicate sample ID");
    return out;
}

inline Json writeAiDataset(std::span<const AiTrainingSample> samples,const AiFrozenPolicy& model) {
    using namespace ai_data;
    if (samples.empty() || samples.size()>4096 || !validFrozenPolicy(model))
        fail("dataset","invalid training set or reference model");
    auto sorted=std::vector<AiTrainingSample>(samples.begin(),samples.end());
    std::sort(sorted.begin(),sorted.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    auto rows=Json::array();
    std::uint64_t previous=0;
    for (const auto& s:sorted) {
        if (s.id<=previous || !validFeatures(s.features) ||
            std::none_of(model.actions.begin(),model.actions.end(),[&](const auto& a){return a.id==s.demonstrated;}))
            fail("dataset.samples","invalid or duplicate sample");
        previous=s.id;
        auto row=Json::object();row.set("id",Json::string(std::to_string(s.id)));
        row.set("features",vector8Json(s.features));row.set("action",number(s.demonstrated));
        rows.push(std::move(row));
    }
    auto out=Json::object();out.set("schema",number(1));out.set("samples",std::move(rows));return out;
}
inline AiDirectorConfig readAiDirectorConfig(const Json& j) {
    fledge::RuleRows in(j,fledge::RuleFile::AiPace);AiDirectorConfig out;
    in(out.minimum,out.maximum,out.target,out.deadband,out.slew,out.restAt,out.challengeAt,out.interval,out.cooldown);
    if (!validDirectorConfig(out)) ai_data::fail("director","invalid thresholds or interval");
    return out;
}
inline AiQueryConfig readAiQueryConfig(const Json& j) {
    fledge::RuleRows in(j,fledge::RuleFile::AiPlaces);AiQueryConfig out;
    out.requiredTags=std::uint64_t(in.next());out.excludedTags=std::uint64_t(in.next());
    in(out.maxPathCost,out.maxExposure,out.pathWeight,out.exposureWeight,out.utilityWeight);
    if (rankEnvironment({},out,1,1).status!=AiQueryStatus::Complete) ai_data::fail("environment","invalid query policy");
    return out;
}

inline Json writeAiPlanning(const AiAuthoredPlanning& authored) {
    using namespace ai_data;
    if (authored.definitions.empty() || authored.definitions.size()>1024 ||
        !authored.tickCredits || authored.tickCredits>16777216 ||
        !authored.desiredPeriod || authored.desiredPeriod>65536)
        fail("ai","invalid schedule or definition count");
    auto definitions=authored.definitions;
    std::sort(definitions.begin(),definitions.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    const auto conditionJson=[](AiCondition c) {
        auto row=Json::object();row.set("yes",Json::string(std::to_string(c.yes)));
        row.set("no",Json::string(std::to_string(c.no)));return row;
    };
    auto out=Json::object();out.set("schema",number(1));
    out.set("tickCredits",number(authored.tickCredits));out.set("desiredPeriod",number(authored.desiredPeriod));
    auto rows=Json::array();
    std::uint32_t previous=0;
    for (auto& d:definitions) {
        if (d.id<=previous || !validAiDefinition(d) || d.workBudget>authored.tickCredits)
            fail("ai.definitions","invalid or duplicate definition");
        previous=d.id;
        std::sort(d.actions.begin(),d.actions.end(),[](auto a,auto b){return a.id<b.id;});
        std::sort(d.methods.begin(),d.methods.end(),[](const auto& a,const auto& b){return a.id<b.id;});
        auto row=Json::object();row.set("id",number(d.id));
        row.set("kind",Json::string(d.kind==AiPlannerKind::Goap?"goap":d.kind==AiPlannerKind::Htn?"htn":"tree"));
        row.set("stateBudget",number(static_cast<std::int64_t>(d.stateBudget)));
        row.set("workBudget",number(static_cast<std::int64_t>(d.workBudget)));
        auto actions=Json::array();
        for (const auto& a:d.actions) {
            auto v=Json::object();v.set("id",number(a.id));v.set("cost",number(a.cost));
            v.set("requires",conditionJson(a.requiresFacts));
            v.set("set",Json::string(std::to_string(a.set)));v.set("clear",Json::string(std::to_string(a.clear)));
            actions.push(std::move(v));
        }
        row.set("actions",std::move(actions));
        if (d.kind==AiPlannerKind::Htn) {
            row.set("root",number(d.root));auto methods=Json::array();
            for (const auto& m:d.methods) {
                auto v=Json::object();v.set("id",number(m.id));v.set("task",number(m.task));
                v.set("requires",conditionJson(m.requiresFacts));auto tasks=Json::array();
                for (auto t:m.subtasks) tasks.push(number(t));
                v.set("subtasks",std::move(tasks));methods.push(std::move(v));
            }
            row.set("methods",std::move(methods));
        } else if (d.kind==AiPlannerKind::Tree) {
            auto nodes=Json::array();
            for (const auto& n:d.nodes) {
                auto v=Json::object();
                switch(n.kind) {
                case AiNodeKind::Sequence:case AiNodeKind::Selector: {
                    v.set("kind",Json::string(n.kind==AiNodeKind::Sequence?"sequence":"selector"));
                    auto children=Json::array();
                    for (std::size_t k=n.first;k<std::size_t(n.first)+n.count;++k)
                        children.push(number(d.edges[k]));
                    v.set("children",std::move(children));break;
                }
                case AiNodeKind::Condition:
                    v.set("kind",Json::string("condition"));v.set("condition",conditionJson(n.condition));break;
                case AiNodeKind::Intent:
                    v.set("kind",Json::string("intent"));v.set("action",number(n.intent));break;
                }
                nodes.push(std::move(v));
            }
            row.set("nodes",std::move(nodes));
        }
        rows.push(std::move(row));
    }
    out.set("definitions",std::move(rows));writeAiAuthoredSettings(authored,out);return out;
}

} // namespace nemi::lib
