# fledge-engine — stage 42: the spectral sea of NEREID

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-19.md.

One Fledge text for all backends now draws the spectral sea: `sea_transform` (spectrum, FFT, sheets of the waves), `sea_foam`, `sea_waves`,
`sea_bed`, `sea_lens`, `sea_light`, `sea_surface`, and `sea_scene` with the programs and the air of `Renderer3D`. The GLSL in
`NereidSea.h` and `NereidSeaWaves.h` is gone, and `PortableShader.h`, which rewrote it to MSL when the engine started, with it.

A host with an air of its own gave GLSL texts (`SeaHost::place`, `air`, `lamp`, `murk`, `NereidSea::optics`). It gives compiled programs now
(`SeaHost::shaders`): a copy of `sea_scene.fdg` or `sea_even.fdg` with its air. `docs/nereid/spectral-sea.md` tells how. No such host is in this
repository but for the tests, which use `sea_even`.

Repairs on the way:

- Foam, the edge of the water against the ground and the net of light on the bed took derivatives behind a `discard` or a branch, where they are not
  defined. Now every pixel takes them first. Single pixels at a shore differ from the old picture for this.
- `nereid_sea_renderer` failed on `6.0.0` too, by the code: the test allowed 256 questions about the ground in a frame, and since the watch for new ground
  (e1eb91bc5) the sea asks 256 + 2*24 = 304. The checks after that line did not run. The test counts both now.
- One of them failed with the old shader too: land of 80 m at 3 km has to hide the water. Since 45b869883 the sheet tells only of a shore, and land that
  lies farther before the water hides it by its depth in the pass. The test had no depth there; it has it now, as a scene does.

Results (Linux container, Vulkan of Mesa in software), 12 views of 480 x 270, old and new:

- 6 are the same to the bit; in the others up to 3300 of 129600 pixels differ by more than 1 of 255, all at the shore.
- Against the old text with those derivatives taken for every pixel all 12 are the same: at most 1 of 255 in 2 of them, 0 in the others.
- `nereid_sea_renderer` prints the same numbers with the old and the new shader, but for the pixels of the surf (28181 and 28149).
- All programs compile and link in OpenGL ES 3.0 of Mesa.

Tests (same container, Release):

- PASSED: `nereid_sea_renderer`, `ecs_nereid_spectral_sea`, `compute_twin_catalog`; `nemi_game_view` builds.

NOT RUN: MSL on a Mac, a real GPU, GLES on a device, WebGPU, MSVC, the whole suite, Studio; a host with `murk` or a sheet outside the tests.

Next: models, lamps, MACRO, PRISMA and the rest of `Shaders.h`.
