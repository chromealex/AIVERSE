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
