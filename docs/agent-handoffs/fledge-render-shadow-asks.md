# What a picture asks of shadows, and shadows of scenes with their own shaders, in Fledge

- New in `engine/fledge`: `shadow_asks.fdg`, `shadow_sampling.fdg`, `scene_shadows.fdg`; `shadow_owner.fdg` gives its empty pages and table to others
  (`fresh_pages`, `fresh_table`). They replace 7 headers, listed under "Ready, waits for its callers" of docs/fledge/render.md; the C++ stays until its callers move.
- Compared with the C++ of 71045111d8 by a program outside the tree on 420 random games of each kind (scenes, suns, lamps): every call of the device, every wish,
  every number. Counts and the one difference by intent are in "What a picture asks for" of render.md. Module tests pass.
- With this all calculations and owners of `SunShadow*` and `VirtualShadow*` that need no renderer are in Fledge.
- Not tried: a real graphics card. Not measured: speed. Not built: the whole engine after this stage.
- Next: `StaticSurfaceHistory.h`, `BvhWalkCycle.h`, `CameraRig.h`, then `ModelCards`, `ModelMerge`, `ModelFiles`, `TreeModel`, `WindRig`.
