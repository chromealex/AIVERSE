# Softlock check: a vault to break and repair

A small GameCore map: a key, a grille that falls behind the player and a vault. The page starts with a dead end that the
engine finds itself: step on the red plate without the key and the grille locks the player in. Three buttons repair the map, a
click on a wall or the floor edits it, and every change is checked again. "Play it" lets a hero walk the reported steps
in the running game, into the trap or to the treasure.

`Vault.h` / `Vault.cpp` hold the map, `softlockModel` + `checkSoftlock` (docs/softlock-check.md) and the walking hero without a
device; `View.cpp` draws them with the engine's renderer. Logic test: CTest `softlock_demo`. Frames of a scripted run:
`aiverse_softlock_demo_native PREFIX shot:stuck 3=1 wait:60 shot:locked` (widgets 0..2 repairs, 3 play, 4 start over, 5 cell
`z * 20 + x`). Build, check and publish the page: `demos/shared/README.md`.
