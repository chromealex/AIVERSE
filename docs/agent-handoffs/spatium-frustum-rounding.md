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
