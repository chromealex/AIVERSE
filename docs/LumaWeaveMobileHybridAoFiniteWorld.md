# LumaWeave — finite WorldScene coverage admission

Stage follows the static revision, temporal host and LENS integration commits.
This is source implementation only; the user deferred QA until feature work
is complete.

## Contract

WorldScene::completeHybridAoCoverage(primitiveBudget) is a read-only
owner-thread preflight. It compares all manifest cell keys against published
resident cells and counts the actual rigid model-node primitive instances
submitted by WorldScene::draw. It rejects missing/evicted cells, malformed
model references, missing GPU buffers, deformation, excessive primitive or
node visits, and independent presentation producers (forest, horizon, water,
flood, cascades, confluences, terrain replacements, native building owners).
No waiting, allocation of geometry, forced residency, collision substitution
or change to ordinary rendering is introduced.

GameClient applies the preflight to the remaining per-view primitive allowance
after counting scene objects. The renderer's existing automatic capture
still validates actual geometry, materials and all budgets, so a preflight
success alone is not certification. WorldScene::draw independently refuses
an active AO capture when its own complete coverage is not available. The
author's explicit certified policy remains required.

## Changed files

- engine/world/WorldScene.h and .cpp: complete finite coverage preflight
  and active capture guard.
- apps/client/GameClient.cpp: producer admission before primary AO.
- Existing lighting and native LENS skills: authoring/ownership contract.
- docs/LumaWeaveMobileHybridAoSceneHosts.md: stage index.

## Deliberate limits

All-authored-cells resident is an initial finite-world admission contract,
not camera-neighbourhood coverage of an arbitrarily large streamed world.
Planet and cavern producers still need their own render-equivalent proof.
LENS replay still excludes streamed worlds to prevent double-submission.
Static temporal eligibility remains narrower than raw AO; the renderer can
refuse a world that passes this preflight. Native hardware RT parity and
real GPU acceptance remain outstanding.

## Verification to perform later

Compile the affected world/client/Studio targets; check unloaded -> fully
resident -> evicted admission transitions, missing or unsupported sources,
primitive budget refusal, no effect on ordinary rendering, and actual
software AO consumption with Metal. Verify static revision/temporal reuse
and LENS history separation before widening producer coverage.
No build, tests or performance claims were made in this stage.
