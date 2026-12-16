# Combined browser and cross-compilation checks

Code 0eabb63f67da1fa053a462632d23b2dda56f8eb4, CI run 49677887728.
After the PULSE fix and ECS E3.10, rebuilt aiverse_compute_gpu_web on
the same committed tree. See docs/evidence/combined-5-browser-synced.json
and the matching log. Source scope is in the feature manifests and
docs/agent-handoffs/verify-5-stages-dec16.md.

- The 195-program local WGSL test pack, extended by tools/webgpu/wgsl_pack.py,
  passed all 21 groups on Chrome WebGPU (Apple Metal), no skips or misses.
  Explicit checks for LIQUA flood, mesh, D3Q19, FLIP and APIC all passed.
- NDK 27 arm64 API 26 and MinGW x64 each accepted the mesh, flood exchange,
  scan proxy scene, MP4 clip test and combined GPU fixture translation units
  with strict warnings. These checks do not execute device backends.
- A05s measurement tests, browser harness, runtime flags, catalog and skills
  checks, layers, twin registry, 20 manifests, partial audit and local site
  checks passed. No firmware, package, live camera or published pack changed.

Next combine with the Mac quick, Studio and scan results from the same
source revision. Keep unfinished device and visual checks open.

## Native fixtures on 150358f839981e31f92993066c1a74ee1ecc49fc

docs/evidence/combined-5-season-reel.json captures the run. Verified that
0eabb63f67, 150358f839 and the Mac build at 904183760b differ only under
docs. Ran the corresponding executables after their targets were built.
PHYSIS integration passed. At low, medium and high quality on Metal the
snow test changed 28800 land pixels and no lake pixels, ice changed
28800 lake pixels and no land pixels. The thaw output was byte-identical
to bare terrain on every tier. The paths are in the terrain-season-cover
manifest. A web demo, Studio tools and performance checks remain open.

REEL tests/video/video_clip_test.cpp --require-mp4 passed with 60 pictures,
mixer click at 1.000 s, and a 74-picture rolling replay with flash and click
at 0.000 s. The player and tests/pulse/recovery.cpp passed. All media was
synthetic. No camera, microphone, publication, or Windows execution.

## December 16 integration checks

GENESIS manifest 6c74131abf5c0d007645a597591bc3ce3ac375a3 and policy
8df212fa1229bde015bdab2cc794ab963e25725b cover the corrected SDK guide,
the shared plugin API, legacy migration, the WebGPU twin suite and the
audio fixture. See docs/agents/feature-policy.json, docs/devlog/systems.json,
docs/devlog/live/site.json and docs/features/pulse.json. The two small
repairs remain open until integration. Legacy removal needs the migration
tool. WebGPU comparison needs the web client and twin fixtures. The note
test uses the shared twin infrastructure. The API policy and external SDK
link repair have no feature prerequisites.

On 0eabb63f67da1fa053a462632d23b2dda56f8eb4, Actions 49677887728 reported
pulse_recovery passing on x64 GCC (153019134961), arm64 GCC (153019134856)
and x64 Clang (153019134967). Each Linux suite still failed skill_audit.
After the SDK fix on 622b912152c58118dcddb53c2d14ac03bc53e115, 10/10
focused Mac cases passed in 14.58 s, including skill_audit, its parser,
PULSE, tool_playtest, WebGPU pack extension, LIQUA, splats and video.

Structural and partial compliance passed on 21 manifests. Site check
reported 294 entries with no errors. GENESIS strict readiness still
reports 208 roadmap entries with unfinished checks and two duplicate
links in the shared registry. Repeat full Mac and platform tests on the
combined A05s branch. Keep unverified capabilities open.
