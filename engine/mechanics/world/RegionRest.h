// Regions that nobody is near rest. Who has to wake, what could rest, which entity has which lasting id now, and who belongs to a car.
// The work is Fledge: engine/fledge/region_rest.fdg.
#pragma once
#include "RegionEntityLedger.h"
#include "SpatialWorld.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::world {
struct RegionTie {
    uint64_t who,other;
};
// `ids` are lasting id and handle in any order; they are put in order, and `handles` gets the way back. False if an id is zero, is there twice or, with
// a ledger, is of nobody who lives.
bool regionTies(const RegionEntityLedger* ledger,std::vector<RegionTie>& ids,std::vector<RegionTie>& handles);
// Where `who` is in such a list, or where it would go: then less than 0, minus one.
ptrdiff_t regionTie(const std::vector<RegionTie>& list,uint64_t who);

struct RegionPlace {
    Cell cell;
    int32_t first,count; // in `things`
    int32_t asleep;      // how many of them sleep
    int32_t away;        // regions to the nearest that looks on
};
struct RegionPlaces {
    std::vector<RegionTie> ids;        // lasting id, handle
    std::vector<RegionEntityId> sleeping;
    std::vector<Cell> eyes;            // where somebody looks on
    std::vector<uint64_t> things;      // handles, by region and id
    std::vector<RegionPlace> places;   // regions in order
    // Fills `things` and `places` from the lists above. False if a thing that lives has no entity.
    bool find(const RegionEntityLedger& ledger);
};
// The regions of sleeping things that are not more than `ring` away from somebody, in order.
std::vector<Cell> regionsClose(const RegionEntityLedger& ledger,std::span<const RegionEntityId> sleeping,std::span<const Cell> eyes,uint64_t ring);

struct RegionSeat { // that is taken
    int64_t seat,actor;
    uint64_t who,rides; // the entity and the car it says it is in: the handle and one more, 0 for none
};
// All that belong to a car, itself too, in order of handles; `driver` and `rides` as in a seat, `riders` are all who say they sit in a car.
// The reason if something does not fit, else null.
const char* regionCrew(uint64_t car,uint64_t driver,uint64_t rides,std::span<const RegionSeat> seats,std::span<const RegionTie> riders,
                       std::vector<uint64_t>& out);
}
