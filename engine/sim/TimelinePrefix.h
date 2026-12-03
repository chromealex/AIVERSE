#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>

namespace aiverse::timeline {
// Inputs at the fork tick belong to the new branch. The source is tick ordered.
template<class T,class Tick>
std::vector<T> inputPrefix(const std::vector<T>& events,uint32_t tick,Tick tickOf){
    return {events.begin(),std::lower_bound(events.begin(),events.end(),tick,
        [&](const T& event,uint32_t t){return tickOf(event)<t;})};
}
}
