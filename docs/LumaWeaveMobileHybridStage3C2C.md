# Stage 3C.2C

892a9126326a0e32c92e30f537357be85f8c75bb adds Metal/Vulkan pipeline creation, bounded queue/counter allocation, checked ordered counter reset and dispatch. Uses 64x1 Vulkan workgroup ABI. Caller owns actual buffer/texture capacities and fences; failed reset or dispatch invalidates queue. Counter can exceed capacity and consumer must clamp. No indirect argument generation, coordinate transform or SDF consumer yet. No builds/tests or main merge.
