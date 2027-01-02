# Region resources in world snapshots

Base `7bc66b89ea`, plan `e2851df7c7`, implementation `7d66b167ce`.
The last team progress report before integration measured 31.4% switched
and 59.5% covered.

## Ownership

`game/region_resources.fdg` registers the activation queue, ledger and cold
store in the same ECS registry as the controller's components. The queue
copies its value rows, the ledger uses the existing copy operation, and
cold records own every component byte array in a detached copy. A copied
world can resolve the resources by the original typed registration keys.
The host must rebind its component and policy handles after replacing an
entire world, as required by the registry.

The scheduler reacquires borrows for each operation. A repeated request,
an absent cancellation and an empty tick only read the queue. Normal
transitions request write access to queue and cold store. Retirement must
use `borrow(r,true,true)` because it also writes the ledger. Do not retain
controller resource references across snapshots or loads. Archive reads
decode a fresh value before replacing or erasing an ECS resource.

## Native comparison

Extended the [guarded scheduler probe](fledge-actors-region-lifecycle.md)
in `tests/fledge/compare/old_sums/region_lifecycle.cpp` to take and restore
real SimSnapshot objects in both native snapshot modes. Clang C++20 -O1
with compatible deterministic headers and libraries from `257968fad3`
exited successfully. The region headers match this base. The linker again
reduced the common alignment from 0x8000 to 0x4000.

| Shared resources with the snapshot | Deep | Copy on write |
|---|---:|---:|
| Capture a refused wake | 0 | 3 |
| Repeat the request and cancel an absent cell | 0 | 3 |
| Wake at tick 4 | 0 | 1 |
| New snapshot and idle tick | 0 | 3 |

Native resource identities and Fledge registry counters agreed. Restoring
the refused wake recovered queue hash 211302400896992714. Its retry again
produced 7984455483796628643 and clock 4. Fledge also copied the registry
into a new world, mutated nested bytes in the copy, retired the original
entity, restored its generation and marker, loaded a changed portable
archive and restored the snapshot again. Persistent bytes retained their
original FNV after independent mutation and retirement recovery.

`region_lifecycle_test.fdg` with filter `region lifecycle` passed 4/4
in fixed and float under both JIT and interpreter. The separate
`region_dormancy_test.fdg` filter `region dormancy` passed 5/5 in each
mode under JIT. No full build or land was run.

## Readiness

The guarded and legacy scheduler, admission scans, queue persistence and
ECS snapshot handling now cover RegionLifecycleRuntime.h. It is listed
as Ready pending caller migration. Keep the native header until the
remaining consumers and fixtures move. A future host should register the
scheduler at its chosen authoritative tick barrier.
