#pragma once
#include "engine/gameplay/ConstructionGrid.h"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <vector>
namespace aiverse::lib::gameplay {
struct Cost { std::int64_t resource=0,amount=0; };
template<class Available>
Decision checkCosts(std::span<const Cost> costs,Available available) {
    std::vector<Cost> sorted(costs.begin(),costs.end());std::sort(sorted.begin(),sorted.end(),[](auto a,auto b){return a.resource<b.resource;});
    for(std::size_t i=0;i<sorted.size();) {
        const auto id=sorted[i].resource;std::int64_t sum=0;
        while(i<sorted.size()&&sorted[i].resource==id) { auto amount=sorted[i++].amount;if(amount<0||amount>std::numeric_limits<std::int64_t>::max()-sum)return {Reason::Invalid,id};sum+=amount; }
        auto have=available(id);if(have<sum)return {Reason::Resources,id,sum,have};
    }
    return {};
}
inline std::int64_t refund(std::int64_t paid,std::int64_t perMille) {
    if(paid<0||perMille<0||perMille>1000)return 0;
    return (paid/1000)*perMille+(paid%1000)*perMille/1000;
}
}
