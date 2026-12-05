#include <aiverselib/BehaviorPlanning.h>
#include <aiverselib/BehaviorHtn.h>
#include <array>
#include <cstdlib>
#include <iostream>

using namespace aiverse::lib;
static void check(bool ok) {
    if (!ok) std::abort();
}
int main() {
    constexpr AiFacts key=1, door=2, goal=4;
    const std::array<AiAction,4> actions{{
        {4,10,{},goal,0},
        {3,1,{door,0},goal,0},
        {2,1,{key,0},door,key},
        {1,1,{},key,0}
    }};
    const auto plan=planActions(0,{goal,0},actions,32,128);
    check(plan.status==AiPlanStatus::Found && plan.cost==3 &&
        plan.actions==std::vector<std::uint32_t>{1,2,3});
    auto reversed=actions;
    std::reverse(reversed.begin(),reversed.end());
    check(planActions(0,{goal,0},reversed,32,128).actions==plan.actions);
    check(planActions(goal,{goal,0},actions,1,1).actions.empty());
    check(planActions(0,{goal,0},actions,1,128).status==AiPlanStatus::BudgetExceeded);
    check(planActions(0,{goal,0},actions,32,1).status==AiPlanStatus::BudgetExceeded);
    check(planActions(0,{8,0},actions,32,128).status==AiPlanStatus::Unreachable);
    check(planActions(0,{key,key},actions,32,128).status==AiPlanStatus::Invalid);
    auto invalid=actions;
    invalid[1].id=invalid[0].id;
    check(planActions(0,{goal,0},invalid,32,128).status==AiPlanStatus::Invalid);

    const std::array<AiNode,5> nodes{{
        {AiNodeKind::Selector,0,2,0,{}},
        {AiNodeKind::Sequence,2,2,0,{}},
        {AiNodeKind::Intent,0,0,20,{}},
        {AiNodeKind::Condition,0,0,0,{key,0}},
        {AiNodeKind::Intent,0,0,10,{}}
    }};
    const std::array<std::uint32_t,4> edges{1,2,3,4};
    const auto running=[](std::uint32_t){return AiTreeStatus::Running;};
    check(validateAiTree(nodes,edges));
    check(evaluateAiTree(nodes,edges,key,5,running).intent==10);
    check(evaluateAiTree(nodes,edges,0,5,running).intent==20);
    check(evaluateAiTree(nodes,edges,key,1,running).status==AiTreeStatus::BudgetExceeded);
    const auto failed=[](std::uint32_t id){
        return id==10 ? AiTreeStatus::Failure : AiTreeStatus::Running;
    };
    check(evaluateAiTree(nodes,edges,key,5,failed).intent==20);
    const auto success=[](std::uint32_t){return AiTreeStatus::Success;};
    check(evaluateAiTree(nodes,edges,key,5,success).status==AiTreeStatus::Success);
    auto badEdges=edges;
    badEdges[0]=0;
    check(!validateAiTree(nodes,badEdges));
    badEdges=edges;
    badEdges[3]=3;
    check(!validateAiTree(nodes,badEdges));
    const std::array<AiMethod,3> methods{{
        {30,100,{}, {4}},
        {10,100,{}, {2,3}}, // invalid in the initial facts; backtrack
        {20,100,{}, {1,101}},
    }};
    std::vector<AiMethod> domain(methods.begin(),methods.end());
    domain.push_back({40,101,{}, {2,3}});
    auto hierarchy=planHierarchical(0,100,actions,domain,128);
    check(hierarchy.status==AiPlanStatus::Found && hierarchy.cost==3 &&
        hierarchy.actions==plan.actions);
    std::reverse(domain.begin(),domain.end());
    check(planHierarchical(0,100,actions,domain,128).actions==hierarchy.actions);
    check(planHierarchical(0,100,actions,domain,1).status==AiPlanStatus::BudgetExceeded);
    domain.push_back({50,102,{}, {999}});
    check(planHierarchical(0,100,actions,domain,128).status==AiPlanStatus::Invalid);
    const std::array<AiMethod,1> recursive{{{1,100,{}, {100}}}};
    check(planHierarchical(0,100,actions,recursive,1000).status==AiPlanStatus::BudgetExceeded);
    std::cout << "behavior planning policies passed\n";
}
