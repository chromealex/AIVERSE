# Gather Lab community host on macOS float

Implementation 671fdffbd5.

Baseline `ca277e0329`. Last migration reading 31.3% switched and 57.6% written. Reviewed `apps/headless/CommunityLlmHost.cpp`, `engine/sim/Replay.cpp`, the three `game/community_*.fdg` host, session and replay modules and the standalone community entry. The existing runtime follows Replay::playableHere. The earlier test attempted cross-build playback unconditionally.

## Checks

`tests/tools/fledge_community_host.py` accepts an optional second executable and `--numeric-mode float` or `--numeric-mode deterministic`. It validates version 3, paths, clock, command count, every checkpoint tick, numeric mode and build suffix. With both executables it compares every byte through the numeric mode, including the data hash, final checksum and all checkpoint values. Independent C++ and Fledge build IDs must differ. Each host plays its own capture. Fixed recordings must play on both. Float playback by the other build must exit 2 and diagnose the build mismatch. The test never rewrites an identity. Its separate corruptions of a checkpoint and the final checksum still exercise exit 1.

The original C++ host was built on macOS from the same checkout in float mode. The executable was x86_64 as verified from the Mach-O header. Both arm64 and x86_64 Fledge float hosts passed individually and against this native reference. All five captures matched through the mode byte. The three adviser configurations each ran 21 ticks. The combined scenario also queued at tick 162, then separately reached tick 180 with an expired request. The x86_64 deterministic hosts passed both exchange directions. No network, external provider or submitted reply was involved. These fixtures do not establish float lockstep for arbitrary games.

`tests/fledge/modules/community_replay_test.fdg` adds a foreign-build check with a recorded reply. Together with community_host and community_session, ten tests passed in fixed and ten in float with the pinned compiler. No changes were needed in the host or replay reader.

## AUTO control

Removed the explicit community override from each build cache, kept NEMI_FLEDGE_HEADLESS=AUTO and NEMI_NUMERIC_MODE=float, then reconfigured and rebuilt. The native CommunityLlmHost.cpp object was absent in both target recipes. Each recipe referenced its own architecture's Fledge output, and both Mach-O architectures were verified. CTest passed fledge_community_host and fledge_headless_auto on both arm64 and x86_64 (2/2 each). The arm64 configuration regenerated twice during concurrent work before completing. The override remained absent. The next platform needing an independent native cross-check is Linux.
