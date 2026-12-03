# TerraWeave Geometry Clipmap × MACRO — stage 6c5a

Branch: integration/terraweave-macro-20261130.
Previous HEAD: d2350c63929be061bdd38996d0216f64081224ec (6c4b).
The previously merged MACRO 16B2 dependency remains included. This
stage changes only the joint terrain branch, not main or the other
agent's general MACRO feature branch.

## Source commits

- 019ddea8c61817ec5a8054091b81e4806c40d57a,
  e79610e2fa376a3d177d89d3f849942062ce9981 — exact portable split
  grain chart, per-slot immutable U6 tail, size/alignment/offset ABI.
- c06464d48d59f049a7e73ef282b99397dbef0f25,
  8f983e213cb0506ceaff1afbb86cce2d038f34d4 — final terrain-only
  stable chart and canonical grain-local pigment shader adapter.
- a0feceb8dcc77c115be42715c474dece867e38f6 — actual native/replay
  pipeline preparation and frame-local chart packing.
- 696477c34fd89ba28dcc165ad047c040a422f0c9 — native regression source
  with fixed exact-reference coordinate cases and all 80 final variants.

## Coordinate contract

The old grain solver formed a large global float chart coordinate
from local position + U5 chartOffset, then divided by cell width.
That loses the fractional cell long before the world extent limit.

splitTerrainMacroGrainAxis divides integer centimetres by the exact
represented binary32 cell width using portable unsigned long division.
Extract the 24-bit significand and exponent; divide the integer
centimetre magnitude by 100*significand and perform at most 43 doubling
steps for the binary shift. Preserve the integer remainder and the
low 32 quotient bits. Negative coordinates use mathematical floor.
The bounded fractional phase is in cell units [0,1). The global
hash identity intentionally repeats modulo 2^32, as in the existing
canonical MACRO hash. No claim of unique identity beyond that period.
This does not require platform-dependent extended precision or
128-bit integers in engine code.

The per-slot U6 chart record is 16 bytes (uint32 cell[2], float phase[2]).
Append 32 chart records after the unchanged 3584-byte canonical terrain
slot prefix. U6 is exactly 4096 bytes; chart tail offset 3584; alignment
16. Existing capacity checks now require the expanded uniform size.
If insufficient, retain ordinary PBR; no new texture, buffer binding
or GPU allocation owner. Continuous and residual slots have inert
chart records. Populate at preparation from exact material anchor
and render origin, including promoted composite slots. The actual
frame-local lease retains this U6 through all native/replay phases.

## Final shader source adapter

GeometryClipmapMacroGrainDetailShaders.h is the final composition of
the existing grain, continuous/composite and displaced residual source
builders. Do not bind a lower-level staged shader source with this
expanded U6. GeometryClipmapGpuRenderer now calls this final builder
for all analytical terrain pipeline creation.

Preserve canonical grain intersection and anchored grain union.
Only adapt the local lattice coordinate to local XZ/cell + phase
and hash cell to unsigned origin cell + local integer cell.
Keep local geometric centre/jitter/radius/root computations bounded.
The anchored height UV and canonical height solver remain separate;
the composite substrate is retained on unsupported grain cases.
No changes to general model MACRO shaders or their uniform ABI.
Original vertex/clip position, selected index ranges, depth and
owner/provenance metadata remain unchanged. Continuous/residual
routes remain unchanged apart from the shared uniform tail.
Refuse offsets collapsed by local float position rounding; local
precision/footprint, angle and chart guards still apply.

For actual complete grain hits in Main and Candidate colour phases,
reuse the canonical macroGrainAlbedo implementation with the existing
PBR chart-colour as its chart branch, and the original raw PBR
base colour as its raw branch. Preserve the same direct/VT and far
material sampling; capture raw colour before the original chart
refinement. Grain colour reads appearance strength, chroma, bands
and physical scales from U5 (composite U6 detail is height metadata),
but uses the actual U6 geometry seed and hit cell/metric/footprint.
Do not apply chart refinement twice. Misses, continuous-only hits,
residual, Base and NativeCentre keep the previous material path.
No new material profile or grain pigment algorithm.

The improvement applies to eligible grain-only and flat single-chart
height-anchored granular surfaces. The existing physical profile
minimum cell width is 1 micrometre, and local pigment band limits are
still governed by the authored MACRO appearance profile. This is not
a global submicron raster/depth precision claim: the actual render
origin must keep local coordinates small, float interpolation,
view/depth precision and existing solver/coverage limits remain.
The coarse U5 world-chart appearance still uses its previous float
precision fade. Mixed/detiled/steep composite/residual and arbitrary
microgeometry silhouettes remain limited as before.

## Verification actually executed

- Independent exact BigInt rational oracle against the translated
  portable division: 200000 binary32-width/world coordinate cases,
  56 explicit edge cases; 71701 beyond 32-bit cell magnitude,
  99900 negative cases. Max observed origin phase error
  2.980205e-8 cells.
- 100000 simulated binary32 local-coordinate rebases across 1 cm
  shifts, preserving hash cell identity outside the rounding envelope.
  Maximum observed local lattice difference 0.00146484375 cells
  in this fixture; not a universal GPU error bound.
- Exact splitTerrainMacroGrainAxis function (1219 bytes,
  FNV-1a 3163798892 verified against fetched repository source)
  compiled independently with clang++ -std=c++20 -Wall -Wextra
  -Werror -O2. 200000 randomized cases compared to independent
  signed 128-bit rational division: PASS, 99587 negative, 71877
  beyond 32-bit magnitude, max phase error 2.98019e-8 cells.
  Invalid coordinate/NaN/zero refusals also passed.
- Fetched canonical shader literal sources and translated actual
  composition/splice bodies: all 80 valid final source variants
  PASS (32 grain, 32 relief, 16 residual), 32 actual colour
  pigment variants. Checked exact anchors, preserved vertex and
  phase-depth contract, final U6 declaration, unsigned cell key,
  actual-hit pigment and raw/previous-chart handoff. Source generation
  checks, NOT native shader compilation.

Repository geometry_clipmap_gpu_contract test source extended, not run.
Current container clang++ available; git ls-remote failed DNS:
Could not resolve host github.com. No glslangValidator found.
Full repository C++/CTest, native GLSL/MSL compilation, real Metal/
Vulkan visual and performance acceptance, catalog/feature gates
NOT RUN. Do not merge main.

## Next

Complete the outstanding TerraWeave-specific residual and slope
coverage: certified mixed/detiled same-source residual and conservative
nearest-root traversal for nonmonotone combined fields; VT height
continuity, automatic terrain asset proof/import, production host and
pass integration. Improve tight camera-local coordinate/depth contract
and validate native grain appearance with real close-up scenes.
General MACRO model/Studio development remains delegated.
