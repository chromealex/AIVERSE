#include <aiverselib/BehaviorSmartObjects.h>
#include <array>
#include <cstdlib>
#include <iostream>

using namespace aiverse::lib;
static void check(bool ok) {if (!ok) std::abort();}
int main() {
    AiBlackboard board;
    check(writeBlackboard(board,0,1,{42,10},2));
    check(!writeBlackboard(board,0,1,{43,0},2));
    check(readBlackboard(board,1,9)==42 && !readBlackboard(board,1,10));
    check(!writeBlackboard(board,1,2,{0,10},10));
    check(expireBlackboard(board,10) && board.revision==2 && board.values.empty());
    check(expireBlackboard(board,11) && board.revision==2);
    for (std::uint32_t key=1;key<=aiBlackboardCapacity;++key)
        check(writeBlackboard(board,board.revision,key,{key,0},11));
    check(!writeBlackboard(board,board.revision,129,{0,0},11));
    check(eraseBlackboard(board,board.revision,128));
    check(writeBlackboard(board,board.revision,129,{-5,0},11));
    board.revision=std::numeric_limits<std::uint64_t>::max();
    check(!eraseBlackboard(board,board.revision,129));

    AiQueryConfig config;
    config.requiredTags=1;
    config.excludedTags=4;
    config.maxPathCost=20;
    const std::array<AiQueryCandidate,5> candidates{{
        {2,1,5,2,10,true},{1,1,5,2,10,true},{3,5,0,0,100,true},
        {4,1,0,0,100,false},{5,1,21,0,100,true}
    }};
    const auto rank=rankEnvironment(candidates,config,5,5);
    check(rank.status==AiQueryStatus::Complete &&
        rank.ranked==std::vector<AiRankedCandidate>{{1,3},{2,3}});
    auto reversed=candidates;
    std::reverse(reversed.begin(),reversed.end());
    check(rankEnvironment(reversed,config,5,5).ranked==rank.ranked);
    check(rankEnvironment(reversed,config,5,1).ranked.size()==1);
    check(rankEnvironment(candidates,config,4,5).status==AiQueryStatus::BudgetExceeded);
    reversed[0].id=reversed[1].id;
    check(rankEnvironment(reversed,config,5,5).status==AiQueryStatus::Invalid);

    const std::array<AiInfluenceSource,2> sources{{{1,100,10},{2,-60,5}}};
    std::array<AiInfluenceLink,4> links{{{1,11,0},{2,11,4},{1,12,10},{2,12,0}}};
    const auto field=buildInfluence(sources,links,4);
    check(field.status==AiQueryStatus::Complete && field.values.at(11)==60 &&
        field.values.at(12)==-60);
    std::reverse(links.begin(),links.end());
    check(buildInfluence(sources,links,4).values==field.values);
    check(buildInfluence(sources,links,3).status==AiQueryStatus::BudgetExceeded);
    links[0]=links[1];
    check(buildInfluence(sources,links,4).status==AiQueryStatus::Invalid);
    const std::array<AiInfluenceLink,1> distant{{{1,99,UINT32_MAX}}};
    check(buildInfluence(sources,distant,1).values.at(99)==0);

    const std::array<AiSmartSlot,2> slots{{
        {1,100,7,candidates[1]},{2,100,8,candidates[0]}
    }};
    check(querySmartObjects(slots,config,2,2).ranked==rank.ranked);
    systems::ReservationBook book;
    const systems::Quantities capacity{{1,1},{2,1}};
    const auto allowed=[](std::int64_t owner,std::uint64_t object,std::uint64_t action){
        return owner>0 && object==100 && action==7;
    };
    using R=systems::ReserveResult;
    check(claimSmartObject(book,capacity,slots[0],1,10,allowed)==R::Ok);
    check(claimSmartObject(book,capacity,slots[0],1,10,allowed)==R::Duplicate);
    check(claimSmartObject(book,capacity,slots[0],2,20,allowed)==R::Insufficient);
    check(claimSmartObject(book,capacity,slots[1],3,10,allowed)==R::Invalid);
    check(systems::release(book,1,20)==R::Conflict);
    check(systems::release(book,1,10)==R::Ok);
    check(claimSmartObject(book,capacity,slots[0],2,20,allowed)==R::Ok);
    check(book.tickets.size()==1 && capacity.at(1)==1);
    std::cout<<"behavior context policies passed\n";
}
