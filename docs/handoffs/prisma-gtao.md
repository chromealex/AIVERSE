# PRISMA GTAO delivery

Compatibility backport for the Genesis viewer. Based on fc8e3ad4c7. Keep the public ambientOcclusion effect and half-resolution buffer.
Check two horizons per slice, open planes, symmetry, depth discontinuities and cost on native and web backends.
GPU-TWIN: exempt — presentation shader only. SIMD: exempt — no CPU hot loop.
Implementation commit 8112992989. Compatibility branch for the viewers only.

## Review checkpoint

The Fledge function in engine/render/shaders/gtao.fdg uses the post.Space interface.
post.fdg is unchanged from the engine port at 0acb733e17. The release tree still uses
PrismaShadersExtra.h. Its kAo body is a portable expansion of visibility with post.world
mapped to pxWorld and post.turned to TUV. In the port call visibility from
prisma_rays.ambient_occlusion after noise2, dropping the old origin offset and sample
average. Do not retain both gathers. No renderer registration or public fields changed.

For each half-slice, nv and nt are the normal components along the view and lateral axis.
The open arc ends at the tangent angle L. The blocked integral from h to L of
2 sin(t) (nv cos(t) + nt sin(t)) is nv cos²(h) + nt (L - h + cos(h) sin(h)).
Normalising by the matching open integrals preserves open slopes. Depth taps per
half-resolution receiver remain 12 on Medium and 24 on High, plus the same five
receiver and normal fetches. Inverse trigonometry adds work. No GPU time measured.

Independent midpoint integration with 256 intervals at 41 view angles, 21 projected
slopes and 33 horizon angles passed 28,413 checks of error, range and monotonicity.
Maximum absolute error 0.00001004 (rounded up). This checks the formula only.
tests/render/prisma_gtao.fdg carries the corresponding test. It has not been run.
No mixed variable vector indexing. No new history, resource slots or resolve variants.

NOT RUN during the quiet period: builds, shader compilation, GPU captures, engine tests,
native and HTML5 demos, profiler and merged-tree quick. Check Metal, GLES, Vulkan and
D3D via ANGLE at grazing camera angles and on thin silhouettes. Compare against AO off
and the previous gather with fixed camera, exposure and quality. Defer integration.
