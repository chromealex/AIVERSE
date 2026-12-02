# Stage 3D.8.3.19

Commit 5074937524de6efd5e90322d18f5edcd2c3c784a adds shared Metal/Vulkan compute interval composition, mesh error allowance, truncation radius, unknown propagation and checked RHI dispatch. Requires matching sample coordinates and complete source coverage; caller provides certified mesh error including arithmetic and truncation consistency. Unsigned nearest-surface union only, not signed CSG or cave subtraction. No unified owner wiring, native scene integration or builds/tests yet. No main merge.
