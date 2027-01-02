# Restoring the shared cold region schemas

Base `0a2490e66e`, plan `41de442103`, implementation `f3e4bbbe97`.
The last team progress measurement before this stage was 31.4% switched
and 59.5% covered.

## What changed

`game/region_cold_archive.fdg` installs the resource, marker, optional
anchor and consistency check from `registerRegionColdState` in
`engine/mechanics/world/RegionColdStore.h`. Registration uses the existing
persistent ECS registry, dense pool codec and region position codec. A
callback resolves the current controller in case a host replaces its world.
The host supplies stable identities and the ledger separately. An absent
resource stays absent across a save and is created when a group parks.
Plans check the typed registry key before trusting an update callback.

Full matches use their existing transaction around all schemas. The isolated
reader keeps the marker and anchor pools and restores them and the resource
on read or validation failure. As in the original, hosts choose the anchor
schema during setup and must provide the appropriate position reader.

## Native comparison

The small C++20 probe in `tests/fledge/compare/old_sums/region_dormancy.cpp`
instantiates the original registration with `PersistentEcsRegistry` and
the real ECS world. Compiled with Clang -O2 and NEMI_NUMERIC_FLOAT 0 and 1.
The existing fixed archives provided integer ledger and identity functions.
The anchor codecs were compiled in each tested mode. Both native runs exited
successfully with the same linker warning about reducing common data alignment
from 0x8000 to 0x4000.

| Persistent schema and state | Bytes | Fixed FNV-1a 64 | Float FNV-1a 64 |
|---|---:|---:|---:|
| No anchor, absent | 94 | 10672117073910910835 | 10672117073910910835 |
| No anchor, parked | 168 | 421412883037212229 | 421412883037212229 |
| No anchor, marker 2 | 168 | 421409584502327596 | 421409584502327596 |
| Anchor, absent | 146 | 18434234477075335240 | 18434234477075335240 |
| Anchor, parked | 252 | 13258038682284052398 | 18175416543365590326 |
| Anchor, marker 2 | 252 | 2477690046755728139 | 7423385137895907659 |

Both implementations rejected marker 2 in the named cold consistency
validator and preserved the previous valid marker. Fledge also checked
truncation, missing identity, absent position, world replacement and a plan
from a different typed registry. The nonzero anchor distinguishes the modes.

The `region dormancy` filter on `region_dormancy_test.fdg` passed 5/5
in each of fixed and float under both JIT and interpreter. The separate
`region cold` filter on `region_cold_test.fdg` passed 2/2 under JIT in
each mode. No full build or land was run.

## Readiness

The [archive](fledge-actors-region-cold.md), [group transitions](fledge-actors-region-dormancy.md)
and shared persistence registration cover the header and its public
operations. It is listed as Ready pending caller migration. Keep the C++
header until those callers move. Next is the separate lifecycle scheduler
in `RegionLifecycleRuntime.h`. The specialized actor save registration
remains in place.
