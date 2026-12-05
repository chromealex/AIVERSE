#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <vector>
#include <utility>

namespace aiverse::lib {

// Advisory coordination over owner-supplied membership and task snapshots.
// No task claims, resource reservations, relationship graph or command execution.
inline constexpr std::size_t aiGroupMemberLimit=32, aiGroupRoleLimit=16;
struct AiGroupRole {
    std::uint64_t task{}; // canonical task/slot identity; unique in this request
    std::int16_t priority{};
};
struct AiGroupMember {
    std::uint64_t id{}; // packed Entity; zero is a valid ID
    std::int16_t leadership{};
    bool leaderEligible{};
    std::uint32_t eligibleRoles{}; // bit by sorted role index
    std::array<std::int16_t,aiGroupRoleLimit> suitability{};
};
struct AiGroupAssignment {
    std::uint64_t task{},member{};
    bool operator==(const AiGroupAssignment&) const=default;
};
enum class AiGroupStatus : std::uint8_t { Invalid, BudgetExceeded, Infeasible, Complete };
struct AiGroupProposal {
    AiGroupStatus status{AiGroupStatus::Invalid};
    std::uint64_t leader{};
    std::vector<AiGroupAssignment> assignments;
    std::uint32_t inspectedEdges{};
};

// Deterministic complete matching (not maximum-total-utility matching).
// Higher-priority tasks start first; augmenting paths may move earlier
// assignments to another eligible member in order to fill every required task.
// Edge inspections are bounded separately from fixed-size validation and sorting.
inline AiGroupProposal proposeAiGroup(std::span<const AiGroupMember> members,
    std::span<const AiGroupRole> roles,std::optional<std::uint64_t> incumbent,
    std::uint16_t leadershipMargin,std::uint32_t edgeBudget) {
    if (members.empty() || members.size()>aiGroupMemberLimit ||
        roles.size()>aiGroupRoleLimit || leadershipMargin>2000 ||
        !edgeBudget || edgeBudget>65536) return {};
    const auto bounded=[](auto value){return value>=-1000 && value<=1000;};
    const auto mask=(std::uint32_t{1}<<roles.size())-1;
    for (std::size_t r=0;r<roles.size();++r)
        if (!roles[r].task || !bounded(roles[r].priority) ||
            (r && roles[r-1].task>=roles[r].task)) return {};
    int leader=-1,previous=-1;
    for (std::size_t i=0;i<members.size();++i) {
        const auto& m=members[i];
        if ((i && members[i-1].id>=m.id) || !bounded(m.leadership) ||
            (m.eligibleRoles&~mask) ||
            !std::all_of(m.suitability.begin(),m.suitability.end(),bounded)) return {};
        if (m.leaderEligible) {
            if (leader<0 || m.leadership>members[static_cast<std::size_t>(leader)].leadership)
                leader=static_cast<int>(i);
            if (incumbent && m.id==*incumbent) previous=static_cast<int>(i);
        }
    }
    if (leader<0 || roles.size()>members.size()) return {AiGroupStatus::Infeasible,0,{},0};
    if (previous>=0 && std::int32_t(members[static_cast<std::size_t>(leader)].leadership)-
        members[static_cast<std::size_t>(previous)].leadership<=leadershipMargin) leader=previous;

    std::array<std::size_t,aiGroupRoleLimit> order{};
    std::array<std::array<std::size_t,aiGroupMemberLimit>,aiGroupRoleLimit> preferences{};
    for (std::size_t r=0;r<roles.size();++r) {
        order[r]=r;
        auto& row=preferences[r];
        for (std::size_t i=0;i<members.size();++i) row[i]=i;
        std::sort(row.begin(),row.begin()+members.size(),[&](auto a,auto b){
            const auto x=members[a].suitability[r],y=members[b].suitability[r];
            return x!=y?x>y:members[a].id<members[b].id;
        });
    }
    std::sort(order.begin(),order.begin()+roles.size(),[&](auto a,auto b){
        return roles[a].priority!=roles[b].priority?roles[a].priority>roles[b].priority:
            roles[a].task<roles[b].task;
    });
    std::array<int,aiGroupMemberLimit> held{};
    held.fill(-1);
    std::uint32_t inspected=0;
    bool exhausted=false;
    const auto augment=[&](auto&& self,std::size_t role,std::uint32_t& seen)->bool {
        // Prefer free candidates before displacing an existing assignment.
        for (int pass=0;pass<2;++pass) {
            for (std::size_t k=0;k<members.size();++k) {
                if (inspected==edgeBudget) {exhausted=true;return false;}
                ++inspected;
                const auto i=preferences[role][k];
                const auto bit=std::uint32_t{1}<<i;
                if ((seen&bit) || !(members[i].eligibleRoles&(std::uint32_t{1}<<role)) ||
                    (pass==0 ? held[i]>=0 : held[i]<0)) continue;
                seen|=bit;
                if (held[i]<0 || self(self,static_cast<std::size_t>(held[i]),seen)) {
                    held[i]=static_cast<int>(role);
                    return true;
                }
                if (exhausted) return false;
            }
        }
        return false;
    };
    for (std::size_t k=0;k<roles.size();++k) {
        std::uint32_t seen=0;
        if (!augment(augment,order[k],seen))
            return {exhausted?AiGroupStatus::BudgetExceeded:AiGroupStatus::Infeasible,0,{},inspected};
    }
    AiGroupProposal out{AiGroupStatus::Complete,members[static_cast<std::size_t>(leader)].id,{},inspected};
    out.assignments.resize(roles.size());
    for (std::size_t i=0;i<members.size();++i) if (held[i]>=0) {
        const auto r=static_cast<std::size_t>(held[i]);
        out.assignments[r]={roles[r].task,members[i].id};
    }
    return out;
}

// A published plan is an expiring recommendation, never a lease.
// The existing task owner checks actual availability/permissions again at use.
struct AiGroupPlan {
    std::uint64_t revision{},publishedAt{},expiresAt{},goal{},leader{};
    std::vector<AiGroupAssignment> assignments;
    bool active{};
};
inline bool validAiGroupPlan(const AiGroupPlan& p) {
    if (!p.active) return !p.goal && !p.leader && !p.expiresAt && p.assignments.empty() &&
        (p.revision || !p.publishedAt);
    if (!p.revision || !p.goal || p.expiresAt<=p.publishedAt ||
        p.assignments.size()>aiGroupRoleLimit) return false;
    std::uint64_t previous=0;
    for (std::size_t i=0;i<p.assignments.size();++i) {
        const auto& a=p.assignments[i];
        if (a.task<=previous) return false;
        previous=a.task;
        for (std::size_t k=0;k<i;++k)
            if (p.assignments[k].member==a.member) return false;
    }
    return true;
}
inline bool publishAiGroup(AiGroupPlan& plan,std::uint64_t expectedRevision,
    std::uint64_t goal,std::uint64_t now,std::uint64_t ttl,const AiGroupProposal& proposal) {
    if (!validAiGroupPlan(plan) || expectedRevision!=plan.revision ||
        plan.revision==std::numeric_limits<std::uint64_t>::max() || now<plan.publishedAt ||
        !goal || !ttl || ttl>std::numeric_limits<std::uint64_t>::max()-now ||
        proposal.status!=AiGroupStatus::Complete || proposal.assignments.size()>aiGroupRoleLimit) return false;
    AiGroupPlan next{plan.revision+1,now,now+ttl,goal,proposal.leader,proposal.assignments,true};
    if (!validAiGroupPlan(next)) return false;
    plan=std::move(next);
    return true;
}
inline bool clearAiGroup(AiGroupPlan& plan,std::uint64_t expectedRevision,std::uint64_t now) {
    if (!validAiGroupPlan(plan) || expectedRevision!=plan.revision ||
        plan.revision==std::numeric_limits<std::uint64_t>::max() || now<plan.publishedAt) return false;
    plan=AiGroupPlan{plan.revision+1,now,0,0,0,{},false};
    return true;
}
inline bool currentAiGroup(const AiGroupPlan& plan,std::uint64_t now) {
    return validAiGroupPlan(plan) && plan.active && now>=plan.publishedAt && now<plan.expiresAt;
}
} // namespace aiverse::lib
