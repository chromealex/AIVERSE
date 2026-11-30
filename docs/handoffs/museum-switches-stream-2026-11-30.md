# Museum light switches over streamed halls — handoff 2026-11-30

Branch `museum/switches-stream` (worktree `/home/claude/wt-switches`), from `origin/museum/windows-assets`
ffbbe8d99. Build tree `/home/claude/build-switches` (Linux, Release, Ninja, physics + autoLOD on).

| Commit | What |
|---|---|
| 9092f1691 | Stage: switch bindings follow streamed models; generator names the streamed model |

## Bug

Owner's Windows/Vulkan walk (`/tmp/win-walk-2.txt`): every switch logged
`walk: switch <room>: emissive detail.gltf <node> not found` (NeonCube, range_Sign_vivid,
corridor_GuideStrip, lod_gallery_* …). Since content streaming each hall's detail lives in a
streamed model `detail-<hall>` (`detail_<hall>.gltf`), published after start and released / re-published
later, but `Bench::initSwitches` resolved the references once at start against the resident models only,
and the generator still wrote `"model": "detail.gltf"` for nodes it had moved into the hall files. The
switch toggled lights but the hall's LEDs/neon/signs never dimmed; the corridor rocker (in
`detail_materials.gltf`) never flipped.

## Changes

- `apps/renderbench/WalkSwitchBindings.h` (new, CPU only): binds switch emissive references
  (per-switch material copies of a node's materials, or a material name) and rockers to a model;
  `bind()` on start for resident models and on publish for streamed ones (applies the switches' current
  levels, so a hall re-published while its switch is off comes back dark), `unbind()` on release,
  `apply()` pushes levels. Warnings only for truly missing references: a reference naming a model is
  reported when that model is bound without the node; a reference naming no known model at `finish()`;
  model-less references and explicit rockers once every declared streamed model has been bound once.
- `apps/renderbench/BenchStreaming.h`: `onModelPublished` (after upload, before the first draw) and
  `onModelRetired` (release, and a failed publish) hooks; `Content::path` and `Content::nodeWorld`
  (per-node override, drawn via `drawModelInstances`). `ModelInstances.h`: optional `nodeWorld`.
- `apps/renderbench/Bench.h`: `initSwitches` uses the bindings and the hooks; the old
  `SwitchMaterial/SwitchRocker` lists are gone. Static grid / dynamic light / dynamic GI toggling is
  unchanged (`applySwitches`). Autopilot walks now bind switches too (not toggled, levels stay on), so
  the autopilot log shows unresolved references.
- `tools/renderbench/museum_showcase.py`: `split_detail_by_hall` returns node -> `detail-<hall>`; switch
  emissive references to moved nodes name that model id.
- `tests/render/WalkControls.cpp` (`walk_controls`, now linked with `aiverse_models`): bindings test
  (resident + streamed model, publish after startup, toggle, release, re-publish of a fresh copy keeps
  the off state, rocker flip, missing-node warnings); with a scene argument it loads every referenced
  glTF and asserts every emissive reference and rocker resolves.

## Tests (real, Linux)

See the next section for the renderbench run; numbers below are from this tree.

- `aiverse_walk_controls_test` — PASS (time of day, switches, bindings).
- `aiverse_walk_controls_test /home/claude/switches-run/scene/scene.json` (freshly generated museum):
  `8 switches, 22/22 light references resolved, 0 warnings`;
  `scene switch bindings: 26 material refs, 8 rockers, 0 unresolved emissive, 0 warnings` — PASS.
- Same test on a copy of that scene with the old `"model": "detail.gltf"` references: reproduces the
  owner's `emissive detail.gltf NeonCube not found`, `… Bulb not found` (the check catches the bug).
