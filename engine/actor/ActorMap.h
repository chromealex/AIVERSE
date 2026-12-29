// Calls the readers of the map of a match (engine/fledge/match_map.fdg). Only for the .cpp files of the host that build its world.
#pragma once
#include "engine/fledge/RulesDoc.h"
#include <exception>

namespace nemi::actor {
// What the readers ask; the numbers of a question are in `n`, its whole ones in `w`.
enum class MapAsk : int32_t {Known,Box,Face,Blocked,Carrier,Region,Hard,Gear,Thing,Car,House,Spot};
struct MapNumbers {
    Real n[9]{};int64_t w[3]{};
    Vec3 at(size_t i) const { return {n[i],n[i+1],n[i+2]}; }
    void put(Vec3 v) { n[0]=v.x;n[1]=v.y;n[2]=v.z; }
};
// ask(what, a, b) -> int64_t or bool. An exception of the host goes out as it is, what the reader finds as a JsonError.
template<class Read,class Ask,class... Rest> void readMap(Read read,const fledge::RulesDoc& doc,MapNumbers& m,Ask&& ask,Rest... rest) {
    using namespace fledge::detail;
    std::exception_ptr wrong;
    auto safe=[&](int32_t what,int64_t a,int64_t b)->int32_t {
        if(wrong)return -1;
        try{return int32_t(ask(MapAsk(what),a,b));}catch(...){wrong=std::current_exception();return -1;}
    };
    const ThreadMemory memory;
    const bool failed=read(doc.texts(),doc.spots(),doc.hears(),doc.tell(),items(std::span(m.n)),items(std::span(m.w)),
        {[](void* f,int32_t what,int64_t a,int64_t b){return (*static_cast<decltype(safe)*>(f))(what,a,b);},&safe},rest...);
    if(wrong)std::rethrow_exception(wrong);
    if(failed)throw JsonError(nemi_fdg_error());
}
}
