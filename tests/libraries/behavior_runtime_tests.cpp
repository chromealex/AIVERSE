#include <aiverselib/BehaviorRuntime.h>
#include <array>
#include <cstdlib>
#include <iostream>

using namespace aiverse::lib;
static void check(bool value){if(!value)std::abort();}
int main(){
    const std::vector<AiAction> actions{{1,1,{},1,0},{2,2,{1,0},2,0}};
    AiPlanningDefinition goap{1,actions,32,128};
    check(validAiDefinition(goap));
    auto d=evaluateAiDefinition(goap,0,{2,0},{});
    check(d.status==AiPlanStatus::Found && d.action==1 && d.cost==3);
    const std::array<AiFeedback,1> active{{{1,AiActionFeedback::Active}}};
    d=evaluateAiDefinition(goap,0,{2,0},active);
    check(d.status==AiPlanStatus::Found && d.waiting && !d.action && !d.cost);
    AiPlanningDefinition htn{2,actions,32,128};
    htn.kind=AiPlannerKind::Htn;htn.root=100;htn.methods={{1,100,{}, {1,2}}};
    check(validAiDefinition(htn));
    d=evaluateAiDefinition(htn,0,{},{});
    check(d.status==AiPlanStatus::Found && d.action==1 && d.cost==3);
    htn.methods[0].subtasks={99};
    check(!validAiDefinition(htn));
    AiPlanningDefinition tree{3,actions,32,128};
    tree.kind=AiPlannerKind::Tree;
    tree.nodes={{AiNodeKind::Sequence,0,2,0,{}},
        {AiNodeKind::Intent,0,0,1,{}},{AiNodeKind::Intent,0,0,2,{}}};
    tree.edges={1,2};
    check(validAiDefinition(tree));
    d=evaluateAiDefinition(tree,0,{},{});
    check(d.action==1 && d.cost==1);
    d=evaluateAiDefinition(tree,0,{},active);
    check(d.waiting && !d.action);
    const std::array<AiFeedback,1> completed{{{1,AiActionFeedback::Success}}};
    d=evaluateAiDefinition(tree,1,{},completed);
    check(d.action==2 && d.cost==2);
    check(evaluateAiDefinition(tree,0,{},completed).status==AiPlanStatus::Unreachable);
    const std::array<AiFeedback,2> bad{{{2,AiActionFeedback::Ready},{1,AiActionFeedback::Ready}}};
    check(evaluateAiDefinition(tree,0,{},bad).status==AiPlanStatus::Invalid);
    tree.nodes[1].intent=99;
    check(!validAiDefinition(tree));

    AiVisitCursor cursor;
    const std::array<std::uint64_t,5> agents{0,3,7,9,12};
    auto visits=scheduleAiVisits(agents,cursor,20,10);
    check(visits.valid && visits.reservedCredits==20 && visits.ids==std::vector<std::uint64_t>{0,3});
    auto snapshot=cursor;
    const std::array<std::uint64_t,5> changed{0,2,7,9,12};
    visits=scheduleAiVisits(changed,cursor,20,10);
    check(visits.ids==std::vector<std::uint64_t>{7,9});
    auto replay=snapshot;
    check(scheduleAiVisits(changed,replay,20,10).ids==visits.ids);
    visits=scheduleAiVisits(changed,cursor,20,10);
    check(visits.ids==std::vector<std::uint64_t>{12,0});
    check(!scheduleAiVisits(changed,cursor,9,10).valid && cursor.last==0);
    const std::array<std::uint64_t,2> duplicates{1,1};
    check(!scheduleAiVisits(duplicates,cursor,20,10).valid);
    AiVisitCursor slow;
    check(scheduleAiVisits(agents,slow,100,10,5).ids.size()==1);

    AiDispatchStamp stamp;
    unsigned calls=0;
    const auto commit=[&](auto action){++calls;return action==1;};
    using R=AiDispatchStatus;
    check(dispatchAiToken(stamp,{1,1,1,0},1,1,0,commit)==R::Accepted);
    check(dispatchAiToken(stamp,{1,1,1,0},1,1,0,commit)==R::Duplicate);
    check(dispatchAiToken(stamp,{2,1,1,0},2,1,0,commit)==R::Duplicate);
    check(dispatchAiToken(stamp,{2,1,1,1},2,1,2,commit)==R::Stale);
    check(dispatchAiToken(stamp,{2,1,1,2},3,1,2,commit)==R::Stale);
    check(dispatchAiToken(stamp,{2,1,1,2},2,2,2,commit)==R::Stale);
    check(dispatchAiToken(stamp,{2,1,2,2},2,1,2,commit)==R::Refused);
    check(dispatchAiToken(stamp,{3,1,1,2},3,1,2,commit)==R::Duplicate);
    check(dispatchAiToken(stamp,{3,1,1,3},3,1,3,commit)==R::Accepted);
    check(calls==3);
    std::cout<<"unified AI runtime policies passed\n";
}
