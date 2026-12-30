# AIVERSE 5.2.2 release candidate

Base 0523ffcff0, startup fix 7f4f1dfb5c, version 293d2cb73f, package candidate 59cfdd3888, local acceptance records 4b2902b81c. No runtime change after the version bump. Keep 6.0.0 as the next planned version. No save or API migration.

The original PR site check failed on the missing 5.2.2 release entry. Added the entry, refreshed the feed and checked 353 entries with Python 3.12 after Python 3.11 rejected the existing renderer syntax. Nine README files, both catalogs, five Android host checks and screen recovery passed. The two inherited incomplete manifest records needed current test evidence. Mac Metal Hi-Z and lighting, input adapter, iOS lifecycle metadata, hosted view, library policy mechanics and voxel tests passed. See the release evidence in docs/evidence. Strict readiness and audit against origin/main passed on three manifests.

Still running at this stage: Mac quick, deterministic matches, CI 52719452915 and package dry run 52719448950. Recheck the combined tree before main, then verify the site and release assets. No game-specific deployment or remote analytics test.

CI on the original PR found a missing diagnostic entry in compute_twin_catalog on Linux arm64 and Windows. Reproduced on Mac. 5653360f0a registers the existing CPU-only startup journal. The catalog check and focused Android tests now pass. Interrupted the first Mac quick run after the code change and restarted on the new tree without an exported CMake generator. Next check full suite, release builds and templates before publication.

The catalog API check required updated compute-profiler evidence and its compute-gpu-twins dependency still referenced a superseded GL implementation. Reran the policy, profiler, catalog, GL program pool, GLES source, WebGPU results, cloth GPU and Metal parity tests. All passed. Historical coverage stays in the archive.
