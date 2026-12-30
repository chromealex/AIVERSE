# AIVERSE 5.2.2 release candidate

Base 0523ffcff0, startup fix 7f4f1dfb5c, version 293d2cb73f, package candidate 59cfdd3888, local acceptance records 4b2902b81c. No runtime change after the version bump. Keep 6.0.0 as the next planned version. No save or API migration.

The original PR site check failed on the missing 5.2.2 release entry. Added the entry, refreshed the feed and checked 353 entries with Python 3.12 after Python 3.11 rejected the existing renderer syntax. Nine README files, both catalogs, five Android host checks and screen recovery passed. The two inherited incomplete manifest records needed current test evidence. Mac Metal Hi-Z and lighting, input adapter, iOS lifecycle metadata, hosted view, library policy mechanics and voxel tests passed. See the release evidence in docs/evidence. Strict readiness and audit against origin/main passed on three manifests.

Still running at this stage: Mac quick, deterministic matches, CI 52719452915 and package dry run 52719448950. Recheck the combined tree before main, then verify the site and release assets. No game-specific deployment or remote analytics test.

CI on the original PR found a missing diagnostic entry in compute_twin_catalog on Linux arm64 and Windows. Reproduced on Mac. 5653360f0a registers the existing CPU-only startup journal. The catalog check and focused Android tests now pass. Interrupted the first Mac quick run after the code change and restarted on the new tree without an exported CMake generator. Next check full suite, release builds and templates before publication.

The catalog API check required updated compute-profiler evidence and its compute-gpu-twins dependency still referenced a superseded GL implementation. Reran the policy, profiler, catalog, GL program pool, GLES source, WebGPU results, cloth GPU and Metal parity tests. All passed. Historical coverage stays in the archive.

## 2026-12-30 — v5.2.2 integration

Base 0523ffcff0. Branch codex/release-522 at 42704b11dc and tag v5.2.2 at 2bc6b8b5dc share tree f2e5be2e7ea9f71176e260dfca5c070232860993. Release workflow 52748737224 started. Only handoff prose and release page metadata follow the tested tree.

- Mac quick on that tree passed with the default two CTest workers. 1124 passed, zero failed, seven skipped (museum_range_assets, video_clip_ops, material_technique_frame, model_triplanar_frame, prisma_compositor_metal, quake3_bsp_frame and lens_metal_frame). Earlier runs lost the build volume or timed out in playtest_headless and editor_shell_command. A four-worker retry failed online_backend and world_persistence_mcp_stdio, then both passed in isolation and in the full run. See run-tests.sh --quick with an external build directory. No test threshold changed.
- tests/checksums/check.sh reported 93 of 96 differences from the old tracked baseline. Independently built the 5.2.1 tag 6bd3c8d27f and ran the same script. All 96 checksums and winners match 5.2.2. Both tags differ from the same historical rows. The baseline stays unchanged. CI Linux ARM64 artifacts also agree on all 108 seed and template pairs across releases.
- check_feature.py --ready and audit_compliance.py --base origin/main passed on five manifests. Both catalogs, layers, genre registry, README and site checks passed. No public game API or save migration.
- CI 52725490288 passed all 13 non-Apple jobs including Android APK and emulator and cross-platform determinism. The two Apple jobs failed before checkout during the disk interruption. Dry run 52725481571 produced Windows, Linux, Android and web packages. Apple retry pending. The owner permits release without Apple packages if those jobs fail again. No production analytics verification.
- Next verify Site from main and check the GitHub release assets, version index and outstanding Apple jobs.

## 2026-12-30 — published

Main 591d994aeff07dba789c7b3fc0f2be4a46ba8da2, tag 2bc6b8b5dcd2976dff72addbdd5c25c8081c7338. Site 52749192465 and Pages 52749744902 passed. Checked both release pages for the tag and commit. The Android emulator job also passed on main.

The tag workflow 52748737224 built Windows, Linux, Android and web successfully. Stopped the automatic publication before upload after the package audit identified a temporary directory in historical site logs included by git archive. Do not retry publication of unfiltered packages. Generated the desktop archives again with the historical paths replaced by a temporary directory variable in the documentation inputs and recomputed corresponding report digests. Verified the contents of every unchanged entry against the CI output including the binaries and runtime code. Rechecked archives, nested content and metadata. No changes to the immutable source revision. The historical records remain in Git. Future packaging should filter documentation inputs and verify source archives as well as binary payloads.

Published v5.2.2 through GitHub Releases. Verified the five remote file sizes and SHA-256 digests, all five download links and the latest release marker. Android sample APK signature v2 and 16 KB alignment passed. APK and AAB both contain all three ABIs and startup diagnostics. Generated the builds index with publish_builds.py --no-push and published it as a fast-forward to c68e768199165227d11a5e754b4b033b0ad43bec. Public index shows Windows and Linux.

The owner accepted the four-platform release. No Apple downloads in this release. The macOS dry run recovered on retry. Its output needs the same documentation filtering before any later distribution. iOS and the Apple CI retries remain separate. No Astra Craft or Crowns of War binary is included.
