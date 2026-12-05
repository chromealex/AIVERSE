# LivePatch Stage 28 — first native compile and test acceptance (Linux, focused)

Branch feature/livepatch-dec05. Tested source: Agent Bridge tip b4510a923 merged with main (50cbca7cc), then main with the Agent Bridge squash bfe756fdd (e195ad0f0; the branch tree equalled origin/main 7b83ea987 at this point).

First time any LivePatch/MARKUP/Agent Bridge C++ was compiled. Linux x86_64, GCC 13, Ninja, CMake Debug, focused tree with a synthetic non-routable Agent Bridge identity (origin https://bridge.example.test, dummy build/project hex IDs) so the Debug-only bridge code compiles.

## Results (real)

- Python: `python3 -m pytest tests/agent_bridge` — 8 passed (store: pairing expiry/revocation, single use and exact build, roles/sessions, roundtrip, imported texture packet, plugin; device HTTP: roundtrip, browser origin/preflight).
- CTest, 5/5 passed: livepatch_session (48 checks), livepatch_material (64), livepatch_effect (162), markup_session (106), prisma_volume (88 expectations, 0 failures).
- Compile only (objects built, not linked or run): engine/fx FxRender, ParticleSystem, SpectraGpuParticles, SpectraGpuPoolWorld, SpectraGraphRuntime; engine/render Prisma, Renderer3D, Renderer3DModels; engine/view/game GameLook, GameViewDraw; engine/pack/http HttpCurl; apps/client main.cpp (with MarkupDebugHost/DeviceClient bridge code) and ClientFx.cpp.
- Feature gate: `python3 tools/agents/check_feature.py docs/features/aiverse-livepatch.json docs/features/aiverse-agent-bridge.json` — 2 manifests, 0 errors (structural only).

## Fixes

- tests/livepatch/effect_patch.cpp: a second `accepted` declaration shadowed the `std::array accepted` in the same scope (compile error). Renamed to `acceptedSpawns`. The Agent Bridge squash in main already contains the identical fix, so after merging main the branch carries no separate change.

## Not run / pending

- apps/client/GameClient.cpp (the main LivePatch integration TU) did not finish compiling: the first attempt was OOM-killed on the shared 2-CPU machine, the retry was stopped by owner instruction (C++ builds move to the owner's Mac). Queued Mac jobs: ops queue 01-livepatch-tests (Release arm64, the five fixtures plus prisma_compositor, shader_graph, spectrafx_contract, vfx_graph_runtime, remote tests) and 02-livepatch-bridge-client (Debug arm64 aiverse_client with synthetic bridge identity). Results must be recorded in a later handoff; do not treat them as passed until then.
- Full client link, Metal/Vulkan/GLES shader compilation of the changed GLSL/MSL, GPU readback, paused-frame screenshots, Android/iOS/Windows/Web builds, Release-exclusion proof on a packaged binary, real device pairing over public TLS: NOT RUN.

Next: Stage 29 PRISMA post graph (postfx Shader Graph and compositor) LivePatch.
