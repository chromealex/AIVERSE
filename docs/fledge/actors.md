# Fledge: people, actors and the regions they own

Earlier stages of this part are in [world.md](world.md). Times are microseconds with gcc on Linux, the C++ before and now.

- Who owns what in the regions of the world (`region_book.fdg`) is the same to the bit: random things that come, go and move, transactions, saves,
  changes since a revision (`tests/fledge/region_book.cpp`). The rows lie in three lists of `RegionEntityLedger`, so a copy of a World copies lists and
  not trees: 10,000 things come in 1164 instead of 2987, a copy takes 25 instead of 953, 1000 things move in 135 instead of 597.
- The look over all owners at the end of a tick (`region_owners.fdg`) is the same to the bit in random matches of five kinds, with cars that people
  sit in, handles that are used again, saves and broken ids (`tests/fledge/region_owners.cpp`). A tick with 20 people and 500 things takes 60 to 200
  instead of 180 to 610.
- `find` of the ledger points into a list: a record stays where it is only until the next change.
- Regions that rest (`region_rest.fdg`: who wakes, what may rest, which entity has which lasting id, who belongs to a car) are the same to the bit in random
  matches, crews and lists of ids (`tests/fledge/region_rest.cpp`). A tick of a match with 1000 things takes 1304 instead of 2819, the lists of 10,000 ids 317
  instead of 4556.
- `RegionColdStore.h`, `RegionLifecycleRuntime.h`, `RegionDirtyQueue.h` and `RegionMoveRequests.h` hold components of any type, resources of the World
  and their saves; they wait for the World itself (`engine/core/ECS.h`).
- The rules of a match (`match_config.fdg`) give the same values, texts of errors and asked keys for 60,000 random documents
  (`tests/fledge/match_config.cpp`). Slower: one reading of a full document takes 44 instead of 37.
