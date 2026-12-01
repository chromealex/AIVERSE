# MACRO — Sand & Grass (integrated outdoor scene)

Native forward PBR, MACRO, LumaWeave indirect GI, thin-sheet subsurface,
WindRig, physical atmosphere and PRISMA. No per-grain mesh, downloaded
assets or genre dependency.

The 4 m scene has an approximately 1.2 m fine quartz path, irregular soil
shoulders and short curved grass (3–6.7 cm). Leaves lean over the sand,
with rooted base geometry, metre-scale UVs and one WindRig node per blade.
The separate hero leaf supports repeatable millimetre-scale review.

## Run on macOS (Metal)

From the repository root:

    bash demos/macro-sand-grass/run.command review

Requires Python 3 + numpy + Pillow and the native CMake toolchain.
Generated assets, build, captures and logs go under
/Volumes/KINGSTON/AIVERSE-builds/macro-sand-grass (KINGSTON 1 is also accepted).

Review controls: Wheel or = / - zoom around the current focus (1.5 mm to 8 m).
Page Down / Page Up choose an authored focus, arrows orbit, Home resets,
Esc exits.

    bash demos/macro-sand-grass/run.command assets
    bash demos/macro-sand-grass/run.command tour
    bash demos/macro-sand-grass/run.command stills

assets generates/validates the glTF, textures and wind rig. tour plays an
animated camera track. stills renders seven matched Auto/Off pairs at
1920x1080 with frozen sky/wind time, checks actual native sky, GI, PRISMA,
and sand/leaf/wind MACRO-family tiers, and exports PNGs.

## Material maps

All generated PBR PNGs are 256x256. BaseColor sRGB, normal/height/ORM linear.
ORM packs occlusion/roughness/metallic; AO neutral, metal zero. The leaf
reserves the occlusion texture slot for its authored thickness image.

| Source | Sand | Grass |
| --- | --- | --- |
| Albedo | aggregate mineral pigment | leaf pigment and midrib |
| Normal | periodic substrate relief | longitudinal fibres |
| ORM | rough dry dielectric | less rough leaf dielectric |
| Height | diagnostic; granular derives substrate from normal | bound normalHeight, +/-25 micrometres |
| Density | scalar 0.94 in granular profile | CPU root distribution |
| Thickness | not required | bound existing subsurface thickness input |
| Direction | not required | authoring only; dedicated anisotropic BRDF not implemented |

Sand: 80 mm tile; canonical cells 0.43 mm; diameters 0.14–0.39 mm; height
up to 0.18 mm, faceted layout 4, micro-shadows 0.65, maxDetail=3.
Grass: 3.2 mm across x 16 mm along, developable tapered opaque two-sided
ribbon with its central rib in the normal/height map. Per-leaf root/tip
WindRig nodes, COLOR_0 node IDs and tip-weighted flutter. The native
loader builds exact rig/mask textures using the engine's existing packer.

## Lighting and post

The physical sky owns Rayleigh/Mie atmosphere, sun disc, clouds and
atmospheric shafts. Surface lighting uses the same authored sun plus
hemisphere fill and one-bounce CPU LumaWeave probes (180 probes, 0.5 m spacing).
GI geometry is a rest-pose snapshot, not per-grain or per-wind-frame GI.
The leaf uses the existing grass thin-sheet preset (0.42 transmission).
Its thickness texture controls the existing thickness path; it does not
make the thin diffuse fraction vary spatially by itself.

PRISMA HDR, AO, auto exposure, temporal resolve, restrained bloom,
color grading and SMAA; full native resolution. No DOF or motion blur
in the microscopic review, to avoid hiding detail. No competing legacy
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

Source integrated, tests authored; no native compilation, GPU or visual
acceptance performed in the connector environment. The capture gate checks
actual material-family routes, not exact per-pixel proof or performance.
Inspect real paired PNGs. See
docs/handoffs/macro-sand-grass-integrated-2026-12-01.md for commands and limits.
