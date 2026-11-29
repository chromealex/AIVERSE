# Material showcase

A studio set in the spirit of the classic Unity/Unreal material rooms, rendered by the native
renderbench host (`apps/renderbench`): a walnut plinth with chrome, polished gold, brushed copper,
red lacquer and white ceramic spheres; clear glass cube, amber glass sphere, brushed steel cube,
emissive neon cube, jade cube; a wood/rubber/chrome stack; polished concrete floor, plaster walls
and an emissive softbox over the set.

Everything is procedural: `tools/renderbench/material_showcase.py` writes the glTF (7326 triangles,
15 PBR materials, rounded-edge boxes), 1024² PBR textures (albedo, ORM, normal) for walnut,
concrete, plaster and brushed metal, the renderbench recipe and a 37-second camera tour.

Engine features in the frame:

- glTF PBR metallic/roughness with normal maps, alpha-blended glass, `KHR_materials_emissive_strength`;
- Luma direct lighting on the GPU (4 point lights, GGX, ray-traced shadows), sun shadow map 4096;
- LUMA dynamic diffuse GI (one bounce, probe lattice 10×4×7, CPU backend — see limits);
- model reflections (`full` profile), PRISMA: HDR, SSAO, screen-space reflections on the floor,
  bloom, temporal resolve, colour grade, vignette, SMAA.

## Run (macOS, Metal)

Double-click `run.command`. On first run it makes a full checkout of the worktree, builds
`aiverse_renderbench` into `/Volumes/KINGSTON/AIVERSE-builds/material-showcase/renderbench-release`
(Release, arm64), generates `scene/` if missing (python3 with numpy and Pillow), renders the five
cameras to `captures/camera-N.png` and then plays the camera tour in a window.
`./run.command stills` or `./run.command tour` runs one part. Logs: `run.log` and the KINGSTON folder.

Manual run:

```sh
python3 tools/renderbench/material_showcase.py demos/material-showcase/scene
aiverse_renderbench --scene demos/material-showcase/scene/scene.json --profile full --camera 0 \
  --warmup 240 --samples 30 --output hero.json --capture hero.ppm
aiverse_renderbench --scene demos/material-showcase/scene/scene.json --profile full \
  --tour demos/material-showcase/scene/tour.json --warmup 120 --samples 30 --output tour.json
```

## Verified

Mac Studio M3 Ultra, Metal, 1920×1080, `--profile full`, source 60144e734 (v3.1.0-3): all five
cameras `complete: true`, Luma backend `gpu` (275 composed frames), dynamic GI `cpu` converged in
~0.68 s, median GPU time 3.2–4.0 ms per frame. The tour played to the end (exit 0).
Frames: `docs/evidence/material-showcase-20261129/`.

## Limits

- Dynamic GI on the GPU backend fails here with "dynamicGI source publication failed" (no
  diagnostic in the report); the recipe uses `"backend": "cpu"`. Needs a look by the LUMA owner.
- Glass is alpha-blended: reflections and tint, no refraction. Luma does not light transparent
  surfaces.
- SSR shows a thin streak at the screen edge near the steel cube in the low floor shot.
- The tour plays in a window only; renderbench has no video/sequence export for tours.
- Windows/Vulkan, Web and mobile are not checked.
