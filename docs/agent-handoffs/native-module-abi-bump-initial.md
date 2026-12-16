# Native modules: C ABI version 2 after the gameplay hooks were removed

Branch `fix/native-module-abi-bump`, base `main` at affc2c4b13. Code commit 922179f8a3.

## Problem

`NativeAbi.h` says to raise `kNativeModuleAbi` when the virtual interface of `NativeModule` changes. c9f5d38fc4 (E4.2)
removed eight virtual functions between `filterCommand` and `sceneBodies`; the number stayed 1. `sizeof(NativeModule)`
did not change in that commit, so the layout check does not see it.

Affected: libraries built from main between 3835d6acd6 (E4.1) and c9f5d38fc4. Libraries built before E4.1 have
another `sizeof(NativeModule)` (E4.1 added `tickAccess_`).

## Change

`kNativeModuleAbi` 1 -> 2.

## Evidence

- Reproduction, Linux clang, fork branch `debug/native-abi-repro` (the test library keeps the eight functions):
  - ABI 1: the library is accepted, the host calls `viewSnapshot`, the module runs `upgradeOrder` (https://github.com/VirtualMaestro/AIVERSE/actions/runs/49771285990).
  - ABI 2: refused, `native module ABI version differs` (https://github.com/VirtualMaestro/AIVERSE/actions/runs/49771294285).
  Both runs are red by design: the test expects its library to load.
- The fix, Linux gcc and clang: `livepatch_hot`, `livepatch_native`, `mods_logic` pass (https://github.com/VirtualMaestro/AIVERSE/actions/runs/49771300261).

## Not run

macOS, the Mac quick gate, the full CTest. `livepatch_hot` does not exist on Windows.

## Next step

Review; squash into main.

### Main sync, 2026-12-16

Commit 6790c027370c42b33db9eb29999ea989ee5b7c99 brings main cec3f65ba5 into
a2ef8e8f12efecc7255d18c115278131bc0e66f6. Verified that docs/agents/feature-policy.json
and docs/devlog/systems.json preserve the PR records and add the PhysicalSky
entry unchanged. Regenerated docs/devlog/live with python3 tools/site/build.py
feed. The site check passed 294 entries with no errors. The partial compliance
audit against origin/main passed. No runtime edits were made to resolve conflicts.

The earlier loader probe applies to a2ef8e8f12. The larger Linux x64 GCC job failed the PULSE first-checkpoint test, tracked separately in #620. No loader source or ABI change in this sync.

Before integration, verify strict readiness, CI and the Mac quick gate against
the current merged tree.
