# PHYSIS / TerraWeave / MACRO / LumaWeave Stage 20I5B2b2b1 — planetary snow GI and optical proxy

Base: `eced1b45d8ecac722141852eab3a028c36584982`. Code/documentation checkpoint: `38f17892c20895a537e5c116b94568e2ff892299`. Staging: `feature/macro-stage20i5b2b2b1-planet-snow-gi-20261202`; target: `feature/macro-microgeometry-20261130`. No main merge.

## Delivered
- `engine/world/PlanetSnowGiPublication.h`: opt-in template consuming the existing `GiGeometryScene` and its actual CPU/GPU target publication API. Uses `buildPlanetSnowSurfaceRegion` from the exact immutable snow mesh set, not independently generated triangles. Host supplies fixed complete six-face region covers with existing terrain chunk IDs, ownership/no-overlap proof, frozen body-local -> GI projection, actual linear substrate albedo per triangle, and stopped-reader/frame/target admission proof. Reject absent/duplicate IDs, incomplete coverage, invalid projections/materials, stale/conflicting epochs or lost leased chunk identities. Default aggregate 1M triangles, explicit max 4M and 4096 regions; existing region caps remain. Copy/stage scene, replace exact IDs (no duplicate/coarse overlay), preserve unrelated immutable chunk pointers, publish existing target, then commit scene and identity lease only on acknowledgement. Refusal leaves live GI unchanged. Same epoch/frame/source is a no-op; frame revision advance forces full probe invalidation, host reprojects unrelated sources first and must not overwrite leased IDs. Dry/current snapshots replace same slots from current canonical substrate instead of obsolete saved baseline. Fixed binding scope; host owns initial baseline, explicit ownership release on retirement and all unrelated producers. Not a second BVH/lighting system or automatic native-host installation.
- `PlanetSnowTerrainPublication::publish(..., acceptsFineMesh, gi)`: optional GI callback receives the exact same shared snow snapshot and publication epoch after collision and renderer. Once opted in, GI callback remains required, including melt or retry. Global readiness only after acknowledgement and reader proof. If GI fails after render/collision, caller must keep readers excluded and retry; no global rollback.
- `MacroSnowOpticalWeight.h` / `snowOpticalByteFromDepth`: reuse existing validated coating coverage and thickness with shared far-appearance opacity formula, quantize to normalized 8-bit alpha. Planet exact fine leaf VBO uses previously unused packed RGBA alpha; existing GLSL and MSL shader paths interpolate it and blend the same linear tint after authored triplanar albedo decoding. Existing rock.xyz uniform reused only on no-detail fine path, rock.w enables proxy; no uniform/vertex layout growth. Ordinary terrain, detail and ocean keep their existing material behavior. GI uses the mean of the three exact alpha bytes for diffuse input and the host's actual substrate albedo. Planar PBR far proxy calls the same helper. Zero snow preserves the original material color.
- **This is a snow optical color proxy, not real MACRO grain replay, normal-derived microgeometry, or a full snow BRDF.** Coarse-only planetary bodies keep legacy appearance (GI uses their uncoated substrate albedo to match). No changes to authoritative ECS, water/SWE/bulk, physics or terrain geometry policy.

## Host API
Configure `PlanetSnowGiBindings` once with complete existing region IDs, actual albedo and ownership proofs and frame-ready callback. For actual renderer coordinates reuse the existing `terraweave::caverns::CavePlanetGiViewFrame::capture(view.planets().world(), frame, seconds).projector()` helper (no duplicate view-frame math). The caller must establish the same view/body frame for all other GI chunks. Capture the projector by value for a publication; advance frame revision on a rebase. Example composition (host-owned variables):
```cpp
auto project = capturedPlanetGiFrame.projector();
auto publishGi = [&](std::shared_ptr<const terraweave::PlanetSnowSurfaceSnapshot> s, uint64_t epoch) {
    return giPublication.publish(std::move(s), epoch, frameRevision, project);
};
bool ok = snowPublication.publish(snow, epoch, targets, exclusive,
                                  bindExistingGameView, true, publishGi);
```
Only resume readers after `ok`, global owner readiness and current GI lease. No actual app is auto-wired by this stage.

## Actual verification
Local exact standalone header and test compiled and run on Linux, using both Clang and GCC:
```bash
for CXX in clang++ g++; do
  "$CXX" -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic \
    -fsanitize=undefined -fno-sanitize-recover=all tests/planet_snow_optical_weight_test.cpp \
    -o /tmp/planet-snow-optical && /tmp/planet-snow-optical || exit
done
```
Both PASS with identical output: 200001 depth samples and all 16777216 alpha triplets each. Combined 400002 depth samples and 33554432 triplet visits. Checks include bounded/monotonic opacity, independent double-precision reference, quantization error <= half byte, permutation-invariant mean, invalid inputs and dry preservation. Exact local Git blob hashes verified against published files:
- `engine/render/MacroSnowOpticalWeight.h`: `c263bb39426ac91900148e4b0ad12f8325fc0235`
- `tests/planet_snow_optical_weight_test.cpp`: `b9413ad9d3de272b0f32be90797d2ac924ab1ba2`
15 source/hash anchors checked for shared geometry, existing IDs, complete cover, lease identity, staged target, frame reset, alpha and both shader guards, global barrier and CMake target presence. Source checks are not compile/runtime evidence.

New CTest `planet_snow_optical_weight` / target `aiverse_planet_snow_optical_weight_test`. Authored `planet_snow_gi_publication` / target `aiverse_planet_snow_gi_publication_test` against actual native GI scene/BVH with a refusing target: exact projected triangle/color set, unrelated identity, incomplete/duplicate coverage, cap, target failure/retry, conflicting source, rebase, melt, stale/foreign lease. Extended existing `planet_snow_leaf_publication` recording fixture with exact non-saturated vertex alpha bytes and `terraweave_planet_snow_collision` with GI callback refusal/retry/mandatory melt acknowledgement. **All three native fixtures NOT RUN; native compilation not performed.** Full CMake/engine, CTest, real GameView/Box3D/GPU GI, shader compilation, Studio, catalog, Mac merged-tree gate, visuals/performance NOT RUN. No actual renderer image or GI probe result claimed.

## Next
20I5B2b2b2: exact fine surface queries/picking/grounding on the same physical triangles and an actual compatible MACRO material/microgeometry rendering path for planet leaves; optical proxy is not that path. Extend coarse-only snow optics and real host wiring, then native Box3D/Metal/GI capture and acceptance. Optimize dirty leaf/GI chunk reuse and safe far simplification after feature completeness; canopy snow and NEREID meltwater delivery remain.

## Changed paths
- CMakeLists.txt
- engine/render/MacroSnowOpticalWeight.h
- engine/render/MacroSnowDepthCoating.h
- engine/render/TerraWeaveTerrainPatchRender.h
- engine/view/game/GamePlanetRender.cpp
- engine/view/game/GamePlanetShaders.h
- engine/world/PlanetSnowGiPublication.h
- libraries/include/aiverselib/world/PlanetSnowTerrainPublication.h
- tests/planet_snow_optical_weight_test.cpp
- tests/planet_snow_gi_publication_test.cpp
- tests/render/planet_snow_leaf_publication.cpp
- tests/terraweave_planet_snow_collision_test.cpp
- docs/macro.md
- docs/physis.md
- docs/terrain/TERRAWEAVE.md
- docs/features/macro-microgeometry.json
- skills/visuals/aiverse-macro/SKILL.md
- skills/world/aiverse-physis/SKILL.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/handoffs/macro-stage20i5b2b2b1-plan-2026-12-02.md
- docs/agent-handoffs/physis-snowpack-stage20i5b2b2b1-2026-12-02.md
- docs/handoffs/macro-stage20i5b2b2b1-planet-snow-gi-2026-12-02.md
