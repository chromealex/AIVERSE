# LumaWeave mobile hybrid tracing — Stage 1

Base: main. Policy commit: 11239c86fd0db8e4bb46703a5c13dd9fd1452ff1.

## Delivered
Header-only portable admission policy in engine/fledge/probes.fdg (a header in C++ until 6.0.0). plan selects screen, world and probe fallback based on ready resources, tier and thermal pressure. No GPU dispatch or renderer integration yet.

## Architecture
Reuse existing LumaWeave quality, adaptive budget, mobile fallback and GI infrastructure. Keep direct and indirect energy separate. Per-view history and resource readiness must be explicit. Use camera-relative coordinates for planetary worlds.

## Next
Implement depth-pyramid traversal with reversed-Z and conservative bounds; then sparse SDF clipmaps, probe cache integration, temporal rejection and backend shaders. Integrate with existing RHI and quality controller rather than introducing a second runtime. Radiance Cascades remains experimental. Register skills and run catalog checks after integration.

## Validation and limitations
No build or tests executed. Step counts are initial tuning defaults, not measured performance. Thermal input is supplied by host; no platform thermal sensor integration. Hardware ray queries and probe fallback are policy choices only. Acceptance requires CPU reference tests, Metal/Vulkan/GLES validation and real mobile GPU timings.
