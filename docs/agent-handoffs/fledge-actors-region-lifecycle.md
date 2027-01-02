# Scheduled region activation and guarded retries

Base `e22fdd0e63`, plan `0fddad6178`, implementation `33439163d6`.
The last team progress reading was 31.4% switched and 59.5% covered.

## Runtime

`game/region_activation.fdg` owns the bounded ordered queue and schema 1
archive. Actor saves now delegate that section to the same codec.
`game/region_lifecycle.fdg` registers the resource and ledger, the older
ledger reader, stable identities and shared cold schemas. A host supplies
its structural barrier registration callback and current runtime. Admission
declares its reads. Typed visitors enumerate entity references, including
collections, in both directions. Stale generations do not pin live groups.

The scheduler calls the [shared controller](fledge-actors-region-dormancy.md)
in either pause-only or guarded mode. No work is allocated by the scheduled
function when no requests are pending. A rejected head stays queued,
prevents later cells from running and uses the current tick on retry.
Cancellation never increments the applied count.

## Native comparison

`tests/fledge/compare/old_sums/region_lifecycle.cpp` used the real native
Simulation and its installed guarded system. The small Clang C++20 -O1 probe
used deterministic headers and engine archives from `257968fad3` together
because the Simulation layout has changed. The region headers including
RegionLifecycleRuntime.h are unchanged between that reference and this base.
The linker reduced common section alignment from 0x8000 to 0x4000. The probe
exited successfully.

| Checkpoint | Pending | Applied | Live clock | Queue bytes | FNV-1a 64 |
|---|---:|---:|---:|---:|---:|
| Duplicate and replacement requests | 2 | 0 | 0 | 42 | 13924580776607942762 |
| External reference blocks | 2 | 0 | 0 | 42 | 13924580776607942762 |
| Live clock is behind | 2 | 0 | 0 | 42 | 13924580776607942762 |
| Park on tick 2 | 1 | 1 | asleep | 29 | 17840254187508221398 |
| Wake admission refuses | 2 | 1 | asleep | 42 | 211302400896992714 |
| Wake on tick 4 | 1 | 2 | 4 | 29 | 7984455483796628643 |
| Cancel twice | 0 | 2 | 4 | 16 | 2569603968896777606 |

The `region lifecycle` filter on `region_lifecycle_test.fdg` passed 3/3
in each mode under JIT and interpreter. Fledge also saved and restored a
blocked request, checked the 16-transition guard, overflow, absent resources,
legacy pause, queue capacity, malformed flags and duplicate cells.
The `plain ownership and residency` interpreter filter on
`actor_region_archive_test.fdg` passed 1/1 in each mode including the original
fixed save checksums. No full build or land was run.

## Remaining

Leave RegionLifecycleRuntime.h outside Ready. The host currently owns the
three resources across persistent saves. Bind these to the ECS registry
for independent world copies and copy-on-write rollback. Verify a snapshot
taken with a refused request, a retry followed by restoration, and resource
sharing on an idle tick. Existing actor ownership and gameplay decisions
stay in their current host.
