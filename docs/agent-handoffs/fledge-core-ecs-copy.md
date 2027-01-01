# Late registration and independent ECS world assignment

Base a3b96dceb2, registration 2f0b179878, implementation 99f92111f6.
Last shared progress was 31.4% switched and 59.3% written.

## Scope

This replaces the setup sealing restriction in fledge-core-ecs-registry.md.
A snapshot now retains column and singleton membership, the allocator,
the destroy callbacks, change journals and mode. Serial numbers distinguish
later instances even when a name was removed and registered again.
Restoring an earlier snapshot retires extra entries. Restoring a newer
one brings its exact handles back. Type IDs remain local to the type table.

engine/fledge/ecs_registry.fdg exposes bind_component and bind_resource
for modules that need access in other worlds. Keep their typed key and
use column or singleton after copy_from. A different key with the same
name cannot retrieve the stored value. Resolve keys on the owner thread
before jobs are launched. Direct handles into the destination must be
reacquired after assignment. Snapshot and copy operations require registered
pools and resources. A raw pool created outside the registry is outside this
contract.

copy_from builds a fresh inventory before replacing the destination.
It copies pending destruction, allocator and journal state, and shares
the source type table. Deep worlds clone values. Paged worlds share the
kept pages and singleton boxes and own their mutable dense rows. Imported
pages and links keep their IDs. New IDs start after the source counter.
clear drops membership and allocator data and retains the snapshot mode.
Call clear when retiring a live copied registry and release held snapshots
so sharing counts track the remaining owners.

## Parity

Compiled tests/fledge/compare/old_sums/ecs_copy.cpp as C++20 with -O2 and
NEMI_NUMERIC_FLOAT=0 and 1 against engine/core/ECS.h. The output was
byte-identical. Both snapshot modes restored late values 3 and 4, then 33
and 44 for a replacement under the same name. An unrelated destination
returned to 9 and 8 after assignment and restoration. The paged copy
shared two resources and the deep copy shared zero. A 600-row divergence
probe restored destination values 0 and 200 while the source kept 100,
then released all shared pages and resources.

tests/fledge/modules/ecs_copy_test.fdg passed 10/10 under fledge test
and --interpret in both numeric modes. The registry suite passed 11/11
and the journal suite passed 9/9 per mode. Counts include dependencies.
No full build or performance claim. The header stays outside Ready.
Remaining differences include owner audit and swap semantics, native
exception handling and eager materialization of live dense rows on copy.
