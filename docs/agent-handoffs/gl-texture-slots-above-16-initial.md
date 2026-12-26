# Smooth terrain is no longer black on OpenGL

Branch `fix/gl-texture-slots-above-16`, base `main` at d041688cf1. Test commit 5f458eb049, fix commit 990fcdb136.

## Problem

`GfxGL::setTexture` returned without a message for slot 16 and above. The limit came with the independent samplers in b945c6a6c2 (2026-11-18). The terrain shader binds slots 16 and 17 (detail normals and detail materials), 18 (height map for traced shadows), 19 and 20 (baked light), so on OpenGL these samplers read an empty unit. With `terrain.style` `smooth` the ground was black.

## Change

Both bind functions and the unit cache use `kTextureUnits = 32`. GLES3 and WebGL2 guarantee 32 combined texture units, GL 3.3 guarantees 48. The limit of 16 applies to the samplers one fragment shader may use, not to the unit numbers.

`gl_state_cache_gpu` draws with textures in slot 17 (`setTexture`) and slot 31 (`bindTextureView`).

## Evidence

Linux x64 gcc, Mesa GLES: the test fails without the fix and passes with it. Windows x64, OpenGL on an NVIDIA GPU: 35 sample games, screenshot after 600 frames, compared with Vulkan. Without the fix `frostcrown`, `metaltide` and `starfall` have black ground; with it they match Vulkan. The other games look the same before and after. Android arm64, `starfall`: Galaxy S7 (Mali-T880 MP12) and Lenovo TB-X306X (PowerVR GE8320) show black ground without the fix and textured ground with it, no crashes. The frame time on the S7 stays 16.8 ms. On the Lenovo tablet it was 16.7 to 17.1 ms and is 16.7 to 19.2 ms on the second launch: the ground is now really textured, and the adaptive quality did not always step down in that time.

## Not run

The full test suite with this change, web, macOS, iOS, the Mac quick gate.

## Next step

Review; squash into main.
