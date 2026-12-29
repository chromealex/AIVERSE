// The memory of engine/fledge/region_rest.fdg: regions that rest.
#include "engine/mechanics/world/RegionRest.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstddef>

namespace nemi::world {
using fledge::detail::items;
static_assert(sizeof(RegionTie)==sizeof(OwnedPair)&&offsetof(RegionTie,other)==offsetof(OwnedPair,other));
static_assert(sizeof(RegionPlace)==sizeof(OwnedPlace)&&offsetof(RegionPlace,first)==offsetof(OwnedPlace,first)&&offsetof(RegionPlace,away)==offsetof(OwnedPlace,away));
static_assert(sizeof(RegionSeat)==sizeof(OwnedSeat)&&offsetof(RegionSeat,who)==offsetof(OwnedSeat,who)&&offsetof(RegionSeat,rides)==offsetof(OwnedSeat,rides));
namespace {
std::span<const int32_t> numbers(std::span<const Cell> cells){return {cells.empty()?nullptr:&cells.front().x,3*cells.size()};}
}

bool regionTies(const RegionEntityLedger* ledger,std::vector<RegionTie>& ids,std::vector<RegionTie>& handles) {
    handles.resize(ids.size());
    if(ids.empty())return true;
    const RegionEntityLedger none;
    const fledge::detail::ThreadMemory memory;
    return nemi_fdg_region_ties(items(std::span((ledger?*ledger:none).records())),items(std::span(ids)),items(std::span(handles)),ledger!=nullptr);
}
ptrdiff_t regionTie(const std::vector<RegionTie>& list,uint64_t who) {
    const fledge::detail::SmallMemory memory;
    return nemi_fdg_region_tie(items(std::span(list)),who);
}
bool RegionPlaces::find(const RegionEntityLedger& ledger) {
    const auto& live=ledger.liveIds();
    things.resize(live.size());
    places.resize(live.size());
    const fledge::detail::ThreadMemory memory;
    const int n=nemi_fdg_region_places(items(std::span(ledger.records())),items(std::span(live)),items(std::span(ids)),items(std::span(sleeping)),
                                       items(numbers(eyes)),items(std::span(things)),items(std::span(places)));
    places.resize(size_t(std::max(n,0)));
    return n>=0;
}
std::vector<Cell> regionsClose(const RegionEntityLedger& ledger,std::span<const RegionEntityId> sleeping,std::span<const Cell> eyes,uint64_t ring) {
    std::vector<RegionPlace> found(sleeping.size());
    if(found.empty())return {};
    const fledge::detail::SmallMemory memory;
    const int n=nemi_fdg_region_close(items(std::span(ledger.records())),items(sleeping),items(numbers(eyes)),int32_t(std::min<uint64_t>(ring,0x7ffffffe)),
                                      items(std::span(found)));
    std::vector<Cell> cells;
    cells.reserve(size_t(n));
    for(int i=0;i<n;++i)cells.push_back(found[size_t(i)].cell);
    return cells;
}
const char* regionCrew(uint64_t car,uint64_t driver,uint64_t rides,std::span<const RegionSeat> seats,std::span<const RegionTie> riders,
                       std::vector<uint64_t>& out) {
    out.resize(2+seats.size()+riders.size());
    const fledge::detail::SmallMemory memory;
    const int n=nemi_fdg_region_crew(car,driver,rides,items(seats),items(riders),items(std::span(out)));
    out.resize(size_t(std::max(n,0)));
    static const char* const why[]={nullptr,"driver occupant points to another vehicle","duplicate or invalid seat occupants","seat actor has no live ECS entity",
                                    "seat actor belongs to another vehicle","inconsistent reverse occupant link"};
    return n<0?why[-n]:nullptr;
}
} // namespace nemi::world
