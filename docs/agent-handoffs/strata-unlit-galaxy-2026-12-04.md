# Galaxy A05s verification, 2026-12-04

Revision 97df732ba1b9f63a7379528644ad462085928afb with shader code db3738b71361cf71fd5346aa14c65f93611857a5.
Paths: docs/features/strata-unlit-render.json, docs/devlog/systems.json,
docs/strata.md and docs/evidence/strata-unlit-galaxy-20261204.jsonl.

Built Renderer3DModels.cpp with the cached Emscripten Release compile flags,
checked the dependency file against the new ModelShaders.h, rebuilt the
client runtime archive with emar/emranlib and relinked the game with em++.
The dependency scan identified one affected translation unit. Wasm SHA256
7003534b08f6e1430e12141e8354c7a20e633be9299bbb73c13281bfa0018b64.
Original scene pack SHA256 40ad116481a6b6f3ca1856ffae7982fc1f60a082da991dd8feb9a7f8c4b8cc75.
Measured Chrome 158 flight with no shader instrumentation, same QA preRun
settings as the earlier flight. 300-frame windows 250.92, 241.61, 227.65
and 222.46 ms. One cooked source, no rebuild or fallback. The final window
held the camera. No asset changes. Browser package memory samples include
unrelated allocations and swap. No isolated peak claim.

In the separate instrumented twins run, replayed each castle draw with
the same inputs in two independently cleared RGBA8 + depth24 targets.
Compared cumulative readPixels after each of 11 draws, all zero mismatches
and GL errors. Final nonzero alpha covered 309008 pixels. This supersedes
the invalid depth-equal replay, not a claim of all-view equivalence.
The first evidence recording refused a dirty checkout. Next record on
this clean commit, check Android hardware, and keep default enablement open.
