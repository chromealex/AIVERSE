# Float voxel headless selection

Implementation dd967933c1.

Compared apps/headless/main.cpp and the standalone runner in
tests/tools/fledge_headless_voxel.py. Both completed the same 200 ticks
of voxel_sandbox, agreed on per-second checksums, dumps and playtest
reports, produced identical save and AI files and resumed each other's
saves. The Fledge runner passed three restore paths.

- Deterministic C++ x86_64 and Fledge arm64 passed with f8aa890c3015822c.
  Own and cross-build playback passed.
- Float C++ and CMake Fledge x86_64 passed with 71cdf3115b9b2281.
  Inputs agreed, both played their own recordings and both rejected
  recordings from the other build for the expected reason.
- The CMake default matrix passed with voxel_sandbox in both modes.

Next verify each RTS template on a common architecture. Float replays
from different CPUs cannot establish that compatibility.
