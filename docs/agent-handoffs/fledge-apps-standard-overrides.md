# Headless standard script selection and cross-host runs

Source implementation aef5357104, standalone tests 978e30ed66, original
Release host 257968fad3. See [handler checks](fledge-world-project-standard.md).

ScriptEngine.cpp registers the standard chunks before game code. In
triggerlab, the first tick runs waves, victory and triggers before the
start callback issues auto_build and sell. Both commands receive player
one, the build parameter is 41 and the sold entity is 2. Listing the
files in a different order must preserve dispatch order. Zero periods
disable waves and victory only.

Before the change both native runs passed and standalone returned 2
loading the override project. The integrated AUTO test now accepts the
full project, checks its input binding and rejects an unknown command
slot. CMake configuration and build-time validation passed.

Run tests/tools/fledge_standard_overrides.py with the original and new
Release executables, --repeat 8 --seconds 60 and, for float builds with
distinct IDs, --different-float-builds. The 60-tick runs checked exact
logs before and after restoring tick 20, saves, AI sidecars, checksum
logs and 16 replay commands. Float replay exchanges rejected incompatible
build IDs in both directions. Each local float replay and both fixed
exchanges succeeded.

| Mode | Overrides | Checksum | Native median sim ms | Standalone median sim ms |
| --- | --- | --- | ---: | ---: |
| fixed | all | 7851fb1a56d6d6c0 | 95.5 | 36.5 |
| fixed | two disabled | 7851fb1a56d6d6c0 | 96 | 36 |
| float | all | b6c987a96ab12bd8 | 95 | 36 |
| float | two disabled | b6c987a96ab12bd8 | 94 | 35 |

The timed runs are 1200 ticks, with alternating order after warmup.
These overrides only log. Equal final checksums cannot prove correct
dispatch on their own, so the test compares each logged call too.
Unsupported project Lua and custom native modules still need the old host.
Next, verify the integrated actor and vehicle changes on both runners.

## Integrated repeat through 8483739893

After region transactions and vehicle dispatch, rebuilt both Release
runners on Mac arm64. Fixed matched 108 native project and seed rows,
passed all 32 selected CTests and ran 11000 Income ticks in 7 versus
15.5 ms median (8 pairs). Both runners passed actor archive and voxel
save, restore and replay comparisons. All standard handlers ran in
36.5 versus 96 ms fixed and 36 versus 94 ms float (8 pairs).

The raid suite compared script output and hashes in both modes. Driving
took 13 versus 16 ms in both modes. The fixed benchmark passed all nine
cases at eight pairs. Float grid step failed twice at eight pairs
(2.824 vs 2.803 and 2.789 vs 2.775 microseconds), with identical
4 microsecond p95 and 8 ms loop. At 24 isolated pairs grid took
2.707 vs 2.764 fixed and 2.708 vs 2.739 float. Repeating the entire
float suite with only the benchmark repeat count increased to 48 passed
all nine comparisons, grid 2.777 vs 2.779. Treat this as parity with
short-run noise. Do not claim a grid speedup. Keep monitoring that case.
