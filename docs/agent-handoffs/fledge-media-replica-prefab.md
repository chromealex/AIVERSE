# Network prefab declarations and playback

Base 595c9c81b0 synchronized as d2c03c42e0. Registration f94a38f25b,
implementation dd7aebcd74. Baseline progress 31.4% switched and 59.7%
written.

## Scope

engine/fledge/replica_prefab.fdg covers engine/net/replica/ReplicaPrefab.h.
Only a local game_data scene declares filenames and hierarchies. Reject
invalid asset paths, unknown fields, duplicate identifiers, forward links
and missing prefab references. Rotation components narrow to f32 before
accumulating the norm in double precision. Playback fields carry an
identifier, two clips with unsigned ticks and counted byte strings, and
the crossfade. The decoder checks both bounds and exact consumption.

Marked only ReplicaPrefab.h Ready. EcsFields and EcsEntities still need
their own bindings. The test drives a reliable byte field through a live
ECS generation, replica_authority, simulated connection and replica_guest.
Place itself still uses the original C++ types. No generated code or
headless changes.

## Reproduction

Build tests/fledge/compare/old_sums/replica_prefab.cpp with the existing
Release nemi_headless flags and libraries instead of its application
entry point. The probe prints normalized rotation bits, a 43-byte packet,
three sample times and the ordered acceptance mask for all 11,008
single-byte substitutions. C++ and Fledge accept 5,528 inputs with
rolling value 689986326. Each accepted packet re-encodes exactly.
Additional tests cover truncation, trailing bytes, maximum packet size,
local assets, part counts, catalog size, unsigned ticks and embedded NUL.

Stage the package and replica_prefab_test, replica_guest_test,
replica_authority_test and ecs_replica_test with imports in cases.fdg.
Pinned 7e23e18aa9 passed 41/41 with fledge test cases.fdg and 41/41
with --feature float. Interpreter passed 5/5 with --filter "replica prefab".
Initial checks rejected a u32 local and misplaced imports. The tick remains
u32 in the record and uses a long local, imports precede declarations.

## Time

Use the first test body as main with _example and print elapsed after
the loop. Build that isolated program with --release. Each probe encodes
and decodes 10,000 varying clip ticks with sum 49995000. C++ Release
took 2637, 2676 and 2674 microseconds. Fledge Release took 1053, 1092
and 1050 microseconds. JIT took 4242 microseconds once. These numbers
cover playback serialization only.
