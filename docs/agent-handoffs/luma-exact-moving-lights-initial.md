# luma-exact-moving-lights — initial handoff

Owner: lighting
Branch: museum/corridor (see docs/handoffs/museum-corridor-2026-11-29.md for SHAs)
Architecture/API: Luma Exact tier, bounded fitted clusters, static-grid composition, LumaLightChoreography.
Changed paths: docs/features/luma-exact-moving-lights.json
Tests: Vulkan/CPU run (see handoff); Metal NOT RUN.
Risks: Metal untested; M-series frame time unmeasured; host waits for the previous Luma compute.
Next: Mac verification (lighting_luma_gpu, run.command stills/walk), then multi-buffered Luma sources if needed.
