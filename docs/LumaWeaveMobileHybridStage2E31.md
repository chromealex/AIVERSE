# Stage 2E.31

75a8368e9eb9e77df0036351d26ce308c31dfaa7 adds optional four-tap signed-oct normal and depth guided reconstruction directly in Metal/Vulkan composite. 90d4d3c9320a74ac93ad9c413af56ae8b11e2bed forwards guides through bridge; f35449c51eb9dd87379aff45f1cf58c7429fc3b7 supplies current scene guides. No extra full-resolution effect targets. Nearest fallback without guides. Raw depth weighting (256) and normal exponent (16) provisional. Requires ten sampled bindings; verify Vulkan TextureResources layout capacity, Metal depth sampling and shader compilation. Native activation and real timing/thermal signals still pending. No builds/tests or main merge.

## Additional integration
Commit fb6dafdc325c61f9aaa155c901b7c62b4fda46f8 adds mobile governor integration, unique completed frame serials and per-view quality ceilings. Legacy policy remains default. Host chooses priority by acquisition order; no automatic eviction or native telemetry polling added. No builds/tests or main merge.
