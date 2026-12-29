# fledge-clients, stage 17: what the demo anatomy-fps-spas makes at its start

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `demos/anatomy-fps-spas/fledge` is a library of its own, `nemi_anatomy_fdg`: pictures, sounds, shapes and models, the yard, surfaces, and
  how a weapon from a file has to stand. `tools/fledge/generate.py` makes it with the others.
- `Drawn.h` and `Drawn.cpp` turn it into models, pictures and sounds of the engine. Seven headers of the demo are gone.
- Shapes were not taken from `engine/fledge/shapes.fdg`: its boxes and cylinders have bevels and other corners, so the demo would look different.

Results (Linux container, x64):

- Pictures are the same bytes as from the C++ before; corners, triangles, parts, nodes and materials of 18 things, the ground, the yard and
  the three slabs that break are the same, but for one corner that differs by 3e-8. Samples of sounds differ by at most 1 of 32 000.
- Frames of six scripted runs against the program before, software renderer: not one pixel differs (in the ragdoll run 8 did once, and none when it was run again).
- The six scripted runs go to their end and pass.
- `fledge_anatomy` passes.
- Faster but for the sounds, see `docs/fledge/clients.md`.

NOT RUN: `nemi_tests` as a whole, the full build of the merged tree, a real GPU, VIVID actors in the demo (their files are not in the
repository), a weapon from a file, MSVC and MinGW, macOS.

Next: shots, armory, poses, ragdolls and the way enemies walk in the same demo; then the other demos.
