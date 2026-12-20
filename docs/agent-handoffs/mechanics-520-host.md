# AIVERSE 5.2.0 · host integration

Base 5aa63c4ea151d1dcf14af63e6e1d81c7af050ac7. Q3 and Q4 share a replay scenario in tests/libraries/mechanics520_replay_tests.cpp. A4 and F3 join the host checks on the integration branch. Run both numeric modes. Keep the 11 mechanics in progress and isolate the new tests from projects that do not opt in.

Check the live player and double against the same authoritative event. Refuse unauthorized requests, persist HP, links, clips, queue and cursor, then compare an uninterrupted run, byte restore and rollback. Check that the next independent event still applies. Recheck all combined and per-owner consumers after integration.

## Exercise a linked impact across CHRONOS playback and ECS restore · edfb002e76ae0a2fc33fee9ccef527e171f5d6f2

CMakeLists.txt registers tests/libraries/mechanics520_replay_tests.cpp. A first Float build requested the new target before the baseline project configuration had picked it up. Reconfiguring the same tree resolved that. Mac x86_64 CTest mechanics520_replay 1/1 passed separately in deterministic and float modes. Clang arm64 -O0 -ffp-contract=off -Wall -Wextra -Werror -pedantic with ASan and UBSan passed both modes. Initial library_chronos_ecs and mechanics520_combined passed 2/2 per mode. Tested live command authority, shared damage, duplicate double delivery, independent same-shot impacts, byte restore and rollback with and without COW. Next confirm delayed history with the native lockstep peer.

Network plan. Attach RollbackSession to a byte-restored world with an active double, replay a delayed TickBatch and a duplicate through loopback. Keep Float on local save and rollback only.

## Replay delayed impact history across double cleanup on a lockstep peer · 0438949bacec35cbf0599e484e17817872c1570e

tests/libraries/mechanics520_replay_tests.cpp links the existing aiverse_net target in CMakeLists.txt. A fresh Simulation resumes at tick 1. Two predicted ticks remove the double before the confirmed TickBatch arrives through Loopback. The first delivery restores and resimulates both ticks. The second leaves the rollback count at one. Both peers end with matching checksums and no duplicate damage. Mac x86_64 CTest mechanics520_replay passed 1/1 per mode. Clang arm64 ASan + UBSan passed both modes. Only Fixed ran lockstep, with COW on and off. No external server or WAN claim. Next integrate the host owner changes.

## Common host registration plan

Register the new physics and rules host consumers in the root CMake project. Extend the API registry and the non-bulk catalog for NEXUS heat delivery, CIRCUIT control of POLARIS and RESONANCE event routing. Keep all existing simulation owners and numeric mode limits. Rerun the root consumers and compute checks in both modes.

Host guidance. Keep the generated portals-rewind instructions in sync with their source and explain exclusive placement in physical-interactions. Verify catalog consistency and library isolation. No change to public skill names or runtime dependencies.
