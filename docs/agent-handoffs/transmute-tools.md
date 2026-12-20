# TRANSMUTE · 5.1.0 authoring and native consumer

Branch `feature/aiv510_transmute_tools`, base `1a4e6ef295`, gameplay A2. Existing [plan](../gameplay/transmute.md) and [implementation log](transmute.md). The gameplay/transmute item is already in progress. This delivery slice adds a single typed body document, Inspector editing with revision guards, workspace MCP operations, a catalog entry and a native consumer. The owner of exchange and duration remains the ECS policy. Acceptance requires invalid edits to leave history untouched, stable save/reopen and independent command checks. Work pending, no runtime or platform claim.

## Authoring · 27a1640f315c9e82bcb032dc37ed2e8d940ed02b

- Added `engine/mechanics/TransmuteDocument.h`, `apps/editor/core/TransmuteOps.h`, `apps/studio-native/StudioSession.cpp`, the Studio history policy, catalog entries and `skills/gameplay/aiverse-transmute/SKILL.md`. Regression sources in `tests/libraries/transmute_document_test.cpp`, `tools/mcp/test_transmute_stdio.py` and `apps/studio-native/tests/StudioSessionTests.cpp`.
- On Mac arm64 the standalone document test passed in both numeric modes. Syntax checks of LightOps, StudioSession and StudioSessionTests passed with target flags. Library and skill catalog, layer and genre checks passed. The full MCP and Studio builds are still in progress. No process or UI acceptance yet.
- Next integrate the runtime owner, connect map placement and test the command boundary. Verify with a fresh project via stdio and native session undo/redo.

## Host integration · 0a488a5518810d440da1e5da30919eff402f8463

Incorporated the native host and reconciled `docs/agents/feature-policy.json` and `docs/devlog/live/site.json` with main at cee45320b5. Preserved main's online backend, tests and unrelated release records. The diff against that baseline contains 38 TRANSMUTE paths and passed whitespace and path checks. Next exercise real map placement, rejection of foreign owners and out-of-order operation IDs, and a mid-effect save through GameCore.

## GameCore map placement · 9abb5b7c5d039997404cfe3a1a5628c02fd6c747

Changes in `engine/game/TransmuteMap.{h,cpp}`, `engine/game/GameCore.cpp`, `CMakeLists.txt` and `tests/ecs_transmute_gamecore_test.cpp`. GPU-TWIN and SIMD exempt for one-time map decoding and single-command authorization. No new bulk computation.

The first run using the library-only stage validator failed on the existing GameCore gameplayClock system, which has no stage name. The integration test now audits writes in every system and also checks discovered reads and writes in the command phase and TRANSMUTE return system. On Mac arm64 the actual GameCore and test were compiled with the game's CMake flags and linked against the built game and simulation libraries. PASS on triggerlab for missing schemas on old maps, unauthorized and skipped operation rejection, mass transfer, copy, mid-effect disk restore on a fresh instance, expiry, duplicate and invalid map rejection. Next add editing for action budgets and run the CMake target.

## Expose TRANSMUTE budgets to maps and reject invalid or unauthorized commands · 84679f5c86a9ecd42ad2d693511c69af7e6bc0e4

Changed `TransmuteDocument.h`, `TransmuteMap.cpp`, `TransmuteOps.h`, `StudioSession.cpp`, the project skill, gameplay documentation, and their native and stdio tests. PASS on Mac arm64 for the document in both numeric modes, GameCore using the built deterministic libraries (two paid actions, permanent or overlong refusals, empty budget, restore and replay), and syntax checks for the MCP and Studio source and session test. Next verify native executables and graph bindings.

## Demo integration · c4ed5cfe2261cfd36f8e01d011be06206017f9ed

Combined the web sample in `demos/transmute/` with both host and map tests. Inspected both desktop frames and the mobile frame for content and privacy. The two sets of screenshots are identical byte-for-byte. The browser test is recorded at bb5192ea23 in `docs/evidence/transmute-demo-body-510.json`. Combined build pending.

## Planned action graph check

Reuse the Studio AI graph editor, immutable behavior tree asset and native behavior planner for the plate puzzle. Bind an intent to one command in the example project. Only GameCore authorizes the operation. Validate a cycle rejection and project roundtrip through MCP. The initial MCP executable predated the budget fields and rejected price edits, while the same process accepted a patch of mass, restitution and send, with undo/redo. Rebuild and recheck all fields.

## Drive a TRANSMUTE command from a validated behavior tree · 2cdb7a92eeb62d7bce080c2dd4d69e65ae10df70

The project example in `examples/native/transmute/` consumes an existing AI planning asset. GameCore test passed with the updated `tests/ecs_transmute_gamecore_test.cpp` on Mac arm64. False fact yields no proposal, true fact goes through the command owner. The rebuilt MCP with current LightOps and GameCore passed registry audit and `tools/mcp/test_transmute_stdio.py` including cyclic graph rejection, the full paid-body patch, stale edits, undo/redo, save, reopen and removal. Structural feature check passed. Next complete Studio and record the combined checks on the committed tree.

## Integrated gameplay · 1f2e6c619b759a2d3a35c5f5d9a91b83e2329971

The real Mac arm64 session test, command consumer and six external CMake tests, workspace MCP registry and process, catalog and dependency checks and Chrome all passed. See `docs/evidence/transmute-integration-510.json` and its log. The external CMake project uses add_subdirectory(libraries), links AIVERSE::lib_transmute for tests/ecs_transmute_test.cpp and tests/libraries/transmute_document_test.cpp in both modes, and links the engine for tests/ecs_transmute_host_test.cpp and the engine, world and InputFlow for demos/transmute/main.cpp. GameCore and Studio use the generated target flags and link lists against the built libraries, compiling the changed sources separately to avoid waiting on unrelated rendering targets.

The first browser implementation ran the engine in WASM with a browser-owned 2D view. Owner direction requires engine rendering for the web demo as well. The superseded browser captures are historical only. Next move the two scenes into AIVERSE ImGuiLayer and gfx::Device with the WebGPU backend and no WebGL fallback, then verify the published asset set. Keep the 5.1.0 roadmap item active.

## Render both TRANSMUTE scenes with AIVERSE on desktop and web · 5a75db19f0844bf91acafc0ad98e89942f7bce7b

Shared C++ rendering in demos/transmute/Scene.cpp on the AIVERSE device. NativeHost.cpp uses the engine window and WebHost.cpp requests only WebGPU. The desktop CMake targets aiverse_transmute_native and aiverse_transmute_demo_test built on arm64. Captured the actual Metal frame with background mode and inspected both panels. Native widget clicks were not automated. Verified shader keys and WGSL with shader_pack.py --verify.

The first browser check classified the engine's success diagnostics on stderr as errors. check.cjs now requires the device and shader pack notices on each load and still rejects other errors. Chrome cold load 379 ms, repeat 117 ms with zero transferred WASM bytes, English 129 ms. Mouse, Enter, Space, touch emulation, expiry, reset, narrow viewport and the missing-WebGPU path passed. No WebGL context. Real Studio over MCP passed edit, stale scope denial, undo/redo, save, reopen in a second process and removal on a temporary triggerlab copy. Next update the site bundle pins, frames and final test report.

## Pin the AIVERSE web build and show TRANSMUTE on the bilingual site · ade8ee40bae4956d3cfe4eef4455489edc71d61e

Updated site/manifest.json and site/docs.json, docs/gameplay/transmute.md, both translated guides, docs/devlog/entries/2026-12-20-gameplay-transmute.json, its three real screenshots under docs/devlog/media/ and the generated feed. The site check passed with 321 entries and no errors. All three captures reviewed. The new bundle includes the engine, WebGPU backend, shader pack, UI font and notices. No generated binary in Git.

On Mac arm64 all six registered tests passed via ctest -R transmute, including GameCore and MCP. Ran the GameCore test again on lua_lab and it passed. Captured both panels using the CMake desktop executable on Metal. Next verify the packaged site and record the clean-tree report. Publication of a new pinned bundle needs tools/site/build.py publish --demo-root with the verified external directory from a clean main checkout after integration.

## Record the combined AIVERSE TRANSMUTE checks · fb91e7acadd7aa31e19c50852598b965fff10175

Clean source fe0c660ae2. Exact command and output in docs/evidence/transmute-rhi-510.json and its .log.txt. All six registered TRANSMUTE tests and all six external consumer checks passed. StudioSession, GameCore with triggerlab and lua_lab, workspace MCP registry and authoring, catalogs, layers, shader validation, Metal desktop, static site checks and packaged Chrome interaction passed. WASM 1,408,395 bytes. Cold 1811 ms, repeat 56 ms with zero transferred WASM bytes in the recorded run. Browser timings vary with system load. Rebuilt all five source assets byte for byte and verified the locally built site.

Mac arm64 and Chrome WebGPU are the tested interactive targets. No physical mobile device, Windows/Linux build, transport soak or direct Inspector mouse automation in this run. Mac quick NOT RUN on a merged main tree. No publication or release. Next run strict feature checks and keep version integration isolated from unrelated updates in main.

## Check the shared Studio hierarchy API after Inspector changes · 09fec5354495a8b9c289a991c3c0414ede8ef9a4

The TRANSMUTE gate passed. Strict branch audit also identified the existing API owner for apps/studio-native/StudioSession.cpp. Reviewed that change against the group, MCP, Studio and skill surfaces. The Inspector adds the scoped TRANSMUTE component to existing methods. Group operations and their bridge names are unchanged. Mac StudioSession --hierarchy-groups passed on f12c600a5f. See docs/evidence/transmute-hierarchy-510.json and its log. Retained the original platform reports in the hierarchy manifest as historical evidence. Windows interaction coverage was already open in studio-hierarchy-groups-50 and is still NOT RUN. The focused regression cannot close that check.

## Main acceptance plan

The release item remains in progress. Extend tests/ecs_transmute_gamecore_test.cpp on the current main base cee45320b5 to check delayed input, a real RollbackSession correction, a repeated history batch and a reconnect during the transfer. Compare serial and concurrent independent GameCore hosts. Keep all existing tests. The full Mac quick, Windows Studio group acceptance, re-recorded feature gates, site metadata and publication follow.

## Check delayed TRANSMUTE input and history replay across GameCore peers · c2cb179218a3a6d8de88ddec6b1832b5116ab906

CMake now links the GameCore regression directly to aiverse_net. Updated docs/gameplay/transmute.md and tests/ecs_transmute_gamecore_test.cpp. The first run tried to predict on a spectator, which has a zero rollback window. Repeated with a controlled player for prediction and a separate spectator for late join. Both triggerlab and lua_lab passed deterministic Mac arm64 CMake tests with the built GameCore executable. The in-memory link uses 15 ms latency and up to 5 ms jitter. Confirmed one rollback, equal checksums before and after mass return, single charging and identical duplicate history on concurrent peers. No WAN claim. Next re-run the combined Mac gate and confirm Windows Studio acceptance.
