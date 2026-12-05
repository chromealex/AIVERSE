#pragma once
#include <aiverselib/BehaviorRuntime.h>
#include <aiverselib/BehaviorAdaptive.h>
#include <aiverselib/BehaviorContext.h>
#include <aiverselib/BehaviorCapture.h>
#include <aiverselib/BehaviorPersonality.h>
#include "engine/data/Json.h"
#include <charconv>
#include <initializer_list>
#include <set>
#include <string>
#include <string_view>

namespace aiverse::lib {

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
inline AiAuthoredLivingProfile readAiLivingProfile(const Json& j,const std::string& p) {
    using namespace ai_data;
    keys(j,p,{"id","traits","recoveryPerTick","memory"});
    AiAuthoredLivingProfile out;out.id=field(j,p,"id");
    const auto& traits=array(required(j,p,"traits"),p+".traits",aiTraitCount);
    if(traits.size()!=aiTraitCount)fail(p+".traits","expected six traits");
    for(std::size_t i=0;i<traits.size();++i)
        out.traits[i]=static_cast<std::uint16_t>(u32(traits[i],at(p+".traits",i),0,1000));
    out.recoveryPerTick=static_cast<std::uint16_t>(field(j,p,"recoveryPerTick",0,1000));
    const auto& mem=required(j,p,"memory");keys(mem,p+".memory",{"capacity","decayInterval","decayPerInterval"});
    out.memory.capacity=field(mem,p+".memory","capacity",1,aiEpisodeLimit);
    out.memory.decayInterval=field(mem,p+".memory","decayInterval",1,UINT32_MAX);
    out.memory.decayPerInterval=static_cast<std::uint16_t>(field(mem,p+".memory","decayPerInterval",0,1000));
    if(!validAiLivingProfile(out))fail(p,"invalid profile");
    return out;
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
inline void readAiAuthoredSettings(const Json& j,AiAuthoredPlanning& out) {
    using namespace ai_data;
    if (j.has("sharedBudget")) {
        const auto& v=j["sharedBudget"];const std::string p="ai.sharedBudget";
        keys(v,p,{"planning","environment","influence","director","learned","social","negotiation","motivation","group","prediction","dialogue","story","intelligence","organization","culture","counterfactual","creativity","llmBridge","evolution"});
        AiSharedBudgetConfig c;
        c.tickCredits=out.tickCredits;c.desiredPeriod=out.desiredPeriod;
        for (std::size_t i=0;i<aiChannelNames.size();++i)
            c.caps[i]=(i<aiLegacyChannelCount || v.has(aiChannelNames[i]))?
                field(v,p,aiChannelNames[i],0,131072):0;
        out.sharedBudget=c;
    }
    if (j.has("capture")) {
        const auto& v=j["capture"];const std::string p="ai.capture";
        keys(v,p,{"capacity","labels"});
        AiAuthoredCapture c;
        if (v.has("capacity")) c.capacity=field(v,p,"capacity",1,4096);
        const auto& labels=array(required(v,p,"labels"),p+".labels",32);
        for (std::size_t i=0;i<labels.size();++i) c.labels.push_back(u32(labels[i],at(p+".labels",i)));
        std::sort(c.labels.begin(),c.labels.end());
        out.capture=std::move(c);
    }
    if(j.has("livingProfiles")){
        const auto& rows=array(j["livingProfiles"],"ai.livingProfiles",256);
        for(std::size_t i=0;i<rows.size();++i)out.livingProfiles.push_back(readAiLivingProfile(rows[i],at("ai.livingProfiles",i)));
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

inline AiPlanningDefinition readAiDefinition(const Json& j,const std::string& p) {
    using namespace ai_data;
    keys(j,p,{"id","kind","actions","stateBudget","workBudget","root","methods","nodes"});
    AiPlanningDefinition d;
    d.id=field(j,p,"id");
    const auto kind=string(required(j,p,"kind"),p+".kind");
    if (kind=="goap") d.kind=AiPlannerKind::Goap;
    else if (kind=="htn") d.kind=AiPlannerKind::Htn;
    else if (kind=="tree") d.kind=AiPlannerKind::Tree;
    else fail(p+".kind","unknown planner kind");
    if (j.has("stateBudget")) d.stateBudget=field(j,p,"stateBudget",1,65536);
    if (j.has("workBudget")) d.workBudget=field(j,p,"workBudget",1,65536);
    const auto& actions=array(required(j,p,"actions"),p+".actions",1024);
    for (std::size_t i=0;i<actions.size();++i) {
        const auto q=at(p+".actions",i);const auto& v=actions[i];
        keys(v,q,{"id","cost","requires","set","clear"});
        AiAction a{field(v,q,"id"),field(v,q,"cost"),optionalCondition(v,q,"requires"),0,0};
        if (v.has("set")) a.set=mask(v["set"],q+".set");
        if (v.has("clear")) a.clear=mask(v["clear"],q+".clear");
        if (a.set&a.clear) fail(q,"conflicting action effects");
        d.actions.push_back(a);
    }
    std::sort(d.actions.begin(),d.actions.end(),[](auto a,auto b){return a.id<b.id;});
    if (std::adjacent_find(d.actions.begin(),d.actions.end(),[](auto a,auto b){return a.id==b.id;})!=d.actions.end())
        fail(p+".actions","duplicate action ID");
    if (d.kind==AiPlannerKind::Htn) {
        if (j.has("nodes")) fail(p+".nodes","not valid for HTN");
        d.root=field(j,p,"root");
        const auto& methods=array(required(j,p,"methods"),p+".methods",1024);
        for (std::size_t i=0;i<methods.size();++i) {
            const auto q=at(p+".methods",i);const auto& v=methods[i];
            keys(v,q,{"id","task","requires","subtasks"});
            AiMethod m{field(v,q,"id"),field(v,q,"task"),optionalCondition(v,q,"requires"),{}};
            const auto& tasks=array(required(v,q,"subtasks"),q+".subtasks",64);
            for (std::size_t k=0;k<tasks.size();++k) m.subtasks.push_back(u32(tasks[k],at(q+".subtasks",k)));
            d.methods.push_back(std::move(m));
        }
        std::sort(d.methods.begin(),d.methods.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    } else if (d.kind==AiPlannerKind::Tree) {
        if (j.has("root") || j.has("methods")) fail(p,"HTN fields not valid for tree");
        const auto& nodes=array(required(j,p,"nodes"),p+".nodes",1024);
        for (std::size_t i=0;i<nodes.size();++i) {
            const auto q=at(p+".nodes",i);const auto& v=nodes[i];
            keys(v,q,{"kind","children","condition","action"});
            const auto type=string(required(v,q,"kind"),q+".kind");
            AiNode n{};
            if (type=="sequence" || type=="selector") {
                if (v.has("condition") || v.has("action")) fail(q,"unexpected leaf fields");
                n.kind=type=="sequence"?AiNodeKind::Sequence:AiNodeKind::Selector;
                const auto& children=array(required(v,q,"children"),q+".children",1023);
                if (children.size()>1023-d.edges.size()) fail(q,"too many tree edges");
                n.first=static_cast<std::uint32_t>(d.edges.size());
                n.count=static_cast<std::uint32_t>(children.size());
                for (std::size_t k=0;k<children.size();++k)
                    d.edges.push_back(u32(children[k],at(q+".children",k),0,1023));
            } else if (type=="condition") {
                if (v.has("children") || v.has("action")) fail(q,"unexpected leaf fields");
                n.kind=AiNodeKind::Condition;n.condition=condition(required(v,q,"condition"),q+".condition");
            } else if (type=="intent") {
                if (v.has("children") || v.has("condition")) fail(q,"unexpected leaf fields");
                n.kind=AiNodeKind::Intent;n.intent=field(v,q,"action");
            } else fail(q+".kind","unknown node kind");
            d.nodes.push_back(n);
        }
    } else if (j.has("root") || j.has("methods") || j.has("nodes"))
        fail(p,"graph fields not valid for GOAP");
    if (!validAiDefinition(d)) fail(p,"invalid graph, action reference or budget");
    return d;
}
inline AiAuthoredPlanning readAiPlanning(const Json& j) {
    using namespace ai_data;
    const std::string p="ai";
    keys(j,p,{"schema","tickCredits","desiredPeriod","definitions","sharedBudget","capture","livingProfiles"});version(j,p);
    AiAuthoredPlanning out;
    if (j.has("tickCredits")) out.tickCredits=field(j,p,"tickCredits",1,16777216);
    if (j.has("desiredPeriod")) out.desiredPeriod=field(j,p,"desiredPeriod",1,65536);
    const auto& definitions=array(required(j,p,"definitions"),p+".definitions",1024);
    if (definitions.empty()) fail(p+".definitions","empty definitions");
    for (std::size_t i=0;i<definitions.size();++i) {
        auto d=readAiDefinition(definitions[i],at(p+".definitions",i));
        if (d.workBudget>out.tickCredits) fail(at(p+".definitions",i),"work budget exceeds tick credits");
        out.definitions.push_back(std::move(d));
    }
    std::sort(out.definitions.begin(),out.definitions.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    if (std::adjacent_find(out.definitions.begin(),out.definitions.end(),[](const auto& a,const auto& b){return a.id==b.id;})!=out.definitions.end())
        fail(p+".definitions","duplicate definition ID");
    readAiAuthoredSettings(j,out);
    return out;
}
inline AiFrozenPolicy readAiModel(const Json& j) {
    using namespace ai_data;
    const std::string p="model";
    keys(j,p,{"schema","actions"});version(j,p);
    AiFrozenPolicy out;
    const auto& rows=array(required(j,p,"actions"),p+".actions",32);
    for (std::size_t i=0;i<rows.size();++i) {
        const auto q=at(p+".actions",i);const auto& v=rows[i];
        keys(v,q,{"id","weights"});
        out.actions.push_back({field(v,q,"id"),vector8(required(v,q,"weights"),q+".weights",1000000)});
    }
    std::sort(out.actions.begin(),out.actions.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    if (!validFrozenPolicy(out)) fail(p,"invalid model or duplicate action ID");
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
    const std::string p="dataset";
    if (!validFrozenPolicy(model)) fail(p,"invalid reference model");
    keys(j,p,{"schema","samples"});version(j,p);
    const auto& rows=array(required(j,p,"samples"),p+".samples",4096);
    if (rows.empty()) fail(p+".samples","empty training set");
    std::vector<AiTrainingSample> out;
    for (std::size_t i=0;i<rows.size();++i) {
        const auto q=at(p+".samples",i);const auto& v=rows[i];
        keys(v,q,{"id","features","action"});
        AiTrainingSample sample{mask(required(v,q,"id"),q+".id",1),
            vector8(required(v,q,"features"),q+".features",1000),field(v,q,"action")};
        if (std::none_of(model.actions.begin(),model.actions.end(),[&](const auto& a){return a.id==sample.demonstrated;}))
            fail(q+".action","unknown action label");
        out.push_back(sample);
    }
    std::sort(out.begin(),out.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    if (std::adjacent_find(out.begin(),out.end(),[](const auto& a,const auto& b){return a.id==b.id;})!=out.end())
        fail(p+".samples","duplicate sample ID");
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
    using namespace ai_data;
    const std::string p="director";
    keys(j,p,{"schema","minimum","maximum","target","deadband","slew","restAt","challengeAt","interval","cooldown"});
    version(j,p);AiDirectorConfig out;
    const auto read=[&](const char* key,std::int32_t& v){
        if (j.has(key)) v=integer(j[key],std::int32_t{0},std::int32_t{1000},p+"."+key);
    };
    read("minimum",out.minimum);read("maximum",out.maximum);read("target",out.target);
    read("deadband",out.deadband);read("slew",out.slew);read("restAt",out.restAt);read("challengeAt",out.challengeAt);
    if (j.has("interval")) out.interval=field(j,p,"interval");
    if (j.has("cooldown")) out.cooldown=field(j,p,"cooldown");
    if (!validDirectorConfig(out)) fail(p,"invalid thresholds or interval");
    return out;
}
inline AiQueryConfig readAiQueryConfig(const Json& j) {
    using namespace ai_data;
    const std::string p="environment";
    keys(j,p,{"schema","requiredTags","excludedTags","maxPathCost","maxExposure","pathWeight","exposureWeight","utilityWeight"});
    version(j,p);AiQueryConfig out;
    if (j.has("requiredTags")) out.requiredTags=mask(j["requiredTags"],p+".requiredTags");
    if (j.has("excludedTags")) out.excludedTags=mask(j["excludedTags"],p+".excludedTags");
    const auto read=[&](const char* key,std::int32_t& v){
        if (j.has(key)) v=integer(j[key],std::int32_t{0},std::int32_t{1000000},p+"."+key);
    };
    read("maxPathCost",out.maxPathCost);read("maxExposure",out.maxExposure);
    read("pathWeight",out.pathWeight);read("exposureWeight",out.exposureWeight);read("utilityWeight",out.utilityWeight);
    if (rankEnvironment({},out,1,1).status!=AiQueryStatus::Complete) fail(p,"invalid query policy");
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

} // namespace aiverse::lib
