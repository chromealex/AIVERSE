# Configuration of linked native modules

Implementation 1df8658658.

Base 925cd2ec19. Last shared measurement 31.3% switched, 57.7% written.

## Scope of Ready

Native.h and Native.cpp are covered for direct Fledge registration.
C++ callers still include and link them. Keep both until those callers
move. No C++ or build changes.

- NativeModule and NativeModules declarations map to game/native,
  native_registry, native_system, native_views and native_code. The
  project_modules admission pass checks rules, ids, command ranges,
  duplicates, config shape and registration consistency. It flushes
  each setup and schedules deferred ticks in project order.
- See [Probe](fledge-world-native-probe.md) for variable state maps,
  rule libraries, filters, command dispatch and Lua status. See
  [Ledger](fledge-world-native-ledger.md) and
  [commands](fledge-world-native-commands.md) for typed resource
  bindings, mixed stores, tick access and audits.
- [Field editing](fledge-world-native-edit.md), [linked versions](fledge-world-native-code.md)
  and [relinking](fledge-world-native-relink.md) cover field declarations,
  offers, adoption, active version, scene bodies, bounded views, inspection
  and writeback. The Fledge rule library table replaces openNativeLua for
  compiled scripts. A project supplies typed callbacks and trusted linked
  versions. The twin interpreter supports its documented Lua subset.
  General Lua libraries, arbitrary Lua scripts and external binary loaders
  remain outside this API. Existing C++ factories require porting.

## Live configuration

Native.cpp load registers a 64 KiB native:<id> owner, validates JSON
objects and probes a copied NativeState. game/native_registry.live_config
binds this contract to a legacy entry. The callback receives detached
scalar and array maps, previous and next config nodes and a migration
flag. Only accepted installations update the borrowed maps in place.
A project may close over read-only dependencies. During validation it
must avoid side effects outside the supplied copy. config_owner constructs
the corresponding handler for a linked revision.

Simulation.cpp loadState iterates the ordered liveData_ map. match_run
now restores keys in this order so code precedes native configuration.
Archive preflight selects each configuration owner from the incoming
version history without modifying the recipient. The original owner
is used before the first code change. Restore passes migrate=false.
Existing fixed-shape validators such as Pulse keep their stronger field
checks. Open legacy stores can legitimately lose initial keys.

Native.cpp hashState and serialize order entries by declaration, then
scalar and array keys by name. game/native and native_fields preserve
the module id, version, canonical config, command and both ordered maps.
A changed configuration must match the folded command history.

## Evidence

Pinned interpreter tests/fledge/modules/native_config_test.fdg passed
3/3 fixed and 3/3 float. Cases cover duplicate registration, invalid and
oversize payloads, callback refusal after changing both probe maps,
successful migration, shared rollback and disk restore in both directions
across two revisions with disjoint accepted values. A substituted canonical
configuration changed the checksum. Even with that checksum recomputed,
the archive was rejected without changing the recipient. The original
loaded and reserialized byte for byte. The first test draft used vector
equality, which the compiler rejected. It now checks every byte.

Additional fixed checks passed native relink 2/2, legacy load 4/4,
native code 3/3, static code 3/3 and native registry 5/5. No CMake
build or C++ execution in this stage. Next migrate the remaining
application callers before removing the original interface.
