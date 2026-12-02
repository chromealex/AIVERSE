# MACRO — Sand & Grass (integrated outdoor scene)

Native forward PBR, MACRO, LumaWeave indirect GI, thin-sheet subsurface,
WindRig, physical atmosphere and PRISMA. The Terra apple uses the pinned
vegetation-pbr@1.0.0 package. Generation uses the local package cache or
fetches that version on the first run.

A nominally 1.2 m wide fine quartz trail leads from the near-left
toward the distant-right, along a gentle curve. A 4 m high-detail central
section continues through a 46 m trail and 64 m wide rolling meadow.
The 17 cm feather on each side transitions sand into organic ground
cover; no disconnected 4 m terrain slab. Dense low grass (2.3–6.3 cm)
has 3.4–6.3 mm wide, curved blades leaning over the trail.
The capped WindRig uses at most 42,001 per-blade nodes. The separate
hero leaf supports repeatable millimetre-scale review. Distant landscape
has a lower grass density and is finite, not an infinite world.

## Native cone review on iPhone

Cook a conifer gallery with `tools/renderbench/macro_sand_grass.py OUT --tree spruce` and open `OUT/scene-cone-mobile.json` in the device bench with the HDR profile. Cameras 0, 1 and 2 show the cone, its branch and the 4 mm scale detail. This 960×540 preset keeps the physical sky, clouds and 8192² shadow map and disables volumetric sunlight shafts. The full gallery uses `OUT/scene-cone-review.json`.

## Browser material microscope

[Open the material microscope](https://chromealex.github.io/AIVERSE/demos/macro-materials/).
The WebGL 2 view draws the engine's procedural sand, snowflake and porous stone
presets. The width control spans 2 to 40 mm. Toggle analytic relief or turn the
light to compare the same patch. The outdoor walk below runs on the native host.

Build the browser sample with the Emscripten SDK active:

```sh
sh demos/macro-sand-grass/web/build.sh /Volumes/KINGSTON/AIVERSE-builds/pr276-site/web-demos/macro-materials
```

## Run on macOS (Metal)

From the repository root:

    bash demos/macro-sand-grass/run.command review

Requires Python 3 + numpy + Pillow and the native CMake toolchain.
Run `bash demos/macro-sand-grass/run.command ground-shadow` to inspect the shadow across the soil and sand, followed by the nine tree views.

Run `bash demos/macro-sand-grass/run.command tree` to visit the Terra apple on the meadow shoulder. The nine presets cover the whole tree, bark, leaf cells, petiole, transmitted sunlight, blade surface, the welded junction, a branch fork and a foliage group. All crown leaves use the same metric lamina and vein thickness. The ordinary trail review retains its original eight presets and includes the same tree. Pass a botanical preset as the second argument, for example `bash demos/macro-sand-grass/run.command tree maple`. For a three-pose tour of the whole crown, a branch fork and its foliage, use `bash demos/macro-sand-grass/run.command crown spruce`. Each species uses its own scene directory. The native Terra presets are apple, birch, fir, larch, maple, oak, pine, poplar, spruce and willow.

Run `bash demos/macro-sand-grass/run.command sediment` for the midrange trail. The two camera presets look along and across the path from approximately 1.79 m, with the same sun, post-processing and lens as the main demo. `distance` also checks the retreat from resolved pigment at 4–25 m to Base at 120 m.

Generated assets, build, captures and logs go under
/Volumes/KINGSTON/AIVERSE-builds/macro-sand-grass (KINGSTON 1 is also accepted).

Review controls (free flight above the sand and meadow terrain):
- Click the window to capture the mouse; mouse changes view direction.
- WASD moves in the view direction; Q/E or Ctrl/Space move vertically.
- Wheel or = / - changes movement speed (0.1 mm/s to 12 m/s).
- Shift accelerates; Alt gives precision movement and fine mouse look.
- Page Down / Page Up choose an authored focus, Home resets.
- Esc releases the mouse; Esc again exits.
- F2 hides/shows the live MACRO HUD (default on).

### Live HUD

Review displays current render callback FPS/frame interval and asynchronously
completed whole-frame GPU milliseconds (four requests per second, never waits).
The grain-site estimate clips the imported primary static granular triangles
against the current unjittered perspective frustum, measures the remaining
metric UV chart area and multiplies by authored density/cell area. It refreshes
at 4 Hz and on a preset cut. The estimate includes the feathered granular
edge and distant base-material regions, not just resolved microgeometry.
It is **not** a count of unique visible grains: grass/terrain occlusion,
grain overlaps, boundary-cell offsets and fragment-level detail fading are
not measured. Projected footprint is the sum of clipped triangle projections,
not unique visible pixels. The encoded Sand and All tier counters are actual
native main-pass material submissions. The Sand row lists every encoded tier
in the view. Scene peak is the highest tier across all material families. Centre-ray distance measures
the nearest granular chart under the screen centre before scene occlusion.
Run `bash demos/macro-sand-grass/run.command distance` to check a fixed
point from 8 mm through 25 m with perspective free flight and wind active.

Also shows actual draw calls, submitted model triangles, physical sky/GI/TAA/
MACRO Focus state, flight speed, near clip and shadow-map texel size.
Missing/stale GPU timing is shown as unavailable, never substituted with CPU
time. F2 only hides the overlay; diagnostics continue for the report. The
HUD is composed after PRISMA and not in temporal history or still/tour captures.
On exit, review.json contains macroReviewHud (last sampled pose and counters).
The source snapshot is capped at 100k granular triangles; unsupported source
or projection is reported instead of guessing. The demo uses a static sand chart.

    bash demos/macro-sand-grass/run.command assets
    bash demos/macro-sand-grass/run.command tour
    bash demos/macro-sand-grass/run.command stills
    bash demos/macro-sand-grass/run.command shadows
    bash demos/macro-sand-grass/run.command backlight
    bash demos/macro-sand-grass/run.command transmission

`backlight` opens preset 8 under the hero blade. Look at the leaf beside the
solar disc to see the green transmitted light and its darker midrib. Home
resets the current viewpoint. Page Down from this preset returns to the trail.
`transmission` renders matched fixed-exposure Metal captures with the three
grass thin-sheet materials enabled and disabled. It checks the shaded leaf
and the physical solar disc against the shadow light's projected direction.

assets generates/validates the glTF, textures and wind rig. tour plays an
animated camera track. stills renders eight matched Auto/Off pairs at
1920x1080 with frozen sky/wind time, checks actual native sky, GI, PRISMA,
and sand/leaf/wind MACRO-family tiers, and exports PNGs. shadows renders
near and mid-range grass shadows on sand, then two backlit views from
12–13 mm away. Each view is captured with and without sun-shadow sampling.
The leaf pair runs both the ordinary WindRig and MACRO relief materials.
The verifier measures contact darkening on the sand and discontinuities
across the leaves at native screen resolution.

To check individual soil and quartz particles in the middle of the shoulder,
pass the Release renderbench executable, generated scene directory and a fresh
capture directory to `tools/renderbench/verify_macro_particle_shoulder.py`.
It captures both original material endpoints and the mixed surface from the
same camera at fixed exposure, then measures endpoint occupancy and
neighbouring pixel agreement on the focused chart.

## Material maps

All generated PBR PNGs are 512x512. BaseColor sRGB, normal/height/ORM linear.
World-space vertex tint supplies broad sand/soil variation without changing
MACRO's periodic metric normal chart. The meadow uses dry, compacted earth with patches of angular mineral grit. Its 31.25 mm tile supplies the signed gravel height, albedo, tangent normals and roughness. At close range M3 resolves rounded dark soil aggregates 14–33 µm across on a separate 34 µm lattice with 98% site occupancy. The 0.55 mm displacement bound includes the gravel substrate. Roots cross the indexed meadow mesh below that envelope. The 17 cm shoulders sit inside the path. Each cell belongs to one indexed strip. The endpoint positions, normals, texture coordinates and RGB tint match the adjoining strips. The shared particle mix reads the soil fraction from vertex alpha and selects quartz or dry earth at a 0.20 mm chart scale. The centre of the trail uses the original granular quartz material. The HUD weights expected grain sites by the material fractions on the clipped surface. Free-flight clearance follows each ground material’s own maximum upward relief plus the camera near-plane allowance.
ORM packs occlusion/roughness/metallic; AO neutral, metal zero. The leaf
reserves the occlusion texture slot for its authored thickness image.

| Source | Sand | Grass |
| --- | --- | --- |
| Albedo | overlapping faceted aggregate proxy and mineral pigment | irregular epidermal cells, fibres and midrib |
| Normal | periodic substrate relief | longitudinal fibres |
| ORM | rough dry dielectric | less rough leaf dielectric |
| Height | bound signed height, shared quantized slope and shallow quartz substrate | bound normalHeight, +/-40 micrometres plus bounded fine relief |
| Density | scalar 1.0 in granular profile | CPU root distribution |
| Thickness | not required | bound existing subsurface thickness input |
| Direction | not required | authoring only; dedicated anisotropic BRDF not implemented |

Sand: 31.25 mm aggregate tile; canonical cells 0.16 mm; diameters 0.24–0.32 mm;
height up to 0.22 mm, overlapping faceted layout 10, micro-shadows 0.86,
maxDetail=3. This represents 39,062,500 deterministic sites per square metre,
not allocated meshes. The dense union picks the nearest visible surface and
permits overlapping grains. View-dependent displacement remains bounded by
64 candidate cells, with smooth height reduction at grazing angles. Geometry
starts fading in around 0.45 projected pixels rather than 2 pixels. The
filtered aggregate preserves a grain-scale material pattern after the analytic
surface fades out. Full-hit normals and pigment are not multiplied by an
unrelated magnified aggregate texture.
Grass: 7 mm across x 16 mm along, developable tapered opaque two-sided
ribbon with its central rib in the normal/height map. Per-leaf root/tip
WindRig nodes, COLOR_0 node IDs and tip-weighted flutter. The native
loader builds exact rig/mask textures using the engine's existing packer.
The explicit height chart has fineRelief 4x2 subdivisions per texel,
5 micrometre amplitude and two-sided tracing. The procedural lattice is
roughly 3.42 x 15.63 micrometres per cell, without another texture. The
actual height intersection supplies depth and normals within a bounded
64-cell traversal. Moderate metric deformation is supported; severe
deformation and unsupported routes retain the canonical fallback.

## Lighting and post

The physical sky owns Rayleigh/Mie atmosphere, sun disc, clouds and
atmospheric shafts. The default scene uses a haze coefficient of 0.000010 per metre and an 8 km scattering interval. Open `scene-volumetric-light.json` for the view below the sunlit cloud bank. Surface lighting uses the same authored sun plus
hemisphere fill and one-bounce CPU LumaWeave probes (180 probes, 0.5 m spacing).
The 8192 shadow map tracks a local inspection radius of 0.45, 0.9 or 3 m
with quantized anchors and hysteresis. Projection padding is 0.10 m lateral,
0.75 m near/far; receiver normal bias is 0.35 texels. Shadow softness is
capped at 0.004 m instead of 0.65 m. MACRO uses a stable analytical
receiver-plane shadow gradient for the new dense and fine-height modes.
This is one local sun shadow map, not cascaded or whole-meadow shadows. Neutral daylight and reduced haze
replace the prior warm lighting recipe.
GI geometry is a rest-pose snapshot, not per-grain or per-wind-frame GI.
The leaf uses the existing grass thin-sheet preset (0.42 transmission).
Its thickness texture controls the existing thickness path; it does not
make the thin diffuse fraction vary spatially by itself.

PRISMA HDR, AO, auto exposure, temporal resolve, restrained bloom,
color grading and SMAA run at full native resolution. Temporal history uses fixed
sample centres so the grain facets and their microshadows stay still when the camera rests. Close-up views use the shared MACRO lens and metric focus plane. Pinhole controls isolate material detail for verification. No competing legacy
sunShafts/volumetric screen lighting. No direct LUMA MRT, SSR, RT
reflections, or reflection probes in this recipe.

## Native resource contract

Ordinary forward MACRO + thin sheet shares the existing U2 material and
U6 MACRO uniforms; relief tex13. Indirect GI + MACRO relocates GI to U7
and tex14. Engine-owned WindRig only: vertex tables tex14/15 and GI tex16
(17 fragment-addressable slots required with wind and GI; Metal has 32).
Arbitrary graphs, unsupported MRT, VT, reflection probes and replay remain
conservatively excluded. Local metric checks can still reject deformed
leaf pixels; no silhouette expansion or exact deformed microgeometry
history claim. History rejection is intentional for uncertified wind draws.

## Verification status

The earlier demo ran on the user's Mac but screenshots showed sparse grains,
loss of relief at close/grazing views, blurred leaf detail and poor shadows.
The dense/fine/metric-shadow source changes and regressions are integrated.
The new native C++ suite, shader compilation, generated asset run, Metal
captures and performance have not yet been executed. Independent numerical
checks of the authored grain union measured 99.48% vertical coverage vs
29.81% in the previous layout, with overlapping projections at 84.36% of
samples. This is not a GPU capture. Inspect actual matched PNGs and run the
native depth regressions before acceptance. See
docs/handoffs/macro-sand-grass-dense-fine-shadow-2026-12-01.md.

Choose a season as the third launcher argument, for example `bash demos/macro-sand-grass/run.command crown larch autumn`. Accepted seasons are `spring`, `summer`, `autumn` and `winter`. Summer is the default. Winter keeps spruce, pine and fir foliage. Larch and the broadleaf trees keep their woody shoots and drop their foliage. The host chooses the season through TerraWeave phenology.
