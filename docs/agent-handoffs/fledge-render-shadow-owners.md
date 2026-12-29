# Owners of shadow pages in Fledge

- New in `engine/fledge`: `shadow_owner.fdg`, `sun_space.fdg`, `shadow_draws.fdg`, `sun_pages.fdg`, `lamp_pages.fdg`, `page_rows.fdg`. They replace 13 headers, listed
  under "Ready, waits for its callers" of docs/fledge/render.md; the C++ stays until its callers move. What each file does: "Owners of the pages" there.
- Compared with the C++ of 71045111d8 by a program outside the tree on 1200 random games (counts in render.md): every call of the device, every number, the
  seats of lamps. Devices refuse now and then. Module tests pass.
- Hardly reached in these games: the end of the work allowed for leaves of a frame (6 times for lamps, never for the sun).
- Not tried: a real graphics card. Not measured: speed. Not built: the whole engine after this stage.
- Next: what the picture asks for (`SunShadowReceiverFeedback.h`, `VirtualShadowLocalFeedback.h`), the numbers for shaders (`SunShadowSampling.h`,
  `VirtualShadowLocalSampling.h`), `SunVirtualShadows.h`, `StaticSurfaceHistory.h`, `BvhWalkCycle.h`, `CameraRig.h`.
