---
name: aiverse-lighting
description: Configure and integrate AIVERSE Light entities, probe GI and Luma direct lighting using native MCP and the shared renderer runtime; validate actual backend behavior.
---

# AIVERSE lighting

Read `AGENTS.md`, `docs/studio-light-entities.md`, `docs/dynamic-gi.md`,
`docs/luma-native-lighting.md` and the latest lighting handoff. Use PRISMA's
existing image pipeline for post-processing; do not build a second renderer.

## Authoring via MCP

Use `open_game`, then `scene_entity_list`/`scene_entity_get` to discover actual
entities and components. Lights have Transform and Light components, with one
canonical document payload and persisted entityId. `scene_light_create` creates
one entity; `scene_component_set` patches its declared component. Example arguments:

```json
{"name":"Key light","position":[4,2,4],"light":{"type":"point","radius":12,"intensity":6,"color":[1,0.8,0.6]}}
```

`scene_render_lighting_get` reads map renderLighting v1;
`scene_render_lighting_set` accepts a patch, for example:

```json
{"patch":{"indirect":"auto","direct":"luma","quality":"high"}}
```

Indirect modes: off/cpu/auto/gpu. Direct modes: legacy/luma. Use native validation
for probe counts, layers, spacing, rays and budget, then `map_save` for persistence.
The settings getter reports authored settings, not the actual GPU backend.
Use Studio's actual lighting status or renderbench reports to verify fallback.

## Native integration and evidence

Use `engine/render/RenderLightingRuntime.h`, `DynamicGiHost.h`, `LumaHost.h` and
`GiModelGeometry.h`. Keep geometry complete: bounded GPU overflow falls back or
rejects explicitly; never silently drop casters. Retire GPU resources with the
existing fence/idle contract. Studio currently previews terrain/document proxies.
Animated benchmark poses wait for convergence; that is not realtime gameplay
performance. Opaque snapshots do not model transparency or shader displacement.

Build and store all artifacts on KINGSTON. Use the existing Metal lighting tests
and `tools/renderbench/lighting_release_acceptance.py` for fixed-camera Release
arm64 OFF/ON/OFF measurement. Separate load/convergence from submitted CPU/GPU
frames; background builds invalidate isolated performance claims. Experimental
ICB stays OFF by default. Android/Vulkan hardware parity is unverified until an
actual device run; shader compilation is not hardware acceptance.

## Many moving lights (Luma Exact)

For hundreds to a few thousand moving point lights use Luma with `"quality":"exact"`: full
resolution, every cluster candidate evaluated, one shadow ray per `castsShadows` light, no
temporal history, so nothing flickers or ghosts. Keep most lights unshadowed and a few shadowed.
Next to a baked static grid use `"compose":"staticGrid"` (grid keeps the scene lights, Luma only
its dynamic sources) and `"region"` for its shadow casters (8192 triangles). Describe the motion
with recipe `"movingLights"` (`engine/render/LumaLightChoreography.h`: lane, orbit, pulse; keys
>= 2^32; a pure function of time) or publish your own `LumaHost::setDynamicLights` every frame.
Exact is Metal/Vulkan; GL keeps the legacy fallback. See docs/luma-native-lighting.md.

## Planar mirrors (exact reflections on any plane)

For a real mirror (wall, ceiling, any orientation) use the engine's planar mirrors, not SSR or
a glossy material: `Renderer3D::setPlanarMirrors(std::vector<PlanarMirror>)` with data from
`planar_mirror::parse` (`engine/render/PlanarMirror.h`). Recipe/scene key `"planarMirrors"`:
`[{ "id", "center": [x,y,z], "normal": [x,y,z] (reflecting side), "up": [0,1,0], "size": [w,h],
"tint": [r,g,b] (reflectance, ~0.9), "resolutionScale": 0.25..1 (default 0.5), "maxDistance": m,
"minScreenFraction" }]`. Each frame the most visible mirror gets one extra scene pass (opaque and
translucent meshes/models, light glows) from the mirrored camera with an oblique near plane on
the mirror, scissored to its screen box; mirrors behind the camera, off screen, too small or
beyond `maxDistance` cost nothing. Put a backing panel (e.g. a polished PBR material) at least
1 cm behind the rectangle and a frame proud of it: the panel shows whenever the pass is skipped.
Not mirrored: custom renderers (terrain, sprites), SpectraFX particles, PRISMA sky (clear colour
instead). Only one mirror per frame; water keeps its own horizontal path (`Renderer3DReflect.cpp`).
Stats: `Renderer3D::planarMirrorStats()`; renderbench rows `planarMirror*`. Example:
`tools/renderbench/museum_showcase.py` hall 4. Test: `aiverse_planar_mirror --unit` and
`aiverse_planar_mirror <prefix>` (real backend). No MCP/Studio authoring yet.

## Local reflection probes (rooms, halls, corridors)

When glossy floors or metals inside a room reflect the sky (SSR misses: camera looking down,
reflected rays leave the screen), add box-projected reflection probes, not a brighter ground colour:
map or recipe key `"reflectionProbes"`: `[{ "id", "boxMin": [x,y,z], "boxMax": [x,y,z] (the room),
"position": [x,y,z] (capture point inside the box, default its centre; keep it out of exhibits),
"blendDistance": m outside the box (default 0.5, covers door openings), "resolution": 16..512
(face size, default 128), "intensity": 0..8, "enabled" }]`, at most 15 per scene, 8 bound per frame.
Native: `Renderer3D::setReflectionProbes(reflection_probe::parse(json))`; after a time-of-day or light
change call `rebakeReflectionProbes()` (never per frame); `setReflectionProbeBakeBudget(1)` spreads a
rebake over frames; `reflectionProbeStats()` reports baked/active/bake ms/errors. Nested boxes: the
smaller one wins. Diffuse ambient is not taken from probes. Not captured: terrain/custom renderers,
particles, the PRISMA sky. Example: `tools/renderbench/museum_showcase.py` `reflection_probes()`.
Tests: `reflection_probes_unit`, `ssr_shader_compile` (probe permutations). No MCP/Studio authoring yet.
