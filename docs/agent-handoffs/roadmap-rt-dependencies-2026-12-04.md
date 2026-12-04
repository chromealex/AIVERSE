# Reflection dependency review, 2026-12-04

Revision 3fb223383696518c022a3e5edf9d7f793c244e13, codex/road-platform-evidence-dec04.
docs/evidence/roadmap-platforms-20261204.json and .log.txt, plus the five
feature manifests from 2e4f319a5. Seven Release and two Debug CTests passed,
as did both Chrome recoveries. Strict review failed on archived rt-accel and
rt-materials-gbuffer receipts from a pre-squash revision. The Mac CPU scene
contract passed 144 checks. Building tests/render/rt_material_tables.cpp with
engine/render/RtMaterials.cpp and the existing Release engine library also
passed. Match the 15.6 deployment target for the recorded run to avoid the
initial 15.0 linker warnings. No runtime or ABI changes. Next record both
native tests, refresh the two dependency manifests and repeat strict review.
