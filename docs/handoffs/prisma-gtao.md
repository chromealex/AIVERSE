# PRISMA GTAO delivery

Compatibility backport for the Genesis viewer. Based on fc8e3ad4c7. Keep the public ambientOcclusion effect and half-resolution buffer.
Check two horizons per slice, open planes, symmetry, depth discontinuities and cost on native and web backends.
GPU-TWIN: exempt — presentation shader only. SIMD: exempt — no CPU hot loop.
