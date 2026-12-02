# LumaWeave — native GameClient scene AO acceptance

Base: 4c50238687226d2e7e54bce097684674ab384a31. Feature branch only. The previous user-reported Mac gate passed 15/15 in 27.42 s (see LumaWeaveMobileHybridAoIntegrationGate.md).

## API and implementation

GameClient::hybridAoDiagnostics() returns a value snapshot of the last primary frame after resolvePrisma. Serial, map index and submission fence identify the frame; policy validity/request/admission, captured primitive/unique source counts, publication/rejection, receiver extent/divisor, encoded/consumed/fenced/software and direct-light ownership are taken from the actual current controller/renderer/post-process. Refused/off views never reuse previous AO stats. Loading a new map, returning to menu or shutdown clears the snapshot. No GPU handles, simulation writes, genre-specific shared renderer logic or runtime override/certification API. "fenced" means encoded in the tracked submission; the caller must independently verify completion. GameClient itself logs the same status as before.

## Fixture and QA

tests/render/fixtures/hybrid-ao-client is a deliberately bounded finite presentation scene with ordinary static model floor and two closed occluders, two stationary game entities, no fog-of-war, no HLOD/STRATA, no streamed terrain, and explicit HDR. Map terrain rendering is disabled rather than declaring arbitrary custom opaque coverage. The project default requests certified software AO for only this controlled fixture; five map loads in one GameClient exercise inheritance, explicit uncertified override, null reset, invalid optional settings (fail off), and explicit re-enable. No runtime test shortcut around normal project/map loading.

The physical macOS fixture client_hybrid_ao_frame uses the same GameClient and render-target pool as client_controls_frame. It requires multiple actual consumed primary frames for each admitted map, current map/serial identity, nonempty source coverage, software backend, correct resolved status, original direct-light ownership, fenced encoding, completed GPU capture, nonblank RGBA8 output and safe map transitions. Refused/off/invalid phases must never admit/encode/consume. It saves five PNG captures under the native build's hybrid-ao-client-captures directory. These are inspection evidence, not a quantitative AO image delta or parity test; no assertion of visual correctness merely from nonblank capture. The runner includes the new test and PASS marker (16 required CTests on macOS, 13 on Linux). Existing Studio test is unchanged.

## Changed files

apps/client/GameClient.h and .cpp; tests/render/client_hybrid_ao_frame.cpp and its fixture project; root CMakeLists.txt; tools/lumaweave-scene-host-verify.sh; scene-host and this handoff. No new skill or catalog schema introduced.

## Verification and limits

GitHub source changes only. The new fixture and diagnostics have not been compiled/run on a physical Mac in this session. Previous 15/15 acceptance applies to the reported prior run, not this new commit. The new fixture is the first actual GameClient AO acceptance; fix real failures before calling it green. Linux EGL/GLES, physical mobile/Vulkan and quantitative AO/direct-lobe parity remain open. No certificate extension to TerraWeave streaming, planets, Caverns, secondary views, hidden simulation entities, temporal history or hardware RT substitution. Follow with measured image/lobe and ownership checks, then authoritative producer extensions.

Run on the existing isolated Mac worktree/build:
```bash
bash tools/lumaweave-scene-host-verify.sh /Volumes/KINGSTON/AIVERSE-builds/lumaweave-isolated
```

## Follow-up — no phantom sprite surface in a 3D view

The user-reported Mac CTest run following cc53899fe passed 15/16 in 35.41 s. Studio Metal again compiled 23/23 kernels and consumed software AO at 40x40; skill audit was clean. Only client_hybrid_ao_frame failed (10.03 s): inherited map never passed geometry coverage and timed out. The log did not identify a specific producer.

Source inspection identifies a concrete false-refusal path: GameView always constructs an Rts2DView, whose init sets ready_ even without sprite/tile content. Both primary submit() and secondary submitPrepared() previously enqueued an opaque tile callback unconditionally. When no tile surface exists this callback draws nothing, but Renderer3D correctly refuses uncertified custom opaque callbacks. The fix is at the producer, not an exemption in AO. Only an authored/pending tile surface or extant tile mesh enqueues that callback. Empty sprite batches no longer enqueue late draws. Real tiles and sprite batches, including corpse sprites, explicitly reject automatic AO coverage until a certified representation exists. Tile refresh/upload preparation and nonempty sprite/secondary/shadow paths retain their existing render order. No fixture certification flags or scene acceptance thresholds changed.

HybridAoAutomaticCaptureStats now includes the first typed refusal reason, retained through subsequent errors and cleared on reset. Renderer reports the relevant source/model/material/geometry or publication category and captured primitive count. Existing recording RHI regressions verify first-reason retention, reset, pose budget, stale submission and invalidated model diagnostics. GameClient fixture fails immediately on a structural refusal after loading rather than repeating a rejected frame to timeout.

These are reviewed source changes. The precise first refusal in the previous Mac run was not logged; the empty tile callback is a concrete source-level bug and likely cause, not a proven exclusive root cause. The corrected CTest must still execute the actual five-map lifecycle and GPU readback; no physical acceptance of the new revision is claimed. Run the existing 16-case gate on the isolated worktree. No main merge.

## Recorded GameClient Metal acceptance

The user reported a successful focused client_hybrid_ao_frame run following cf5c0d20: 1/1 passed, 7.11 s test / 7.14 s total. The five-map lifecycle marker passed. Explicit software compute / Metal 80x60 consumed with 7 primitives, 4 unique geometry sources and fence 48; invalid policy phase off with zero sources and fence 44. This confirms actual GameClient consumption and the test's fenced capture/lifecycle requirements, in addition to the earlier Studio 15/15 gate. It does not establish a combined 16/16 run at this revision; the pasted output does not include head.txt. No claim of quantitative image quality from the client capture alone.

## Next gate — raw Metal HDR numerical acceptance

Added tests/render/LumaWeaveMetalAoCompositeAcceptance.h and invoked it in the existing studio_metal_lighting physical Metal fixture before ordinary scene initialization. A synthetic three-attachment PBR-style raster pass supplies a known disjoint direct/other residual, indirect diffuse lobe, signed surface guide and depth. The actual production composite, not a CPU imitation, is dispatched with a full-resolution 12x2 record grid. Eight native RGBA16F readbacks compare 768 channels to independently specified binary-exact reference values, with absolute tolerance 0.002. Cases cover fully and partially confident AO, zero confidence, negative uncertified lobe, clear depth, invalid surface, malformed evidence interval, no indirect lobe, pre-existing AO and darken-only, zero strength, reference mismatch, temporal record layout, untouched source, exact copy and re-opened MRT. The source/output alias is refused. No display tone mapping, RGBA8 quantization, or relaxed GPU result requirements. Fence completion and callback delivery are explicitly checked before retirement.

The same-pass synthetic fixture tests the compositor's lobe contract, not the actual scene's indirect-lobe decomposition, low-resolution cross-surface reconstruction or physical ray accuracy. The latter are separate remaining gates. No production shader or coverage change; no new CTest count. The Mac integration runner now requires the HDR numeric marker in addition to the existing 23/23 shader compile and two host acceptance markers. New code is source-reviewed only; no Metal runtime execution in this session. Next run the complete 16-case suite in the existing isolated worktree.
