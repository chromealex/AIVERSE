# LumaWeave — scene host integration gate

Base: 39591e925da4405228ffe5a9c8a0e926eca40b84.
Branch: feature/lumaweave-mobile-hybrid-tracing. No main merge.

## Changes

- The typed Studio web bridge now accepts a partial nested Hybrid AO patch, including explicit null reset. The Lighting panel sends only the edited field; it no longer resends a stale full policy that could overwrite an independently revoked coverage certificate.
- The web lighting regression exercises the same patch builder used by the panel, including false, zero and explicit reset. The native authoring regression exercises independent nested edits after coverage revocation and verifies both undo operations.
- The existing native Metal Studio lighting fixture now requires actual consumed software AO for a controlled finite legacy terrain, refuses uncertified coverage before and after that view, preserves standard direct lighting, and verifies that disabling AO clears status. This is a consumption/lifecycle test, not a quantitative AO image-quality or cross-device parity test.
- The integration runner builds web assets and native targets, executes required registered CTest cases and rejects missing, skipped or duplicate required tests. macOS additionally builds the native Studio application, runs the authoring and Metal Studio fixtures and the existing GameClient controls frame. Linux builds the client and runs EGL/GLES compute and PBR fixtures; it does not build the GTK Studio host. The existing controls test is a regression, not a dedicated GameClient AO acceptance test. Output and dependency resolution evidence are retained on the requested build volume.

## Run on a clean checkout

```bash
bash tools/lumaweave-scene-host-verify.sh /Volumes/KINGSTON/AIVERSE-builds/lumaweave-scene-host
```

Use a current Node.js version with native type stripping (Node 22.13+), CMake 3.22+, Python 3, Git, tar and native toolchain/dependencies. Linux also requires EGL/GLES development libraries and an ES 3.1+ capable driver. macOS needs a usable Metal/Cocoa session. Override build concurrency with AIVERSE_JOBS. The runner does not clean or overwrite the source checkout. Because this branch does not track a web package lock, the runner records the resolved lockfile in its evidence directory rather than claiming reproducible web dependency resolution.

## Runner correction — Studio shared schema

The reported Mac run at 0a972b6f7a827e6022a908c1dd6f1a84928e112a installed 70 npm packages, then failed during TypeScript checking: ProjectPanel.tsx could not resolve ../../../../editor/core/type-blocks.json (TS2307), with secondary TS18046 errors. Native configuration/build and CTest were not reached. The schema exists in the exact commit; the runner incorrectly flattened the Studio web directory into evidence/web.

The runner now archives the recorded Git HEAD's apps/studio-web and apps/editor/core into evidence/web-src with their original repository-relative layout. It checks the shared schema at the actual import-relative path before installing dependencies. CMake receives the new evidence/web-src/apps/studio-web/dist path. No application types, shared schema, TypeScript strictness or test requirements changed. Build artifacts and resolved lockfile remain on the external volume. The original failed evidence directory is preserved. Rerun on the same feature branch to verify the fix; no successful TypeScript or native/GPU execution is claimed yet.

## Runner correction — complete repository-relative inputs

The next Mac run at bfe2e77ac334f55ece824cd9f8bfd4242d68f02e reached Vite/Rollup (the preceding tsc --noEmit completed), then failed resolving ../../../engine/assets/branding/mark.png from src/App.tsx. Native configuration/build and CTest were again not reached. The branding image exists in the exact Git tree; the previous staging correction still omitted engine assets.

Superseding both earlier partial staging strategies: the runner now archives the **entire tracked tree** at the recorded HEAD into a unique temporary directory on the selected build volume. No hand-maintained dependency-directory allowlist. It validates both previously missing imports before npm, places npm's cache on the build volume, preserves the resolved lockfile and successful bundle under the evidence directory (web-package-lock.json and web-dist), and deletes the temporary source/node_modules on either normal completion or shell exit. The original source checkout is not modified; before native configuration, the runner verifies that its recorded HEAD and tracked cleanliness remain unchanged. A hard termination (e.g. SIGKILL) can leave a temporary web-stage.* directory for manual cleanup. Full tracked-tree staging temporarily requires additional space on KINGSTON. AIVERSE_BUILD_TOOLS=ON is explicit for the native Studio packaging prerequisites.

Source inspection confirms both previously missing files are tracked and their exact relative paths are now retained. The corrected runner has not been executed in this session. Prior failed evidence is not discarded, and no new Vite/native/GPU pass is claimed.

## Native compile correction — RHI header identity

The subsequent reported Mac build reached C++ compilation (web staging no longer blocked it). AppleClang failed compiling SpectraGpuCueBridge.cpp with twenty redefinition diagnostics from engine/fx/../gfx/Gfx.h, identifying engine/gfx/Gfx.h as the previous definition. Gfx.h at 542f9b62 already used #pragma once. RenderDeviceLifetime.h included it using the root-relative spelling, while ParticleSystem.h included the same header using ../gfx/Gfx.h. The log establishes duplicate preprocessing, not the underlying external volume format or the exact cause of the compiler's file identity discrepancy. No native build or GPU test passed in this run.

Fix: wrap the complete Gfx.h interface (including all includes) with an AIVERSE_ENGINE_GFX_GFX_H_INCLUDED preprocessor guard in addition to #pragma once. Canonicalize ParticleSystem's direct RHI and GPU-memory includes to repository-relative spelling. No resource handle ABI, rendering behavior, platform-specific branch or genre coupling changed.

Added gfx_header_include_guard, a CPU-only C++20 regression that includes Gfx.h via both original path spellings and a CMake COPYONLY duplicate file. It requires the macro guard explicitly and performs a trivial handle validity check. The runner now builds and runs this small regression before the costly client/Studio targets, and also requires it in the final CTest evidence. It does not wipe the existing native build tree. The regression and the full native build must still be executed on the Mac; source-level changes are not hardware acceptance. No skill or catalog schema change.

## Native compile correction — Hybrid AO / composite / DDGI host headers

The next reported isolated Mac worktree build reached 96–100% while compiling aiverse_client, including GameClient.cpp. The previous RHI duplicate-header failure did not recur in the supplied log. The client translation unit reported ten compiler errors, stemming from three independent source issues: a stale HybridAoQualitySample name in HybridAoQualityProbe::collect (actual GPU result ABI type HybridAoGpuQualitySample, 16 bytes), an extra closing parenthesis after the Metal composite shader raw string, and a uint32_t DDGI probe-state field compared directly to a scoped enum. It also reported the missing Entry::alphaRanges aggregate initializer and an always-false 64-bit size-limit warning.

Fixes: use the existing GPU result type without changing readback layout; correct the MSL string concatenation (no shader algorithm change); explicitly convert DdgiProbeState to its uint32_t ABI; initialize regional Entry with its defaults and set chunk/tree; compare widened byte size for the deformation source (preserves the overflow check on 32-bit hosts). No shader certification, geometry coverage, resource ownership, default activation or DDGI metadata ABI changed.

The existing lumaweave_hybrid_ao_gpu_layout CPU fixture now also compiles the composite and DDGI registry headers and checks complete MSL/GLSL source assembly, extended GLSL guidance bindings, empty-registry scheduling and default metadata ABI. Existing quality regression exercises valid, stale and malformed readbacks. The runner builds/runs this fixture together with gfx_header_include_guard before the large native application targets; both are still required in the final suite.

Source changes reviewed against the reported diagnostic lines and actual declarations. The user log establishes the failed client compile, not a successful link or hardware run. No current-source compiler or GPU acceptance executed in this connector-only editing session. The isolated worktree may be detached; fetch and switch --detach FETCH_HEAD rather than pulling into the conflicted MACRO worktree. Keep the existing isolated native build directory.

## Mac acceptance result and Metal entry-point correction

User-supplied isolated Mac Studio log after 22f6b946: all requested build targets compiled/linked; final CTest 12/14 passed in 41.43 s. Physical Apple M3 Ultra client_controls_frame passed, existing Studio CPU/GPU GI and Luma direct light phases passed. GPU-layout recording RHI 11909/11909, cooker 16/16, alpha registry 123602/123602, transmission CPU 273562/273562, spatial mip 657426/657426, scene policy 201921/201921, GLES source 2589/2589, RHI include guard, catalog (309 skills), and Studio persistence passed. This does not establish physical GLES acceptance or Hybrid AO GPU success. Failed: skill_audit falsely rejected building_generate and building_list_styles; studio_metal_lighting rejected uncertified coverage correctly then reported AO wrapper unavailable for the certified phase.

Root cause found by source comparison: the production Metal RHI explicitly looks up cs_main in every ComputeDesc MSL library. The AO shaders emitted different entry names, starting with aoComposite. The previous status did not include the driver diagnostic, so additional shader compilation/runtime failures may remain. The AO-specific generators now emit cs_main consistently for composite, receivers, rays, weighted resolve, flat and instanced opaque/cutout/transmission trace, gather/alpha gather, BVH levels, TLAS, instance leaves, all Morton passes, quality, temporal, rigid motion, legacy AO resolve and evidence conversion. The related general hybrid composite follows the same contract. No generic RHI fallback, shader algorithm, bindings or acceptance threshold changed. Other independent hybrid/DDGI and SDF shader families have not been comprehensively audited.

The CPU layout regression checks each generated MSL source for exactly one cs_main kernel (structural check, not a Metal compiler). The existing native Studio Metal test now requires 23 actual pipeline creations through the production RHI before the existing rendered scene test; it reports individual driver diagnostics. Pipeline preflight does not certify trace results or visual quality. The AO-only wrapper now propagates explicit initialization failure diagnostics, including Metal shader/pipeline error. The original uncertified -> consumed -> revoked -> off test remains mandatory. The Studio lighting CTest timeout is increased to 180 seconds to accommodate the additional pipeline compilation.

The skill audit regex now recognizes whitespace/newlines between registerOp's opening brace and the quoted name; exact branch code in BuildingBridgeOps.cpp contains both registrations. No allowlist or skill catalog entry change. Added regression in skill_routing and require it in the final suite. This is a tooling fix, not a claim that building generation was exercised.

Current source changes are reviewed, not yet compiled on the Mac. Rerun the same isolated build. A green run must still prove real AO consumption; pipeline compilation alone is insufficient. No main merge.

## Recorded Mac acceptance of base native scene-host gate

User supplied the successful integration-run tail from the isolated Mac Studio worktree after 4c502386. The reported evidence directory is /Volumes/KINGSTON/AIVERSE-builds/lumaweave-isolated/evidence.4LPkIc. The pasted tail does not include head.txt; the exact SHA is inferred from the prior checkout instructions and not independently read from that directory. 15/15 required CTest cases passed in 27.42 s, zero failed; studio_metal_lighting passed in 10.86 s, studio_render_lighting in 3.65 s. The runner's final PASS also requires the 23/23 Metal pipeline compilation marker. Real Studio Hybrid AO reported software compute / Metal 40x40, preceded and followed by coverage not certified, with GI off and standard direct lighting; admission, consumption, revocation and off PASS. Existing baked lighting, direct Luma, viewport transition/export and idle-frame tests remained green. Catalog, routing, audit, GameClient controls and CPU/source fixtures passed. This is native Studio consumption/host acceptance, not quantitative pixel accuracy, physical mobile/Vulkan acceptance or GameClient AO consumption.

## Verification and remaining gates

Changes reviewed against the base GitHub source and CMake test registrations. The native and web suites, actual compiler/shader validation and real GPU execution have not been performed in the connector-only editing session. Do not mark the integration gate green without the runner evidence. A passing Studio test confirms consumption, not native/portable parity, pixel accuracy, or GameClient AO coverage. No new skill or catalog schema was introduced.

Next: execute macOS/Linux integration runs, resolve actual compiler or GPU failures, add a dedicated GameClient AO admission/consumption fixture and measured image/ownership checks. Only then extend authoritative coverage to streamed regions/planets/caverns and secondary cameras, stable scene revision/temporal motion and hardware RT parity. No automatic hardware substitution or expansion of certification.
