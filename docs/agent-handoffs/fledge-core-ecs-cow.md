# COW transitions, component insertion and shared ownership

Base 5c68625bb9, plan 62bd9857de, code and tests c6ef6a6f92.
Last shared progress was 31.4% switched and 59.3% written.

## Runtime contract

engine/fledge/ecs_registry.fdg now exposes enable_cow(r, on) as a fallible
operation. All existing callers propagate or inspect its result. Mode changes
prepare values in ascending type order. Only after every requested component
and shared singleton can be copied does the owner publish the new storage.
Disabling COW never copies unique singleton values. bind_component_conversion
and bind_resource_conversion accept a fallible constructor for this change.
It must treat the source as const. The ordinary snapshot copy constructor
remains infallible. Do not retain mutable borrows over a mode change.

engine/fledge/ecs_world.fdg keeps separate counts for retained page caches
and holders of an entire clean pool. Repeated captures of an intact pool
share the same Kept value. The first write drops whole-pool ownership on
that side, while clean pages can still be reused. Release each capture once.
A failed try_put cannot leave a phantom row. append_sequential checks the
next contiguous entity before evaluating the constructor. This operation
is for detached presentation pools, including copies of earlier rows.

## Checks

Built and ran tests/ecs_cow_exception_test.cpp and
tests/ecs_cow_snapshot_test.cpp directly with Clang C++20 -O2 and
NEMI_NUMERIC_FLOAT=0 and 1. Both passed in both modes. The original
sequentialAppend function from tests/game/scene_history.cpp also passed
as an isolated C++20 test linked only to the headers.

tests/fledge/modules/ecs_cow_test.fdg passed 14/14 per mode under fledge
test and --interpret. Includes failed legacy and paged inserts, the 256-row
boundary, nonzero defaults, failed component conversion, rejected singleton
detachment with another prepared singleton, unique resource conversion,
two-sided pool counts, 600 rows prepared for parallel writes, 800 rows
with names and recycled indices and detached sequential appends.

The registry test resets its copy counter immediately after conversion
as the original C++ probe does. Regression totals per mode including
dependency checks were 11/11 for registry, 9/9 for journal, 10/10 for
world copy and 8/8 for audit. Copy and audit also passed under --interpret.
No generated bridge, full rebuild or performance measurement in this stage.

## Remaining scope

No Ready claim for all of engine/core/ECS.h. The managed standalone paths
above are exercised. The source still permits foreign thread calls into an
audit and lazy reads from a packed pool. Fledge uses owner-only callbacks
and eagerly reconstructs writable arrays for a copied world. Snapshot copy
constructors cannot report arbitrary C++ exceptions. Check these boundaries
and integration with generated users before switching the header.
