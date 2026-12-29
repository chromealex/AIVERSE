// Once a tick: which region owns each thing now. The work is Fledge: engine/fledge/region_owners.fdg.
#pragma once
#include "RegionEntityLedger.h"
#include <functional>
#include <string>
#include <vector>

namespace nemi::world {
struct RegionOwners {
    struct Thing { // moves by itself or lies around
        uint64_t who,id,key; // handle, id or 0; `key` and `rank` say who gets the first id
        int32_t rank;        // 0 has an id (which is its key), then people, cars, loot, shots
        Cell cell;           // where it is
        uint8_t parked;
    };
    struct Pair {
        uint64_t who,other;
        bool operator==(const Pair&)const=default;
    };
    struct Ride { // a car with all that sit in it: `typed` has them in `members`, else those in `riders` and the driver
        uint64_t who,id,driver; // driver: 0 for none, else the handle and one more
        Cell cell;
        int32_t first,count;
        uint8_t typed;
    };
    std::vector<Thing> things;       // come back in the order of ids, new ones with their id
    std::vector<Pair> parked;        // handle and id of things that sleep
    std::vector<uint64_t> lost;      // reported handles of nobody who is there, in order
    std::vector<uint64_t> marks;     // all reported handles, in order
    std::vector<Ride> cars;
    std::vector<uint64_t> members;
    std::vector<Pair> riders;        // handle, id of the car
    bool onlyChanges=false,overflow=false,audit=false;
    std::function<bool(size_t)> ready; // may this car cross the border now
    // Handle and id, handle and car, by handle: of the call before (none: null), and now.
    const std::vector<Pair> *hadTies=nullptr,*hadSeats=nullptr;
    std::vector<Pair> ties,seats;
    size_t candidateCars=0,pendingGroups=0,uncoveredSolo=0,uncoveredGroups=0,uncoveredLifecycle=0;

    // Changes the ledger and the lists above; throws std::logic_error if something cannot be, then the transaction must not be committed.
    void reconcile(RegionEntityLedger::Transaction& in);
};
}
