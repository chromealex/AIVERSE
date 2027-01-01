# fledge-apps, stage 25: the moved parts are as fast as the C++ before

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-wizard.md, target `6.0.0`. The rule: a part that
moved must be as fast as before or faster. Stages 1 to 22 were measured again beside the C++ they replace, on the same random input.

What changed:

- `cells.fdg`: brushes write whole rows, layers are typed (`u8`, `i16`, 4 bytes) instead of bytes, a layer of another size is made in the
  memory of the caller, a map as letters no longer looks at the cells it leaves out.
- `pictures.fdg`: four channels at once (`vec4`), rounding without a call of the C library.
- `game_files.fdg`: the coder of sounds has no branches on the sound, and a start step is given up once its error is above the best.
- `picking.fdg`, `ground.fdg`, planet brushes: fewer checks and divisions; the grid of ground corners is one call.
- `BriefEditorMemory` (apps/editor/fledge/Call.h) for short calls that leave next to nothing: the memory stays until the end of the
  thread, on Windows until the end of the call.

Results (Linux container, GCC, -O3, the machine was building at the same time, so within about 10 %), before and now. Everywhere 0
differences:

| Part | C++ before | Fledge |
|---|---|---|
| Brush of radius 10 on a map, rectangle of 19 x 19 | 0.43, 0.30 us | 0.12, 0.08 us |
| Brush of radius 3 | 0.03 us | 0.06 us |
| Hill of radius 10, of radius 3 | 1.75, 0.15 us | 1.93, 0.22 us |
| Mirrored, turned map of 256 x 256 with detail 4 | 1.57, 1.52 ms | 1.57, 1.78 ms |
| Map of 256 x 256 to another size and back | 0.93 ms | 0.29 ms |
| Longer ramps, 256 x 256, a ramp in each ninth cell | 0.17 ms | 0.27 ms |
| 450 pictures: other sizes; turned ones | 68; 217 ms | 61; 160 ms |
| Sound of 20 s, stereo | 412 ms | 373 ms |
| Picture of 2048 x 2048 halved | 26 ms | 25 ms |
| Kits of controls (106 and 128 kits) | 5.90, 5.97 s | 6.07, 5.98 s |
| 216000 triangles under the pointer | 1.24 ms | 1.16 ms |
| Borders of regions | 0.86-1.07 ms | 0.86-1.03 ms |
| 6000 strokes on ground | 18.0-18.9 ms | 18.3-19.3 ms |
| Planet raised, smoothed | 0.22, 5.77 ms | 0.06, 1.47 ms |

Later: docs/agent-handoffs/fledge-apps-faster.md has ramps, names, JSON and small brushes after stage 43. Then still slower: the
turned map (0.2 ms on a click) and the smallest brushes (price of a call).

Not run: Studio itself, WebAssembly, MSVC, macOS, iOS, Android.

Next step: general algorithms of these files (packing of an atlas, sizes of pictures weighted by alpha, the coder of sounds) belong in
packages of Fledge, by pull requests to chromealex/fledge.
