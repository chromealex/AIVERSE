#include <aiverselib/BehaviorGroup.h>
#include <cstdlib>
#include <iostream>
using namespace aiverse::lib;
static void check(bool ok){if(!ok)std::abort();}
int main(){
    std::array<AiGroupMember,2> members{};
    members[0].id=0;members[0].leaderEligible=true;members[0].leadership=500;
    members[0].eligibleRoles=3;members[0].suitability[0]=1000;
    members[1].id=7;members[1].leaderEligible=true;members[1].leadership=550;
    members[1].eligibleRoles=1;members[1].suitability[0]=500;
    const std::array<AiGroupRole,2> roles{{{10,100},{20,0}}};
    using S=AiGroupStatus;
    auto proposed=proposeAiGroup(members,roles,0,50,100);
    check(proposed.status==S::Complete && proposed.leader==0);
    check(proposed.assignments==std::vector<AiGroupAssignment>{{10,7},{20,0}});
    check(proposeAiGroup(members,roles,0,49,100).leader==7);
    check(proposeAiGroup(members,roles,std::nullopt,50,1).status==S::BudgetExceeded);
    members[1].eligibleRoles=0;
    check(proposeAiGroup(members,roles,0,50,100).status==S::Infeasible);
    members[1].eligibleRoles=4;
    check(proposeAiGroup(members,roles,0,50,100).status==S::Invalid);
    members[1].eligibleRoles=1;
    members[0].leaderEligible=false;members[1].leaderEligible=false;
    check(proposeAiGroup(members,roles,0,50,100).status==S::Infeasible);
    AiGroupPlan plan;
    check(publishAiGroup(plan,0,42,10,5,proposed));
    check(currentAiGroup(plan,14) && !currentAiGroup(plan,15));
    check(!publishAiGroup(plan,0,42,11,5,proposed));
    auto broken=proposed;broken.assignments[1].member=7;
    check(!publishAiGroup(plan,1,42,11,5,broken));
    check(plan.revision==1 && plan.leader==0);
    check(!publishAiGroup(plan,1,42,UINT64_MAX,1,proposed));
    check(clearAiGroup(plan,1,15) && plan.revision==2 && !currentAiGroup(plan,15));
    check(!publishAiGroup(plan,2,42,14,5,proposed));
    std::cout<<"behavior group policies passed\n";
}
