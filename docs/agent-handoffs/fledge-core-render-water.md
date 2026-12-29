# Handoff: the water of the renderer in Fledge

2026-12-29, lands in `claude/project-thread-85kgdi` in the commit that brings this file.

## Done

Four modules of `engine/fledge`, Fledge for Fledge, without a side in C++. They wait for a renderer in Fledge ("Ready" in `docs/fledge/core.md`):

- `mesh_draw.fdg`: a plain mesh that a scene draws and what makes it water (DrawItem of `Renderer3DItems.h`), when two ranges are one draw, the numbers of a draw.
- `water_rings.fdg`: rings in a picture, chosen by the processor or by the card, times of both, marks of rings that a tile cannot see (`Renderer3DRipples.cpp`, `NereidRippleAtlas.h`,
  `NereidRippleGpuSelection.h`, `NereidRippleGpuCull.h`, `NereidRippleFeedback.h`).
- `water_programs.fdg`: the programs for phones, the least one, the one with rings in a picture, the one with two mirrors; drivers that build them later.
- `water_draws.fdg`: the order of draws, tiles joined and left out, which program (`Renderer3DTransparent.cpp`).

The old C++ stays until the renderer moves.

## How to use it

In a picture: `water_programs.resolve`, `prepare_two`, `water_rings.prepare` before the passes; then `water_draws.render`. The owner of the shadow of the sun in pages gives `Others.paged`, and
says with `paged_waits` whether it may be asked: only without two mirrors, without rings in a picture and without `single`. After `paged` everything is bound as before it.
`tests/fledge/modules/water_trial.fdg` shows all of it. Notes for the log are in `Programs.said`.

## Results

- The old C++ (of 9e9efd7398) against Fledge on a device that writes down every call and sometimes refuses one: 3000 random scenes of 2 to 90 pictures, equal in all calls and in all counts. Metal,
  OpenGL ES, Vulkan on a phone and on a computer; all seven settings of the environment; GCC. The programs are in the project files, `fledge-core/water`.
- It found two faults of the first version: rings were culled with the simpler light, which reaches further, and a view without draws stopped the program.
- `water_draws_test.fdg` passes with recorded sums. For it `pretended_gpu.fdg` now takes calls that draw. The three tests of STRATA that use it pass as before.
- Time of the 3000 scenes: old 6.7 s, Fledge 5.2 s, with the same device that writes everything down, so these are no times of the renderer alone.

## Not checked

- Real graphics cards. The choice between processor and card by measured times was compared only with a card that is always slower.
- The branch of the old code that the web leaves out (rings in a picture): `begin` gets `pictures: false` there.

## Next

`Renderer3DSurfaces.*`.
