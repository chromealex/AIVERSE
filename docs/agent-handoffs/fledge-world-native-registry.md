# Native registry and typed module state

Implementation f804d88c94.

Base `735a7a03c4`. The last shared progress measurement was 31.3% switched
and 57.2% written.

## Scope and comparison

- `engine/game/NativeRegistry.cpp` is ready for its callers. Like
  `NativeRegistrar`, `game/native_registry.fdg` appends batches in declaration
  order. Like `compiledNativeModules`, it returns a copy. Each match can
  assemble its own registry. Factory ambiguity matters only when a module
  requests that id, as in `Native.cpp`. Explicit registrations and the
  standard list both use `project_modules.attach_registered`. A staged
  project owns its declared overrides and supplies its real version from
  its installer. Zero in the adapter declaration defers that version check.
- `Native.h` queries return ordered ids, hook status and detached configuration.
  The persistent path leaves the archive payload to the ECS resource.
  Encoded modules project typed state into the original scalar and vector
  maps for hashing, archives and rollback. Decoding validates a detached
  candidate by re-encoding both maps before publishing it.
- `NativeSystem.h` resource creation and validation use `persistent_ecs`.
  Steps and direct commands follow the current resource across restores.
  Scalar declarations support pinned settings and bounded counters.
  The C++ cases in `tests/game/native_system.cpp` informed the history and
  ledger fixtures in `tests/fledge/modules/native_registry_test.fdg`.

## Verification

Filtered interpreter tests passed in fixed and float (4/4 each for
`native registry`). Checks cover registration order, copy isolation,
factory admission, archive bytes and hashes against legacy fields,
rejection of extra or oversized data, rollback, restored commands and
resource validation. Existing fixed filters passed 25 cases across native
systems, moments, legacy loading, dynamic modules, fields, dispatch,
module lists, project systems and module ticks.

In isolated source stages the generated Pulse tick test passed (1/1).
Fledge check passed for the Bunker Wars installer test and project native
module with project AI, and for Gather views and the Gather server override.
No native build, C++ test execution or full module suite in this stage.

## Remaining work

Keep `Native.h` and `NativeSystem.h` open. Check a concrete encoded caller
such as `examples/native/libraries/LibraryDemo.cpp`, the Lua opening hook,
viewer and inspector editing APIs, and project reload adapters before
claiming complete coverage. Retain the C++ sources until consumer migration
and the integration suite are complete.
