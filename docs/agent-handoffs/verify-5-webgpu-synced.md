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
