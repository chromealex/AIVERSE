# Voxel GameCore in headless twin diagnostics

Implementation 2d572d4425.

Base `25ba69f6bb`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

`apps/headless/main.cpp:41–43,845–876` constructs GameCore for both
`game` and `voxel`. The actual host depends on the rules. With a
gridless voxel world `engine/game/GameCore.cpp:67–69` returns after
host setup, before the native module load at line 284. The runner at
`engine/livepatch/LuaTwinParity.h:147–149` enumerates loaded module IDs.
This matters even when no Lua files are present.

`engine/fledge/game/headless_twins.fdg` now passes the manifest module
to the existing project setup and accepts both GameCore names. In the
no-source branch it gets missing IDs from the initialized game. Actual
twin-file detection and refusal are unchanged. Without any compared
twin the CLI still returns 1 and reports `ok=false`.

Before the correction the new `tests/fledge/modules/headless_twins_test.fdg`
case failed with ticks 0, missing income and a GameCore refusal. Now a
one-layer voxel world runs one tick with no loaded modules. Using the
same manifest with a grid lists the loaded income module as missing.
Pinned `fledge check` passed. In both fixed and float modes, pinned
`fledge test --interpret --filter "twin baseline"` passed 4/4 and the
`headless rules report native twins` filter in `headless_rules_test.fdg`
passed 1/1. This was a source comparison and interpreter regression.
No native build, Lua execution or long match. Next compare the JSON from
both executables on a voxel template in the regular integration run.
