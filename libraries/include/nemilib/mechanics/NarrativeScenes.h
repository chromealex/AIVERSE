#pragma once
#include "engine/mechanics/Namespace.h"
// Narrative and social scenes (narrative-graphs 0.2.0): typed facts (int/bool/enum) with persistent world-state
// facts, per-character relationship meters (affinity/trust/fear) with bounds, per-character knowledge sets, one-shot
// flags, chapter/act state, AND/OR/NOT conditions, deferred consequences (N ticks or N scenes later), speakers and
// participants per line, cinematic cue requests, ambient barks (priority + cooldowns + conditions) and visual-novel
// helpers (backlog, read-line detection, skip-read, auto-advance in ticks). Integer-only, deterministic (ascending IDs),
// one stepNarrative per authoritative tick with strictly increasing ticks; commands are deduplicated by ID.
// The rules are in engine/fledge/story_scenes.fdg.
// All text is localization keys. The policy returns events, cue requests and bark lines; UI, audio, cameras,
// animation and rewards belong to their owners. Legacy Story/StoryState (Narrative.h) stay unchanged.
#include "NarrativeCues.h"
#include "engine/mechanics/fledge/Stories.h"
#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kSceneMaxNodes=10000,kSceneMaxChoices=128,kSceneMaxFacts=10000,kSceneMaxCharacters=1024,kSceneMaxList=256,
    kNarrativeSceneMaxCues=32,kSceneMaxParticipants=32,kSceneMaxBarks=4096,kSceneMaxTerms=256,kSceneMaxDepth=16,kSceneMaxEnumValues=256,
    kNarrativeMaxScenes=1024,kSceneMaxChapters=1024,kSceneMaxFlags=10000,kSceneMaxConsequences=4096,kSceneMaxBacklog=10000,
    kSceneMaxPending=65536,kSceneMaxCommands=256,kSceneMaxBarkRequests=4096;
inline constexpr int64_t kSceneMeterLimit=1000000000,kScenePriorityLimit=1000000;
inline constexpr uint32_t kSceneMaxTicks=10000000,kSceneMaxSkipLines=64;

enum class SceneFactType:uint8_t {Int,Bool,Enum};
enum class SocialMeter:uint8_t {Affinity,Trust,Fear};
inline constexpr std::size_t kSocialMeterCount=3;
enum class SceneCompare:uint8_t {Eq,Ne,Lt,Le,Gt,Ge,Between};
// All/Any/Not compose `children`; leaves read one value. Chose: subject = node, value = choice taken earlier.
enum class SceneConditionKind:uint8_t {All,Any,Not,Fact,Meter,Knows,Flag,Visited,Chapter,Act,Chose};
struct SceneCondition {
    SceneConditionKind kind=SceneConditionKind::All;SceneCompare op=SceneCompare::Eq;
    int64_t subject=0,character=0,value=0,value2=0;SocialMeter meter=SocialMeter::Affinity;std::vector<SceneCondition> children;
};
// Schedule: subject = consequence, delay ticks (or scenes with byScene). Reveal/Forget: subject = fact, characters
// = knowers (0 = player). Meter effects clamp to the character's bounds; AddFact clamps to the int fact's bounds.
enum class SceneEffectKind:uint8_t {SetFact,AddFact,SetMeter,AddMeter,Reveal,Forget,SetFlag,SetChapter,Schedule,Cancel};
struct SceneEffect {
    SceneEffectKind kind=SceneEffectKind::SetFact;int64_t subject=0,character=0,value=0;SocialMeter meter=SocialMeter::Affinity;
    std::vector<int64_t> characters;uint32_t delay=0;bool byScene=false;
};
struct SceneCue {int64_t id=0;uint32_t delay=0;};

// ---- Immutable definitions (NarrativeSceneData.h reads them from JSON).
struct SceneFactDef {int64_t id=0;SceneFactType type=SceneFactType::Int;int64_t minimum=0,maximum=0,initial=0;bool persistent=false;std::vector<std::string> values;};
struct MeterRange {int64_t minimum=-100,maximum=100,initial=0;};
struct SceneCharacter {int64_t id=0;std::string nameKey;std::array<MeterRange,kSocialMeterCount> meters{};};
struct SceneFlagDef {int64_t id=0;bool persistent=true;};
struct SceneChapter {int64_t id=0,act=1;std::string titleKey;};
struct NarrativeSceneDef {int64_t id=0,entry=0,chapter=0;std::string titleKey;};
struct SceneChoice {int64_t id=0,next=0;std::string textKey;bool once=false;std::vector<SceneCondition> conditions{};std::vector<SceneEffect> effects{};std::vector<SceneCue> cues{};};
// linear: a line without choices that continues to `next` (0 ends the scene) on Advance, auto-advance or skip.
struct SceneNode {
    int64_t id=0,speaker=0,next=0;std::string textKey;bool linear=false;uint32_t autoTicks=0; // 0 = config default
    std::vector<int64_t> participants;std::vector<SceneCue> cues;std::vector<SceneEffect> onEnter;std::vector<SceneChoice> choices;
};
struct SceneConsequence {int64_t id=0;std::vector<SceneCondition> conditions;std::vector<SceneEffect> effects;std::vector<SceneCue> cues;};
struct SceneBark {int64_t id=0,trigger=0,speaker=0,priority=0,cooldown=-1;std::string textKey;bool once=false;std::vector<SceneCondition> conditions;std::vector<SceneCue> cues;}; // cooldown -1 = config default
struct NarrativeWorld {
    int64_t initialChapter=0;std::map<int64_t,SceneFactDef> facts;std::map<int64_t,SceneCharacter> characters;std::map<int64_t,SceneFlagDef> flags;
    std::map<int64_t,SceneChapter> chapters;std::map<int64_t,NarrativeSceneDef> scenes;std::map<int64_t,SceneNode> nodes;
    std::map<int64_t,SceneConsequence> consequences;std::map<int64_t,SceneBark> barks;
};
struct NarrativeConfig {
    uint32_t autoAdvanceTicks=180,skipLinesPerTick=4,backlogLimit=200,barkCooldownTicks=600,speakerCooldownTicks=120,maxPending=1024,maxBarkRequests=64;
    MeterRange meter{}; // default bounds for characters that do not declare a meter
};

// ---- Dynamic state (NarrativeScenePersistence.h saves it as record kind 64).
struct PendingConsequence {int64_t consequence=0;bool byScene=false;int64_t due=0;uint64_t seq=0;int64_t source=0;}; // due: tick or scene count
struct BacklogEntry {int64_t node=0,speaker=0,choice=0;uint32_t tick=0;int64_t scene=0;};
struct BarkMemory {std::map<int64_t,uint32_t> lastBark,lastSpeaker;std::map<int64_t,int64_t> counts;};
using SceneKey=std::pair<int64_t,int64_t>;
struct NarrativeState {
    int64_t scene=0,node=0,chapter=0,scenesStarted=0;
    std::map<int64_t,int64_t> facts;std::map<SceneKey,int64_t> meters;          // (character, meter) -> value
    std::map<SceneKey,uint32_t> knowledge;                                       // (knower, fact) -> tick learned
    std::map<int64_t,uint32_t> flags;std::map<SceneKey,uint32_t> taken;          // flag -> tick; (node, choice) -> tick
    std::map<int64_t,int64_t> visits,read;                                       // node -> times entered (read survives scenes)
    std::vector<PendingConsequence> pending;std::vector<BacklogEntry> backlog;BarkMemory barks;
    uint64_t nextSeq=1,nextCue=1,lastCommand=0;uint32_t lastTick=0,lineStart=0;
    bool initialized=false,inScene=false,lineWasRead=false,autoMode=false,skipMode=false;
};

enum class NarrativeCommandKind:uint8_t {StartScene,Advance,Choose,SetAuto,SetSkip};
struct NarrativeCommand {uint64_t id=0;NarrativeCommandKind kind=NarrativeCommandKind::Advance;int64_t value=0;}; // scene / choice / 0-1
struct BarkRequest {int64_t id=0,trigger=0;std::vector<int64_t> speakers;}; // empty speakers = any
struct NarrativeInput {std::vector<NarrativeCommand> commands;std::vector<BarkRequest> barks;};
enum class NarrativeEventKind:uint8_t {
    SceneStarted,LineShown,ChoiceTaken,SceneEnded,FactChanged,MeterChanged,Revealed,Forgotten,FlagSet,ChapterChanged,
    ConsequenceScheduled,ConsequenceCancelled,ConsequenceFired,ConsequenceSkipped,ConsequenceDropped,BarkSpoken,BarkNone,
    AutoAdvanced,SkipStopped,ModeChanged,CommandRejected
};
// LineShown: subject node, character speaker, value scene, extra 1 when read before. MeterChanged: subject character,
// character meter index, value new, extra old. FactChanged/ChapterChanged: value new, extra old. CommandRejected:
// subject command id, value kind, extra 1 for a duplicate/old id. AutoAdvanced: extra 1 when by skip.
struct NarrativeEvent {NarrativeEventKind kind=NarrativeEventKind::LineShown;int64_t subject=0,character=0,value=0,extra=0;};
struct BarkLine {int64_t request=0,bark=0,speaker=0;std::string textKey;};
struct NarrativeReport {std::vector<NarrativeEvent> events;std::vector<CueRequest> cues;std::vector<BarkLine> barks;};

// ---- Definitions and state as rows of numbers for story_scenes.fdg, which says what stands where.
namespace scene_detail {
using fledge::StoryRow;
inline fledge::StoryLimits limits(const NarrativeConfig& c){
    return {c.autoAdvanceTicks,c.skipLinesPerTick,c.backlogLimit,c.barkCooldownTicks,c.speakerCooldownTicks,c.maxPending,c.maxBarkRequests,c.meter.minimum,c.meter.maximum,c.meter.initial};
}
inline void put(StoryRow& n,const SceneCondition& c){
    const auto from=n.size();n.insert(n.end(),{int64_t(c.kind),int64_t(c.op),c.subject,c.character,c.value,c.value2,int64_t(c.meter),0,int64_t(c.children.size())});
    for(const auto& x:c.children)put(n,x);
    n[from+7]=int64_t(n.size()-from);
}
inline int64_t list(StoryRow& n,const std::vector<SceneCondition>& all){const auto at=int64_t(n.size());n.push_back(int64_t(all.size()));for(const auto& c:all)put(n,c);return at;}
inline int64_t list(StoryRow& n,const std::vector<SceneCue>& all){const auto at=int64_t(n.size());n.push_back(int64_t(all.size()));for(const auto& c:all)n.insert(n.end(),{c.id,c.delay});return at;}
inline int64_t list(StoryRow& n,const std::vector<int64_t>& all){const auto at=int64_t(n.size());n.push_back(int64_t(all.size()));n.insert(n.end(),all.begin(),all.end());return at;}
inline int64_t list(StoryRow& n,const std::vector<SceneEffect>& all){
    const auto at=int64_t(n.size());n.push_back(int64_t(all.size()));
    for(const auto& e:all){n.insert(n.end(),{int64_t(e.kind),e.subject,e.character,e.value,int64_t(e.meter),e.delay,e.byScene});(void)list(n,e.characters);}
    return at;
}
inline int64_t list(StoryRow& n,const std::vector<SceneChoice>& all){
    const auto at=int64_t(n.size());n.push_back(int64_t(all.size()));n.resize(n.size()+7*all.size());auto to=std::size_t(at)+1;
    for(const auto& c:all){
        const int64_t row[]={c.id,c.next,!c.textKey.empty(),c.once,list(n,c.conditions),list(n,c.effects),list(n,c.cues)};
        for(auto v:row)n[to++]=v;
    }return at;
}
inline StoryRow story(const NarrativeWorld& w){
    StoryRow n(25);n[0]=w.initialChapter;std::size_t head=1;
    // `lists` puts what belongs to a record before it and gives the record.
    const auto all=[&](const auto& map,auto&& record){
        const auto ids=n.size(),places=ids+map.size();n.resize(places+map.size());n[head++]=int64_t(map.size());n[head++]=int64_t(ids);n[head++]=int64_t(places);std::size_t i=0;
        for(const auto& [id,x]:map){const auto row=record(x);n[ids+i]=id;n[places+i++]=int64_t(n.size());n.insert(n.end(),row.begin(),row.end());}
    };
    all(w.facts,[](const SceneFactDef& f){
        StoryRow row{f.id,int64_t(f.type),f.minimum,f.maximum,f.initial,f.persistent,int64_t(f.values.size())};
        for(const auto& s:f.values){row.push_back(int64_t(s.size()));for(std::size_t i=0;i<s.size();++i){if(i%8==0)row.push_back(0);row.back()|=int64_t(uint64_t(uint8_t(s[i]))<<(8*(i%8)));}}
        return row;
    });
    all(w.characters,[](const SceneCharacter& c){std::array<int64_t,11> row{c.id,!c.nameKey.empty()};auto* to=&row[2];for(const auto& m:c.meters){*to++=m.minimum;*to++=m.maximum;*to++=m.initial;}return row;});
    all(w.flags,[](const SceneFlagDef& f){return std::array<int64_t,2>{f.id,f.persistent};});
    all(w.chapters,[](const SceneChapter& c){return std::array<int64_t,3>{c.id,c.act,!c.titleKey.empty()};});
    all(w.scenes,[](const NarrativeSceneDef& s){return std::array<int64_t,3>{s.id,s.entry,s.chapter};});
    all(w.nodes,[&](const SceneNode& x){
        return std::array<int64_t,10>{x.id,x.speaker,x.next,!x.textKey.empty(),x.linear,x.autoTicks,list(n,x.participants),list(n,x.cues),list(n,x.onEnter),list(n,x.choices)};
    });
    all(w.consequences,[&](const SceneConsequence& c){return std::array<int64_t,4>{c.id,list(n,c.conditions),list(n,c.effects),list(n,c.cues)};});
    all(w.barks,[&](const SceneBark& b){return std::array<int64_t,9>{b.id,b.trigger,b.speaker,b.priority,b.cooldown,!b.textKey.empty(),b.once,list(n,b.conditions),list(n,b.cues)};});
    return n;
}
template<class K> std::pair<int64_t,int64_t> keyOf(const K& k){if constexpr(std::is_same_v<K,SceneKey>)return k;else return {k,0};}
// The maps of a state in the order of the rows.
template<class S,class F> void tables(S& s,F&& f){f(s.facts);f(s.meters);f(s.knowledge);f(s.flags);f(s.taken);f(s.visits);f(s.read);f(s.barks.lastBark);f(s.barks.lastSpeaker);f(s.barks.counts);}
inline StoryRow row(const NarrativeState& s){
    StoryRow n{s.scene,s.node,s.chapter,s.scenesStarted,int64_t(s.nextSeq),int64_t(s.nextCue),int64_t(s.lastCommand),s.lastTick,s.lineStart,s.initialized,s.inScene,s.lineWasRead,s.autoMode,s.skipMode};
    tables(s,[&](const auto& map){
        n.push_back(int64_t(map.size()));auto at=n.size();n.resize(at+3*map.size());
        for(const auto& [k,v]:map){const auto [a,b]=keyOf(k);n[at]=a;n[at+map.size()]=b;n[at+++2*map.size()]=int64_t(v);}
    });
    n.push_back(int64_t(s.pending.size()));for(const auto& p:s.pending)n.insert(n.end(),{p.consequence,p.byScene,p.due,int64_t(p.seq),p.source});
    n.push_back(int64_t(s.backlog.size()));for(const auto& b:s.backlog)n.insert(n.end(),{b.node,b.speaker,b.choice,b.tick,b.scene});
    return n;
}
// The state at the beginning of the row; `at` then stands behind it.
inline NarrativeState state(const StoryRow& n,std::size_t& at){
    NarrativeState s;s.scene=n[0];s.node=n[1];s.chapter=n[2];s.scenesStarted=n[3];s.nextSeq=uint64_t(n[4]);s.nextCue=uint64_t(n[5]);s.lastCommand=uint64_t(n[6]);
    s.lastTick=uint32_t(n[7]);s.lineStart=uint32_t(n[8]);s.initialized=n[9];s.inScene=n[10];s.lineWasRead=n[11];s.autoMode=n[12];s.skipMode=n[13];at=14;
    tables(s,[&](auto& map){
        const auto size=std::size_t(n[at++]);using Map=std::remove_reference_t<decltype(map)>;
        for(std::size_t i=0;i<size;++i,++at){
            const auto v=typename Map::mapped_type(n[at+2*size]);
            if constexpr(std::is_same_v<typename Map::key_type,SceneKey>)map.emplace_hint(map.end(),SceneKey{n[at],n[at+size]},v);else map.emplace_hint(map.end(),n[at],v);
        }at+=2*size;
    });
    s.pending.resize(std::size_t(n[at++]));for(auto& p:s.pending){p={n[at],n[at+1]!=0,n[at+2],uint64_t(n[at+3]),n[at+4]};at+=5;}
    s.backlog.resize(std::size_t(n[at++]));for(auto& b:s.backlog){b={n[at],n[at+1],n[at+2],uint32_t(n[at+3]),n[at+4]};at+=5;}
    return s;
}
}
// ---- Validation. Empty string when valid, otherwise "path: reason" with definition IDs as [id=N].
inline std::string narrativeConfigError(const NarrativeConfig& c){return fledge::storyLimitsFault(scene_detail::limits(c));}
inline bool valid(const NarrativeConfig& c){return narrativeConfigError(c).empty();}
inline std::string narrativeWorldError(const NarrativeWorld& w){return fledge::storyFault(scene_detail::story(w));}
inline bool valid(const NarrativeWorld& w){return narrativeWorldError(w).empty();}

// ---- Queries.
inline int64_t socialMeter(const NarrativeState& s,int64_t character,SocialMeter m){auto it=s.meters.find({character,int64_t(m)});return it==s.meters.end()?0:it->second;}
inline bool knows(const NarrativeState& s,int64_t character,int64_t fact){return s.knowledge.contains({character,fact});}
inline bool sceneConditions(const NarrativeWorld& w,const NarrativeState& s,const std::vector<SceneCondition>& list){
    if(list.empty())return true;
    auto n=scene_detail::story(w);const auto at=scene_detail::list(n,list);
    return fledge::storyHolds(n,scene_detail::row(s),int32_t(at));
}
inline bool sceneCondition(const NarrativeWorld& w,const NarrativeState& s,const SceneCondition& c){return sceneConditions(w,s,std::vector<SceneCondition>{c});}
inline bool sceneChoiceAllowed(const NarrativeWorld& w,const NarrativeState& s,const SceneChoice& c){
    return !(c.once&&s.taken.contains({s.node,c.id}))&&sceneConditions(w,s,c.conditions);
}
// Available choice IDs of the current line, ascending; empty for a linear line or outside a scene.
inline std::vector<int64_t> sceneChoices(const NarrativeWorld& w,const NarrativeState& s){
    if(!s.inScene)return {};
    return fledge::storyChoices(scene_detail::story(w),scene_detail::row(s));
}
inline bool lineRead(const NarrativeState& s,int64_t node){auto it=s.read.find(node);return it!=s.read.end()&&it->second>0;}
// Skip-read: the current line is linear and was already read before this visit.
inline bool canSkipLine(const NarrativeWorld& w,const NarrativeState& s){auto n=w.nodes.find(s.node);return s.inScene&&n!=w.nodes.end()&&n->second.linear&&s.lineWasRead;}
// Tick at which auto mode advances the current line (nullopt for choices / outside scenes).
inline std::optional<uint32_t> autoAdvanceTick(const NarrativeWorld& w,const NarrativeConfig& c,const NarrativeState& s){
    auto n=w.nodes.find(s.node);if(!s.inScene||n==w.nodes.end()||!n->second.linear)return {};
    const auto at=fledge::storyGoesOn(s.lineStart,n->second.autoTicks,c.autoAdvanceTicks);
    return at<0?std::optional<uint32_t>{}:std::optional<uint32_t>(uint32_t(at));
}

// Fresh state: every fact at its initial value (overrides must be in domain), every meter at its initial value.
inline std::optional<NarrativeState> beginNarrative(const NarrativeWorld& w,const NarrativeConfig& c,const std::map<int64_t,int64_t>& overrides={}){
    fledge::StoryRow others;for(auto [id,v]:overrides)others.insert(others.end(),{id,v});
    const auto n=fledge::beginStory(scene_detail::story(w),scene_detail::limits(c),others);std::size_t at=0;
    return n.empty()?std::optional<NarrativeState>{}:scene_detail::state(n,at);
}

// One authoritative tick: due tick consequences, commands by ascending ID (each atomic; old/duplicate IDs and
// invalid commands are rejected with CommandRejected and change nothing), skip-read / auto-advance, then barks.
// Returns nullopt and leaves `state` untouched for a repeated/backwards tick, invalid config/input or a state
// that does not belong to `world` (validate the world once with narrativeWorldError / readNarrativeWorld).
inline std::optional<NarrativeReport> stepNarrative(const NarrativeWorld& w,const NarrativeConfig& c,NarrativeState& state,uint32_t tick,const NarrativeInput& input={}){
    if(input.commands.size()>kSceneMaxCommands||input.barks.size()>c.maxBarkRequests)return {};
    std::vector<fledge::StoryCommand> orders;for(const auto& o:input.commands)orders.push_back({o.id,int64_t(o.kind),o.value});
    fledge::StoryRow requests;for(const auto& b:input.barks){requests.insert(requests.end(),{b.id,b.trigger});(void)scene_detail::list(requests,b.speakers);}
    const auto n=fledge::stepStory(scene_detail::story(w),scene_detail::limits(c),scene_detail::row(state),tick,orders,requests);
    if(n.empty())return {};
    std::size_t at=0;state=scene_detail::state(n,at);NarrativeReport r;
    r.events.resize(std::size_t(n[at++]));for(auto& e:r.events){e={NarrativeEventKind(n[at]),n[at+1],n[at+2],n[at+3],n[at+4]};at+=5;}
    r.cues.resize(std::size_t(n[at++]));
    for(auto& q:r.cues){q={uint64_t(n[at]),n[at+1],n[at+2],n[at+3],n[at+4],n[at+5],n[at+6],n[at+7],uint32_t(n[at+8]),uint32_t(n[at+9]),CueSource(n[at+10])};at+=11;}
    r.barks.resize(std::size_t(n[at++]));for(auto& b:r.barks){b={n[at],n[at+1],n[at+2],w.barks.at(n[at+1]).textKey};at+=3;}
    return r;
}

// Structural + definition binding check for a restored state (call after mechanics::load). Empty when it fits.
inline std::string narrativeStateError(const NarrativeWorld& w,const NarrativeConfig& c,const NarrativeState& s){
    return fledge::storyStateFault(scene_detail::story(w),scene_detail::limits(c),scene_detail::row(s));
}
}
