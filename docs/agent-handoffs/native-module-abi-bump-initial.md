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
