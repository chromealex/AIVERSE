# NEREID spectral sea, 2026-12-22

Branch `feature/aiv661_nereid_spectral_sea` from `5.1.0` at 339f4f4909. Guide: `docs/nereid/spectral-sea.md`.

**Why.** The project owner asked for the sea of the GENESIS planet viewer inside the engine, so that NEREID draws the same water:
wind waves of every length instead of six sines, surf, the view from under water.

**What.** `"waves": {"mode": "spectral"}` on the one `infinite` body of a world. `NereidSea` is the picture and knows no scene;
`NereidSeaScene` hosts it for `Renderer3D`; `WorldScene` and `GameView` call it. Scenes without the key take the same path as
before. The viewer keeps a thin layer over `NereidSea`, so there is one sea to repair.

**Decisions.**

- Presentation only. Buoyancy stays on `WaterWaveComponent`; `heightAt` is for cameras, spray and sound.
- One GLSL body per shader, rewritten for Metal by `PortableShader.h`, instead of a second copy by hand.
- The spectral body gives `NereidUnderwaterView` no absorption: the sea draws the water before the eye itself.
- The transform goes four points at a time, and the small levels come from a sheet of an eighth: half the passes of the first cut.

**Traps found.**

- Vulkan binds a declaration, not a name: `sampler2D tex0,tex1;` shares one binding. `portableGlsl` splits such lists.
- A fragment `in` must be told from an `out` by its own word, not by the stage. Metal compiles the mistake and draws white water;
  `ecs_nereid_spectral_sea_test` now looks for the copy of the inputs.

**Open.** Phones are not measured. Wakes and rings of `NereidRippleField`, authored water colours and currents are not drawn on
this sea. No lakes or rivers.

**Checks.** See `docs/features/nereid-spectral-sea.json` and the numbers below.
- Metal, M3 Ultra, arm64 Release at 3fe7edcb9d: `nereid_sea_renderer` and `ecs_nereid_spectral_sea_test` passed; stills from the
  beach, from above and from under water looked at; best frame 4.0 to 4.8 ms (the machine was shared) against 1.3 to 1.6 ms with the wave mesh.
- Linux: GLES 3.2 and Vulkan on software rasterisers, with the earlier NEREID tests: `docs/evidence/nereid-spectral-sea-linux-20261224-1.json`.
- Linux, whole CTest at 3fe7edcb9d (gcc 13, Release): see the pull request; `aiverse_net_tests` needs IPv6, which that machine lacks.

**After PR 663.** ceac801f8d: where the heights the host gives show no water up to the horizon of a kilometre, the sea neither moves its
waves nor draws. `nereid_sea_renderer` checks it. Settling and the bed survey now go before the waves, the pictures are the same.

**From orbit, 6cec4c62c9.** Where a pixel holds many sheets of waves, their mean is taken: the coarsest level has a pattern and wove a
cloth over a far sea. The haze is counted to the round sea, not to the chord of a coarse mesh. A plane is as it was.

**Under water, 92c2aa3b35.** The glow of the water is set by fourteen NOAA photographs (GENESIS viewer): bluer, brighter up than down.
Below 1200 m the surface is not drawn unless the water is thin.

**Icebergs, eab5a7db56.** Where the bent ray leaves the picture, the wall straight behind the water stands for the one it would meet.
The net of light lies only on what is turned to the light.

**Waves and the run of the wind, 5d7e5e69bc.** `NereidSea` keeps beside the bed how far the wind runs over water (`open(place)`): a pond and a
lagoon only ripple, surf breaks where the open sea arrives. The bed texture is RGBA32F. Metal at 569572e7d0: both looks right; after it only
the fade of surf round islands was widened.

**Ice, and the surface from right beneath it (after PR 668).** `SeaHost::ice` joins the run of the wind: every way over water loses
`exp(-metres*share/300)` in ice. The figure is chosen, not measured. It is known in cells of 512 m and 2 km and asked again in turn, 128
places a frame. Sectors behind the eye are dropped only where the view meets the surface farther away than the waves carry the water:
from 0.9 m beneath a sea with 17 m/s of wind 8 views of 24 had holes, now none. Such views draw up to all sectors.

**The bed costs nothing once known.** On a Galaxy A05s the survey of the bed took 12 ms of every frame, needed or not. Now the levels take
turns: one a frame when nothing is new, more while something is, up to two milliseconds. With the test's
ground on the Linux machine 1.0 ms became 0.02 ms, and the same waves are known after as many frames. NOT yet measured on the phone.

**Teeth in the surf.** On a shore aslant to the mesh the front of a breaker, an eighth of a wave, fell between the points of the mesh and stood
up in single triangles; the height of the surf also followed the cells of the sharp bed, and land of some metres beside the line cut it off.
`seaMove` now takes the slope of the bed and widens the front (`seaFront`). Breakers are lower (0.8 m at most, was 1.15) and foam is white, not grey,
after a photograph of the shore of Paphos: heights chosen by eye, not measured. `nereid_sea_renderer` counts short pieces of raised water: 141, was 543.
A host that calls `seaMove` itself passes one more argument.
Metal, arm64 Release at 61c19024 with the same sea sources: `nereid_sea_renderer` and `ecs_nereid_spectral_sea_test` passed, 4 short pieces, stills looked at.

**Run-up.** The owner asked that waves roll out on the shore. The surf ended at the line of the still sea, over sand with a constant strip of foam. Now
`seaSwash()` carries each wave on up the sand and back (guide, "Run-up"). The sea's mesh is only the carrier there: the pixel is worked out for the ground
seen behind it, because the bed around the eye has cells of 2 m and a film of centimetres would sink into the drawn sand in patches. Heights, times and
the share of wetness are chosen after look and common measure, not measured. Fronts stood too close on usual sand, `kBeach` .017 became .035.
`nereid_sea_renderer`, "up the sand", checks that sand under the reach is wet, that water moves on it and that dry sand keeps its picture.

**No pane before the shore (Dec 26 2026).** Seen from 4 to 40 cm over the sand the mesh that carries the run-up came down from the bank in flat facets and was
shaded as water in its own place. The fragment now moves to the meeting of the ray with the still sea (`calm`), and the edge against the ground is covered by the pixel.
Looked at in the page of the SDK (WebGL, software) at 22.054051 S 48.057247 E from 23 cm, and with `genesis_sea_stills` old against new on GLES 3: the pictures of a beach
from 12, 1.6 and 0.35 m and the heights are the same. Not run: `nereid_sea_renderer`, Vulkan, Metal, a real GPU.

**The film under a low eye (Dec 26 2026).** An eye 7 cm over the wet sand lay below the carrier of the run-up and looked at bare sand under it. Where the sand is lower than
such an eye, the carrier now stays between the two; a ray that meets the ground before the still sea, or looks up, draws no water. `vSand` runs from 0 to 2, above 1 on dry land.
Stills old against new at 12 and 1.6 m and the heights are the same; the 18 checks of the bed in the SDK (`tools/world/sea_beds.py`) pass. Not run locally: `nereid_sea_renderer`, Vulkan, Metal, a real GPU.

**A settled bed asks 256 places again (Dec 28 2026).** `nereid_sea_renderer` failed on main with "the bed is learnt a little at a time and then left in peace".
e1eb91bc5e added 48 probes a frame in the two levels by the eye on top of the 256 places asked in turn: 304, the limit of the test is 256. It is no matter of Metal:
software Vulkan and GLES 3 fail with the same figure. 73962f81c6 on `claude/project-thread-42bkbe` takes the probes out of the 256 (`NereidSea.h`, `kAsks`, `kProbes`);
the turn through a level takes 79 frames, was 64. No API or save format changes. C++ stays: a fix in the language of its file.
Linux x64, gcc Release: `nereid_sea_renderer` (lavapipe) and `nereid_sea_gles` (llvmpipe) fail before and pass after, all their checks, 256 places a frame, bay and pond known
after 254 and 255 frames. NOT RUN: Metal, Mac quick, a real GPU. Next: `nereid_sea_renderer` on the Mac.
