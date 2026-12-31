# Shared diagnosis of divergent lockstep matches

Base f90c9f23ca. Shared Fledge implementation and library exports d79802de74. Callers and regression tests 2643cf3a77. Compiler 7e23e18aa9. Latest shared progress was 31.3% switched and 58.4% written. The integrator owns media registration and generation.

## Owners and comparison

The existing engine/fledge/desync.fdg already encoded and decoded reports, matched repeated section keys in order and rendered individual values. It now also owns read errors, comparison precedence, the records of changes, the choice of which peer supplies the missing or different value label, and the complete text with the requested limit. The new exports in engine/fledge/exports/media.fdg use the existing nemi_fdg library. Both engine/fledge/game/lockstep_reports.fdg and engine/net/lockstep/Desync.cpp convert the shared records to their public types. The native formatter lends only requested rows during the synchronous call.

The remaining native code copies report buffers and opens files. It also receives a caller-supplied C++ Simulation factory, submits commands and captures the resulting state. The standalone host has its own match_run factory and capture path. The native loop continues to allow a temporarily stalled simulation. The standalone path reports a failed step. No claim of replacing arbitrary C++ factories or retiring Desync.cpp.

## Checks

With FLEDGE and TMPDIR set for the pinned compiler and build volume, run python3 tests/tools/fledge_desync_shared.py --before f90c9f23ca. This builds the isolated Release exports and extracts both native comparison and formatting implementations. All public fields including raw value bits and all output bytes at limits 0, 1, 40 and 1000 matched for 4096 deterministic pairs. Two larger cases also matched. On arm64, median microseconds per comparison and formatting of 1024 sections at limit 40 over seven alternating batches of 100 were as follows.

| Changed sections | Old host | Shared implementation |
| --- | ---: | ---: |
| 16 | 35.125 | 31.973 |
| 1024 | 55.980 | 51.755 |

The interpreted tests/fledge/modules/desync_shared_test.fdg passed 2/2 each in deterministic and float modes, including round trips, duplicate sections, missing values, invalid label indices, mixed capture modes and incompatible inputs. The existing time_travel_test.fdg filter "lockstep travel reports" passed 1/1 in deterministic mode. No failures in these checks. Full regeneration, linking and integrated native tests remain with the integrator.

## Dependency follow-up

Retain the current link for this stage. In games/voxel-sandbox/native/CMakeLists.txt the registered game pulls nemi_voxelgame through nemi_game. VoxelSession.cpp in that library uses nemi_net. The existing headless link command also contains the network archive through that route. Removing the direct dependency alone would leave the transitive dependency. Split session and simulation targets together with a separately linkable Desync object, preserving the symbols for direct archive users including tools/fledge/compare_match/build.sh. Check builds with voxel registration enabled and disabled.
