# Squares of the screen for MACRO in Fledge

- `engine/fledge/macro_tiles.fdg`, `macro_sites.fdg`; `macro_screen.good_surface` is new. Called by nobody yet: headers in "Ready, waits for its callers"
  of docs/fledge/render.md. The renderer calls `take_room`, then `repeat_square` with the draws of its main picture (`Again`).
- Compared with the C++ of 71045111d8 by a program outside the tree: 30,000 random games of eight frames, the same 20 million calls and answers.
  Module tests pass.
- Not tried: a real graphics card. Not measured: speed.
- Left of MACRO here: what finds pieces for rays in models (`MacroSurfaceRayPieces.cpp`), bindings and sources of rays (`MacroSurfaceRay*.h`),
  `MacroSelectedCommands.h` (its pins of rays), `Renderer3DMacro.h`.
