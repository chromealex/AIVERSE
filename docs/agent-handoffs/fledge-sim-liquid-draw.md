# Fledge: the surface of LIQUA on the screen

Area sim of the move to Fledge, 2026-12-29. engine/fluid, part 3 of 3. Not connected: `GameLiquids`, `demos/liqua-optics` and the tests move later.

## Done

- `liquid_draw.fdg`: looks, the picture with the particles, targets, balls or a mesh, thickness, the filter, the composite. The owner gives the texts of the shaders.

## Checked

- Old and new against a device that writes down every call and refuses some: equal, five seeds, 1,300 runs in fixed point and float; nothing is left on the device.
- `fledge check` and `fledge test`.

## Not run

Pictures on a real GPU, the whole engine and test suite, macOS, iOS, Android, Windows, WebAssembly.

## Left in engine/fluid

What needs the World of C++ (`stepVolumes`, files of the ECS, `liquaSpawn`, zones, `LiquaLatticeEcs.h`): with the move of the ECS.
