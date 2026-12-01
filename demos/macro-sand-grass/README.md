# MACRO — Sand & Grass

Native forward PBR demo using the existing MACRO material extension and ordinary
LOD0 geometry. No per-grain mesh, downloaded textures or genre dependency.

The 4 m scene has an approximately 1.2 m wide fine-quartz path, irregular soil
shoulders and short curved grass (3–6.7 cm). Roots remain outside the sand;
some tips overhang it. A designated leaf is authored for a repeatable extreme
close-up. All generated assets have metric UVs, procedural seeded maps and
manifest hashes.

## Run on macOS (Metal)

From the repository root:

    bash demos/macro-sand-grass/run.command review

Requires Python 3 + numpy + Pillow and the native CMake toolchain. Generated
assets, build, captures and logs go under
/Volumes/KINGSTON/AIVERSE-builds/macro-sand-grass (KINGSTON 1 is also accepted).

Review controls:
- Wheel or = / -: zoom around the current focus (1.5 mm to 8 m).
- Page Down / Page Up: next / previous authored camera focus.
- Arrow keys: orbit around the focus; Home resets the current preset.
- Esc: exit. This is a presentation mode, not a timed benchmark.

Other modes:

    bash demos/macro-sand-grass/run.command assets
    bash demos/macro-sand-grass/run.command tour
    bash demos/macro-sand-grass/run.command stills

assets generates the glTF, textures and validates the data; tour plays a
continuous camera track; stills renders 7 Auto/Off camera pairs at 1920x1080
and checks real native tier counts and central crop differences. The runner
can use AIVERSE_PYTHON, AIVERSE_JOBS or AIVERSE_RENDERBENCH overrides.

## Maps

All generated PNGs are 256x256. BaseColor is sRGB; all others are linear.
ORM packs occlusion/roughness/metallic in R/G/B (AO neutral, metal zero).
The maps are independent of screen zoom.

| Source | Sand | Grass |
| --- | --- | --- |
| Albedo | aggregate mineral pigment | leaf pigment and midrib |
| Normal | periodic substrate relief | longitudinal fibres |
| ORM | rough dry dielectric | less rough leaf dielectric |
| Height | diagnostic source, not bound in granular mode | bound normalHeight, +/-25 micrometres |
| Density | scalar 0.94 in granular profile | authoring image used by CPU root distribution |
| Thickness | not required | authoring only, not runtime-bound |
| Direction | not required | authoring only, not runtime-bound |

Sand tile: 80 mm x 80 mm; canonical granular cells 0.43 mm; diameters
0.14–0.39 mm, height up to 0.18 mm, faceted layout 4, micro-shadows 0.65,
maxDetail=3. Granular uses the normal-derived substrate, not the exported
height map. Per-grain pigment and finer procedural variation avoid reliance
on enlarged albedo texels.

Grass tile: 3.2 mm across x 16 mm along; normalHeight; physical UVs
approximately follow the blade surface and arc length. Leaves are tapered
curved opaque two-sided LOD0 ribbons with actual ridge geometry. MACRO
adds surface relief but is not a silhouette-expanding leaf generator.
No alpha cards or generated microgeometry mesh. No transmission, wind or
subsurface integration claimed (the present MACRO native permutation
declines several of these paths).

## Camera poses

1. Path overview.
2. Low grass edge.
3. Sand at roughly 20 cm.
4. Sand at roughly 8 mm.
5. Sand at roughly 2 mm.
6. Single grass blade.
7. Grass blade at roughly 4 mm.

Near clip 0.7 mm. Existing camera tours keep their 1 cm minimum; the
demo explicitly opts into 1.5 mm.

## Validation status

Source added against MACRO Stage 19B8a. Python asset verification and native
Metal runs are authored, not executed here. The native activity verifier
requires real reports, both modes, complete frames, and positive analytical
tier counts plus central crop change for the two extreme close-up poses.
It does not establish per-material coverage, depth correctness, visual
quality, GPU timings, wind/deformation or release readiness. Inspect the
actual paired PNGs. Use HDR forward (not LUMA MRT/dynamic GI/SSR) until
the corresponding MACRO routes are certified.

See docs/handoffs/macro-sand-grass-demo-2026-12-01.md.
