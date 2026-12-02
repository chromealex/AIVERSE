# Stage 2E.34

392ca095150ec6e529db3c480bacfa0137c373c9 removes conflicting sampled bindings 12/13 from Vulkan composite and uses nearest reconstruction on Vulkan; Metal retains guided reconstruction. Gfx.h TextureResources ABI reserves 4..11 for sampled images and 12..15 for buffers. This is a temporary quality divergence, not backend parity. Next implement Vulkan guided reconstruction via separate pass or explicit extended RHI layout. Native application activation, thermal telemetry and GPU validation remain pending. No builds/tests or main merge.
