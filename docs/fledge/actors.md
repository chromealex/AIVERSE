# Fledge: people, actors and the regions they own

Earlier stages of this part are in [world.md](world.md). Times are microseconds with gcc on Linux, the C++ before and now.

- Who owns what in the regions of the world (`region_book.fdg`) is the same to the bit: random things that come, go and move, transactions, saves,
  changes since a revision (`tests/fledge/region_book.cpp`). The rows lie in three lists of `RegionEntityLedger`, so a copy of a World copies lists and
  not trees: 10,000 things come in 1164 instead of 2987, a copy takes 25 instead of 953, 1000 things move in 135 instead of 597.
- The look over all owners at the end of a tick (`region_owners.fdg`) is the same to the bit in random matches of five kinds, with cars that people
  sit in, handles that are used again, saves and broken ids (`tests/fledge/region_owners.cpp`). A tick with 20 people and 500 things takes 60 to 200
  instead of 180 to 610.
- `find` of the ledger points into a list: a record stays where it is only until the next change.
