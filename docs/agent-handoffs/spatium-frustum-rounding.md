# SPATIUM exact View comparison on ARM64

On 482ab96959bd21b7e2f6d0530452719a6f6ff656 the unchanged
tests/view/frustum.cpp failed line 44 with AppleClang -O3 -DNDEBUG
-ffp-contract=on, but passed with contraction off. Linux ARM64 GCC
reported the same assertion in jobs 153740231694, 153695188996,
153693349765, 153726785355 and 153723034067. The SIMD stage 1
attribute applied to both branches of planeRejectsAabb. Only
the conservative GPU query reference participates in SIMD parity.
Keep the original View expression and move strict evaluation to
the conservative computation. Verify both modes with the unchanged
tests and rerun SIMD parity. Keep the broader SPATIUM checks pending.

Plan 9a13b6a9d31537a05a10b92169a2f7b454139947 keeps the shipped roadmap
status and expands the separate acceptance item. Implementation
8f5c3f0b15fd68a93e88e88b87e65421e0e0a8eb in
engine/spatial/SpatialPredicates.h leaves support point selection shared
and moves the strict evaluation into the conservative helper. No kernel
or shader expression changed. The margin and exact comparison are intact.
See docs/spatium-migration.md.

259ceec98b425850e8569eae82ce13a79158f0c0 records the AppleClang -O3
ARM64 results in docs/evidence/frustum-contract-arm64.json and its log.
In each mode (FP contraction on and off) the unmodified View test passed.
SPATIUM migration passed 2025 integer queries and 51005 plane queries.
The NEON check passed 40104 spatial comparisons in each mode. Layer and
site checks passed. Partial compliance passed. Strict compliance reports
37 pending owner diagnostics for the full spatium-adaptive-queries
manifest. No broad acceptance status was changed. Verify Linux ARM64 GCC
and the combined Mac gate and complete the owner checks before squash.
