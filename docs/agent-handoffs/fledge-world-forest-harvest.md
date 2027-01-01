# Authoritative forest harvesting

Base `55507d4489`, registration `967f3c4409`, implementation `b617bfd263`.
Last integrated progress was 31.4% switched and 59.8% including Ready.

## Scope

Compared `engine/world/TerraWeaveForestHarvestEcs.h` with the existing root,
ecology and deadwood owners. `game/process_harvest.fdg` adds the missing
`terraweave.forest_harvest` v1 resource. At setup register it with
`install(r)`. A project constructs an Owner with that runtime, the same
match and authority and any registered ecology and flat timber owners.
Call `harvest` or `restore` at a structural barrier only. A refusal returns
none. A duplicate succeeds without changes. A successful harvest returns
the previous roots if removed, the ecology and recruitment flags, exported
mass and the committed revision. Grant rewards only for a changed result.

Validation and all fallible checks precede `run.before_write`. Publication
edits the current arrays once the shared moment has been frozen. The
ordinary world snapshot and save path retain both ledgers. Replanting a
recruit requires explicit valid roots and restores its marker. Replanting
releases only an exhausted log identity. Export and nutrient totals survive.

`game/process_deadwood.fdg` shares one ledger codec between the planetary
header and the flat resource. `install_flat` registers v3 with v1 and v2
readers. Body-keyed micro water remains exclusive to flat forests. No
default project gains a resource. For opt-in planetary consumers assign
the registered runtime to `process_forest.Runtime.cuts` during setup.
Ecology, nutrient demand and the physical source filter read the latest
state after rollback. Never supply the planetary ledger as flat timber.
As in the native API the caller must coordinate any separate planetary
root bindings, colliders, rewards and presentation. The live planet test
uses a decorative identity. It makes no claim of automatically rebinding
a rooted tree. Existing projects and the demo remain opt-in.

## Evidence

Built only `tests/fledge/compare/old_sums/process_harvest.cpp` with clang++
C++20 -O2 for NEMI_NUMERIC_FLOAT 0 and 1, linking matching ARM64 Release
nemi_world, nemi_engine and nemi_fledge archives. Both probes emitted the
same byte lengths and FNV64 over harvest, flat wood and ecology in that order.
The linker reported a common section alignment warning.

| Stage | Bytes | FNV64 |
| --- | ---: | ---: |
| Rooted recruit with 50 wood units and 3 dissolved units | 350 | 7401085051812452058 |
| Harvest, duplicate command and decorative removal | 338 | 12184535373954012196 |
| Replant and unhide | 277 | 8542976152494772861 |

The module test `tests/fledge/modules/process_harvest_test.fdg` verifies
these values before and after a match save, a separate reader and a shared
rollback. It also checks malformed payloads, a late revision overflow,
unbalanced mass, a still-active log and missing or fallen replants.
The planet test advances one real scheduled tick then restores a shared moment.

Median microseconds over seven samples after one warm-up, 1,024 pairs of
decorative harvest and restore in a fresh two-resource world, final revision
16,384. No frame, physics, loading or JIT compilation time is included.

| Mode | Native -O2 | Fledge JIT | Fledge combined test rerun |
| --- | ---: | ---: | ---: |
| Fixed | 438.084 | 205.500 | 229.625 |
| Float | 437.792 | 225.375 | 206.542 |

This measures sparse command overhead. Large forests still validate the
ordered records and any attached ecology and deadwood. Time populated worlds
before changing the scheduling or applying the result to bulk commands.

Fledge 7e23e18aa9 checked the forest and forest physics modules.
Combined imports of process_harvest_test, process_forest_test and
process_deadwood_test passed the JIT filters `forest` (9/9) and
`planet deadwood` (4/4) in both modes. The planet harvest case passed
the interpreter in both modes. No full build, land, renderer, physical
scene or standalone binary test here. Next verify actual game-specific
binding removal and collider rewards with a project that has those owners.
