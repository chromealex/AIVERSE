#pragma once
#include "engine/mechanics/Namespace.h"
// Boards on each other (engine/fledge/Tactics.h) and plans of moves over them: steps that can be taken back one by one until the plan is
// committed. Record kind 216 (TacticsPlan).
#include "engine/fledge/Tactics.h"
#include "engine/mechanics/PolicyCommon.h"
namespace nemi::lib::mechanics {
// ---- Move planning with undo.
struct TacticsPlan {int64_t unit=0;LevelCoord start{};std::vector<LevelCoord> steps;std::vector<int32_t> costs;int32_t budget=0;bool committed=false;};
inline int32_t planSpent(const TacticsPlan& p){int32_t s=0;for(auto c:p.costs)s+=c;return s;}
inline LevelCoord planEnd(const TacticsPlan& p){return p.steps.empty()?p.start:p.steps.back();}
template<class Occupied> bool planStep(const LevelBoard& b,TacticsPlan& p,LevelCoord target,Occupied&& occupied){
    if(p.committed)return false;auto r=levelReachable(b,planEnd(p),p.budget-planSpent(p),occupied);if(!r||!r->cost.contains(target)||target==planEnd(p))return false;
    p.steps.push_back(target);p.costs.push_back(r->cost.at(target));return true;}
inline bool planUndo(TacticsPlan& p){if(p.committed||p.steps.empty())return false;p.steps.pop_back();p.costs.pop_back();return true;}
inline void planCancel(TacticsPlan& p){if(!p.committed){p.steps.clear();p.costs.clear();}}
inline std::optional<LevelCoord> planCommit(TacticsPlan& p){if(p.committed||p.steps.empty())return std::nullopt;p.committed=true;return planEnd(p);}
inline void io(Archive& a,LevelCoord& c){a(c.level,c.index);}
inline void io(Archive& a,TacticsPlan& p){a(p.unit,p.start,p.steps,p.costs,p.budget,p.committed);}
inline uint16_t stateKind(const TacticsPlan&){return 216;}
inline bool valid(const TacticsPlan& p){return p.steps.size()==p.costs.size()&&p.budget>=0&&planSpent(p)<=p.budget;}
}
