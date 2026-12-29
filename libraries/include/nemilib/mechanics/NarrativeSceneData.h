#pragma once
#include "engine/mechanics/Namespace.h"
// JSON for narrative scenes (narrative-graphs 0.2.0). Localization keys only; integer IDs; strict: unknown keys,
// wrong types, duplicate IDs, unknown characters/facts/flags/chapters/nodes/consequences, broken edges and lines
// that cannot reach an ending throw JsonError("narrative.<path>: reason"). JSON paths use array indexes
// (nodes[0].choices[1]); definition checks after parsing use IDs (nodes[id=4].choices[id=2]).
// The legacy story format (examples/libraries/mechanics/story.json: nodes with {key,minimum,maximum} conditions and
// {key,value,add} changes) is accepted unchanged: without a "facts" section every referenced key becomes a
// persistent int fact over the full int64 range starting at 0, and without "scenes" scene 1 enters the first node.
#include "NarrativeScenes.h"
#include "engine/data/fledge/RuleRows.h"
#include <limits>
namespace nemi::lib::mechanics {
namespace scene_rows {
using fledge::RuleRows;
// Any number is a value here, so they are taken with next().
inline void condition(RuleRows& in,SceneCondition& c){
    in(c.kind,c.op);c.subject=in.next();c.character=in.next();c.value=in.next();c.value2=in.next();in(c.meter);
    in.list(c.children,[&](SceneCondition& x){condition(in,x);});
}
inline void conditions(RuleRows& in,std::vector<SceneCondition>& to){in.list(to,[&](SceneCondition& c){condition(in,c);});}
inline void effects(RuleRows& in,std::vector<SceneEffect>& to){
    in.each([&]{
        SceneEffect e;in(e.kind);e.subject=in.next();e.character=in.next();e.value=in.next();in(e.meter,e.delay,e.byScene,e.characters);to.push_back(std::move(e));
    });
}
inline void cues(RuleRows& in,std::vector<SceneCue>& to){in.list(to,[&](SceneCue& c){in(c.id,c.delay);});}
}
inline NarrativeWorld readNarrativeWorld(const Json& j,const NarrativeConfig& defaults={}){
    using namespace scene_rows;
    const int64_t usual[]={defaults.meter.minimum,defaults.meter.maximum,defaults.meter.initial};
    RuleRows in(j,fledge::RuleFile::NarrativeWorld,{},usual);NarrativeWorld w;
    auto put=[](auto& map,auto value){const auto id=value.id;map.emplace(id,std::move(value));};
    in.each([&]{
        SceneFactDef f;in(f.id,f.type);f.minimum=in.next();f.maximum=in.next();f.initial=in.next();in(f.persistent);in.list(f.values,[&](auto& x){in(x);});put(w.facts,std::move(f));
    });
    in.each([&]{SceneCharacter c;in(c.id,c.nameKey);for(auto& m:c.meters){m.minimum=in.next();m.maximum=in.next();m.initial=in.next();}put(w.characters,std::move(c));});
    in.each([&]{SceneFlagDef f;in(f.id,f.persistent);put(w.flags,f);});
    in.each([&]{SceneChapter c;in(c.id,c.act,c.titleKey);put(w.chapters,std::move(c));});
    in(w.initialChapter);int64_t first=0;
    in.each([&]{
        SceneNode n;in(n.id,n.textKey,n.speaker,n.participants);cues(in,n.cues);effects(in,n.onEnter);in(n.autoTicks,n.linear);
        if(n.linear)in(n.next);
        else in.list(n.choices,[&](SceneChoice& c){in(c.id,c.textKey,c.next,c.once);conditions(in,c.conditions);effects(in,c.effects);effects(in,c.effects);cues(in,c.cues);});
        if(!first)first=n.id;
        put(w.nodes,std::move(n));
    });
    in.each([&]{NarrativeSceneDef s;in(s.id,s.entry);s.chapter=in.next();in(s.titleKey);put(w.scenes,std::move(s));});
    if(!j.has("scenes")&&first)w.scenes.emplace(1,NarrativeSceneDef{1,first,0,{}});
    in.each([&]{SceneConsequence c;in(c.id);conditions(in,c.conditions);effects(in,c.effects);cues(in,c.cues);put(w.consequences,std::move(c));});
    in.each([&]{
        SceneBark b;in(b.id,b.trigger);b.speaker=in.next();in(b.textKey);b.priority=in.next();in(b.cooldown,b.once);conditions(in,b.conditions);cues(in,b.cues);put(w.barks,std::move(b));
    });
    in.each([&]{ // facts of the older form: known from their use, any number, kept
        SceneFactDef f;in(f.id);f.minimum=std::numeric_limits<int64_t>::min();f.maximum=std::numeric_limits<int64_t>::max();f.persistent=true;put(w.facts,std::move(f));
    });
    if(auto e=narrativeWorldError(w);!e.empty())throw JsonError("narrative."+e);
    return w;
}
}
