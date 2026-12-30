# Headless project module registration

Implementation 3854d92624.

Starting revision `342a91834f`. The stage started at 31.3% switched and
57.0% written according to `python3 tools/fledge/progress.py`.

## Comparison

* `engine/game/Native.cpp` validates every entry before running setup and
  appends per-module ticks after all installers in declaration order.
  `game/project_modules.fdg` now separates those phases. It uses the rules
  reader for integer and simulation-number checks on command ids. An
  exponent can no longer bypass game data validation through an f64 cast.
* `engine/game/Native.h` supplies the four operation flags. The shared
  `game/core_access.fdg` declaration now accepts those flags.
  `game/native_system.fdg` applies the fallback and ordered NativeStore
  access of tickDependencies to legacy ticks. Supplied dependencies stay
  narrow. The declarations for the income live module, configured resource
  goals, wave rules, demo commands and workshop actions follow their
  corresponding C++ definitions and `NativeSystem.h` binding paths.
  The access labels are local metadata and never enter a save.
* `game/native.fdg` and `game/gather_views.fdg` enforce the viewer seat,
  root object, depth, node count, key, string and serialized size limits
  from viewSnapshot. Local inspection merges separate reports so an earlier
  component stays authoritative. Gather still checks the entity generation.

## Checks

Pinned `fledge test --interpret --filter "native system"` passed 5/5 in
fixed and 5/5 with `--feature float` in
`tests/fledge/modules/native_system_test.fdg`. The fixture adds Income
and Idle to the actual Gather map to check order, access and save reload.
The declaration test initially requested a missing hero and now names
the map's observer type. The compiler also caught shared JSON array
initializers in the size test, now built per element.

Fixed interpreter regressions passed for core access (6), project systems
and module lists (2), mod tick (3) and Gather views (1).
Staging through `tools/fledge/build_battle.py` followed by `fledge check`
passed on Bunker Wars with project_native, project_ai and its installer
test, and on Gather with the engine project_native, its project_server
override and the views test. No native binary or full suite was built.

## Remaining scope

No Ready entries for NativeSystem.h, Native.h or Native.cpp. The tested
projects use explicit Fledge owners. Arbitrary create and encoded factories,
Lua initialization, native ABI replacement and general scene hooks still
need their own coverage before retiring those files. Next verify the staged
hosts in the full integration run and test additional typed archive codecs.
