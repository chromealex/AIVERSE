# World Processes map preparation and installation

Base 55507d4489 on codex/nemi-strategy-auto. Registration a712123bf1.
Implementation da53495f6d. Last shared progress 31.4% switched, 59.8% written.

## What changed

The reference is libraries/include/nemilib/world/WorldProcessesMapHydration.h.
game/process_map checks all rows before quotas, then duplicate IDs, then
the ordinary links before extended edges. It checks references in JSON
member order, including disabled links. A second map ID can name an entity
whose component is staged on another row. Indexed ownership uses the
generation and index together. The supplied flags remain unchanged on
success or refusal. Component form descriptions are reused per link kind.

game/process_module.hydrate returns the nine MapHydration counts plus
effective flags. install_with delegates to it. Counts select ordinary
schema groups, with the explicit stratification path retained. The plan
lasts only during setup. Existing process installers own all simulation
state and registration.

## Reproduction and results

Compile tests/fledge/compare/old_sums/process_hydration.cpp with clang++
using -std=c++20 -arch x86_64 -O0 -ffp-contract=off -I. -Ilibraries/include
-Wl,-dead_strip and -DNEMI_NUMERIC_FLOAT=0 or 1. Link the matching
libnemi_engine.a and libnemi_fledge.a. Both runs exercised the original
hydrateMap, checked successful alias hydration, and matched eight exact
refusals. One hundred full native setups took 9.49 and 9.89 ms respectively.

Stage process_hydration_test, process_map_test, process_admission_test and
process_module_test from tests/fledge/modules together as ordinary module
tests. The pinned Fledge JIT passed 7/7 with --filter 'world ' and 4/4
with --filter 'process admission' in both fixed and --feature float.
Reran process_map_test after adding nine count checks, 2/2 per mode.
An initial test queried project_parts on a custom host. The custom host
registers in parts. The corrected test checks its hearing and slot schemas
after setup and advances the match. The regular installer test independently
covers project_parts and restore.

Measured JIT prepare with time.monotonic in a temporary test importing the
old process_map from 55507d4489 and the new one. Use the same parsed success
scene as the native fixture with receiver.zone set to hall so the old version
also succeeds. Run each version five batches on pre-created entities and
take medians. For 100 passes with four rows the old and new times in ms
were 0.948 and 0.962 fixed, 0.992 and 0.956 float. For 20 passes with 64
additional receiver rows and distinct handles they were 4.599 and 4.165
fixed, 4.589 and 4.193 float. The tiny scene showed no consistent win.
These measurements exclude match setup and cannot be compared directly
with the native full setup numbers.

No Ready change. The standalone host owns its schemas exclusively.
Arbitrary native installer callbacks and pre-existing host pools still
require separate verification before retiring the generic C++ header.
No broad build or renderer acceptance in this step.
