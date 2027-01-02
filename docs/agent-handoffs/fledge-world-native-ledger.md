# Typed module installation and mixed resource auditing

Implementation a1d601cb67.

Base 08687676c9. Shared progress 31.3% switched and 57.7% written.

## NativeSystem.h

The header is ready for its callers. Keep the C++ file until those
callers move. In particular ProjectMechanics::viewerBodies forwards
to ProjectView.h and LibraryDemo.cpp supplies its own encoded payload.
These are project implementations. Neither was ported here.

- create uses game/native_system and persistent_ecs for the versioned
  resource, validation and commands on the restored owner. Accounting
  exercises both direct commands and command cards.
- encoded uses native_fields and native_system for detached candidate
  validation, re-encoding, snapshot restoration and optional custom
  hashing. The History test and the linked Strategy project use it.
- ported and configured use native_system.scalars for checked scalar
  declarations. game/native validates the exact ordered projection
  on load. The configured ResourceGoal installer uses read access and
  the mutable counter test covers both pinned and bounded fields.
- installer accepts project-owned ECS setup, script command access
  and optional viewer, snapshot and inspection callbacks. The original
  empty maps stay on disk with no implicit tick. game/native_views
  defines the transient body layout and dispatches observations through
  the current match. native_installer_test exercises all three callbacks
  after load, including spectator and seat checks. native_registry
  opens linked typed libraries before registration of compiled rules.
  native_probe_test checks the exact source digest of NativeLuaProbe.
  There is no Lua VM in these checks.

## Mixed audit

Before the correction the negative test could not see undeclared
Ledger changes. match_audit attributed all projections to NativeStore.
It now samples persistent resources with their registered codec, encoded
resources with their snapshot projection and actual legacy maps under
NativeStore. The access key for each Fledge type must remain stable.
No sample is taken outside the diagnostic path. Typed ticks retain
their declared stage, which access.include by itself does not copy.

The pinned interpreter passed native_commands_test 4/4 in fixed and
float. Each includes all 16 combinations of deep or shared snapshots,
typed alone or mixed with a legacy reader, compiled script state and
named zones from tests/game/native_system.cpp. The matrix checks the
four commands, costs, cooldowns, save format selection including 19
and 20, archive bytes, rollback, ten subsequent checksums, initial
state reset and attempted incompatible code offers. Both loaded and
original matches had zero access findings. Removing declarations
produced exactly the two expected findings. Native registry passed
5/5 in each mode including the History stage and resource audit.

Additional fixed checks passed for match audit (3), Strategy (5),
native systems (5), the workshop installer, ResourceGoal and Gather
views. No native build. Native.cpp and Native.h remain open. Next
check scene and inspector callbacks through a linked code swap.

Final installer checks passed 1/1 in each mode. The first test draft
unwrapped the setup callback's fallible result too early. Returning
the result directly corrected its signature. Fixed native views (4)
and native probe (6) also passed after installer registration.
