# TerraWeave Geometry Clipmap — stage 6c7j1

Branch: `integration/terraweave-macro-20261130`. Parent: `e43ea6cdd35210832ee8c1fc7eb8075c9600d4aa`. Keep isolated from main.

## Implementation
- PortableSource::prepareModel optionally produces a bounded PortableCpuIndexCapture (at most 196608 indices) tied to the exact prepared alias, transform, buffer offsets, source revisions and source preparation/residency epoch. Captures selected cluster ranges in actual merged alias order. Invalid/missing/overbudget capture does not replace the raster selection.
- Supports fully resident, immutable-generation streamed and incremental streamed ranges from the retained CPU source. Existing disk root/page uploads now compare the exact retained source bytes when available before publishing residency; archive-only discarded CPU indices are still refused. No synchronous frame disk reads.
- Compacted capture uses the actual gathered compressed-store bytes, including nonadjacent ranges and discarded redundant original index arrays. Reuse requires equality of the bounded verified previous bytes and buffer identity; normal uncaptured compacted submissions retain their existing signature path. The diagnostic may retain a bounded CPU copy per compact buffer and uses actual instance aliases instead of hash-only alias sharing.
- Luma adapter consumes this receipt synchronously. GeometryScene capture bypasses cached plan/alias substitution and passes the actual alias to the existing Renderer3D once. Retained CPU vertex data remains required. GPU-only STRATA is explicitly refused rather than approximated. No additional GPU mesh or lighting owner.

## Verification
Added root/leaf immutable streaming, incremental page offset, stale receipt, compacted source with discarded redundant indices, exact reuse, mismatch reupload and budget refusal cases to existing strata_portable. Source-level integration checks only; repository build, CTest, catalog, native Metal/Vulkan and performance NOT RUN.

## Remaining
GPU-authored frontier publication, dynamic ECS rigid/posed draw sources, partial material coverage, world-scale streamed BVH, indirect GI, hardware RT and analytical MACRO parity, production activation and native acceptance. Do not merge main.
