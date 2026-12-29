# fledge-clients, stage 20: pictures of the small web demos

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- New library `nemi_demos_fdg` in `demos/shared/fledge` (target `nemi_demos_fledge`, code `demos/shared/fledge/generated`): the pictures of
  the 11 scenes of `mechanics520`, of softlock, transmute, melting, soft-ground, world-servers, contact-sound, sound-rooms,
  mechanic-composer, neural-materials and the stand of sprite-grid; shapes, paved place, ground. The demos call it and draw the list.
- The ground (`hills.fdg`) uses value noise of the package `noise`, as `Stage.h` did on the shared branch since the old noise of grass is gone.
  Heights and colours are the same as there. Slopes come with the noise now: before, four more heights for each corner made the start of a
  demo 100 ms longer. Normals differ by 0.0007 in the mean, 0.024 at most.
- `generate.py`: the guard against code without bare loops is only for libraries of more than a million bytes.

Results (Linux container, x64): old and new demos built side by side, their lists written out every frame. 33 runs of the 11 scenes with random
buttons and nine scripted demos: no difference in solids and shapes above 6e-6, but for two pictures of 16 500 in which a thing starts its way anew a frame apart.
Last frames of eight demos are the same within 1 of 255. `fledge_small_demos` (GCC and Clang), `mechanics520_lab` and
`nemi_mechanic_composer_demo_tests` pass. Times are in `docs/fledge/clients.md`: a quarter less for the scenes, the rest the same.

NOT RUN: `demos/shared/build.sh` (no Emscripten here), so no web page was opened; `nemi_tests` as a whole, the full build of the merged tree, a
real GPU, MSVC and MinGW, macOS. ecology, grown-trees, sprite-grid and the program of mechanics520 were only compiled, as they have no native
target. The published pages stay as they are until the next publishing of demos.

Next: texts of the lab scenes, ecology, xr-room, then the examples.
