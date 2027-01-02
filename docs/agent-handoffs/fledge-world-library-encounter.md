# Library demo encounter startup

Base `198fb1a974`, implementation `0dfe4a6ab7`. Integrated progress.py reading at assignment was 31.4% switched and 58.6% written.

## Scope

`engine/fledge/game/library_encounter.fdg` implements `examples/native/libraries/EncounterConsumer.cpp`. The caller passes the startup projection to `library_encounter.fill(x)` before `library_demo.setup`. A false result means boss encounter initialization failed.

The inline single-phase encounter uses the status, attack and boss rows from rule_fights in the order read by EncounterData.h. Boss selection uses the example's independent seed. The telegraph runs through tick 4 and must deal 30 damage and leave one active burn. Boss and attack records use encounter_persistence. The actor status fields follow EncounterPersistence.h in the same archive, with the NativeBytes prefix and version 1. The record checksums omit the version. The source checksum includes the compact JSON in its original key order.

## Verification

A temporary C++20 probe included the original EncounterConsumer.cpp and called libraryEncounterConsumerExample on an empty NativeState. Separate existing deterministic and float engine builds produced identical data hash 396520891788533935, state hash 6515808510050013367 and all three payloads. Their lengths including the prefix were 83 words for the boss, 115 for the telegraph and 68 for the status.

`tests/fledge/modules/library_encounter_test.fdg` checks both hashes, every word of each native payload, retention of other startup values and repeatability. The first run rejected the test helper's encoding import and byte conversion. Corrected the import and used checked byte storage. Fledge 7e23e18aa9 JIT passed 1/1 deterministic and 1/1 float.

This stage covers only the encounter startup example. Wire it alongside the other consumers before matching the whole library_demo v8 image and enabling normal project loading. No selector, generated output, whole-project build or release timing was changed or tested here.
