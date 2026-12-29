#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/toolkit/Tags.h"
#include <map>
#include <optional>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
struct FactChange {int64_t key=0,value=0;bool add=false;};
struct StoryChoice {int64_t id=0,next=0;std::string textKey;std::vector<systems::Condition> conditions;std::vector<FactChange> changes;};
struct StoryNode {int64_t id=0;std::string textKey;std::vector<StoryChoice> choices;};
using Story=std::map<int64_t,StoryNode>;
struct StoryState {int64_t node=0;std::map<int64_t,int64_t> facts,visits;uint64_t lastCommand=0;bool complete=false;};
// The rules are in Fledge (engine/fledge/small_stories.fdg).
bool valid(const Story& graph);
std::optional<StoryState> beginStory(const Story& graph,int64_t node,std::map<int64_t,int64_t> facts={});
inline bool choiceAllowed(const StoryChoice& choice,const StoryState& s){
    return systems::conditions(std::span<const systems::Condition>(choice.conditions),[&](int64_t key)->std::optional<int64_t>{auto it=s.facts.find(key);if(it==s.facts.end())return {};return it->second;});
}
std::vector<int64_t> storyChoices(const Story& graph,const StoryState& s);
bool chooseStory(const Story& graph,StoryState& state,int64_t id,uint64_t command);
// textKey/choice.textKey are localization keys. Camera/animation/dialogue UI consume the committed node;
// this graph does not perform scene transitions or issue economy rewards by itself.
}
