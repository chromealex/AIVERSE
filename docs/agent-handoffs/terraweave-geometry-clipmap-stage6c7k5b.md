# TerraWeave Geometry Clipmap — stage 6c7k5b

Branch: `integration/terraweave-macro-20261130`. Parent: `9e4613ae8e074f618f1b56825fa0716991fcde12`. Keep isolated from main.

## Implementation
- Sealed borrowed deformed caster packet, minted only by the existing RtDeform primitive adapter. Immutable source snapshot, copied capture identity, exact device/scene/frame/fence/revision and model generation validation. One explicit checked RtDeform owner per mixed packet; no hard new linker dependency in Luma header-only consumers.
- Added deformed casters to the shared global 65536-triangle budget, capped at 1024 primitive jobs and 1048576 dispatched pose vertices. Duplicate copies, multiple pose owners, stale captures and source/destination/cluster scratch/deform scratch aliases fail closed.
- The existing two Luma slots and common indexed expansion pipeline encode CPU prefix, GPU overrides, cluster reservations, then ordered pose -> indexed expansion for each deformed primitive. One status reset and one root-completing BVH refit. Existing GPU PBR status and history gates preserved. A refused transfer leaves prior publication unchanged and the inactive slot quarantined.
- Mask request gpuDeformed and checked post/screen publication forward the same sealed packets. Optional synchronous capture helper wraps only the host's disjoint actual draw submissions once, restores other taps, and commits batches only on complete capture.

## Usage and limitations
The host creates or reuses one RtDeform(CheckedVisibility), prepares batches
from the actual ModelDraws (or captureLumaRtDeformCasters), and passes
gpuDeformed with the existing explicit complete/disjoint host certificate.
Keep the borrowed deformer and model/texture/stream owners alive through
the ordered submission; use visibilityReleaseReady before releaseAll.
Not whole-scene auto-enumeration or production activation. No proof of native
Metal correctness, Vulkan, automatic LOD/pooled posed sources, independent
indirect GI or analytic MACRO. No main merge.

## Tests
Extended existing rt_deform_visibility_caster recording fixture for mixed
prefix/override/pose publication, exact device, duplicate/owner/budget refusal,
cross-source scratch alias, shared dispatch order, failed pose upload
quarantine and cleanup. Fixture authored, not executed. Full repository
build, CTest, catalog and native GPU NOT RUN.

Source-level validation: 40/40 structural checks passed on candidate source and final edits. Factored source-only alias preflight before inactive-slot reservation (then rechecked against actual destination buffers) so a pure preflight refusal cannot unnecessarily quarantine a slot. Recording fixture and full C++ build/CTest/catalog/native GPU NOT RUN; these checks do not certify GPU execution.
