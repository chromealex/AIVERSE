# Stage 3C.3

464179f6a42aeca75d5491d99e7303614dd8567d adds shared Metal/Vulkan clear and scatter kernels mapping compact SDF results to dense pixel-indexed 32-byte records. Screen UV/status remains in original texture. Clear before scatter; source indices must be unique, count clamped and capacities validated. No final source selection, shading or RHI dispatch yet. No builds/tests or main merge. Next: checked clear/scatter dispatch and radiance resolve.

# Stage 3C.3

Commit 1b6750cf2b77af0fb59a61986efd7b446cd3044a adds bounded missing-page selection using a max heap, deterministic tie breaking, normalized brick distance and LOD penalty. Pending callback suppresses duplicate requests. Complexity O(P log K), temporary storage O(K); full scan remains. Host must supply matching grid and pending state. No generation scheduling, GPU upload or fence implementation yet. No builds/tests or main merge.
