# Stage 3C.2 prerequisite

Explicit localSizeX/Y in ComputeDesc and Vulkan VCompute, hardware workgroup limits and ceil dispatch dimensions. Default 64x1 retained; fused Hi-Z opts into 8x8. Final X correction 509e4e556ff5f003d90dba95da85034c0f675433. Other hybrid 8x8 shaders must be audited and configured before GPU acceptance. No shader reflection verification, builds/tests or main merge. Fallback queue itself remains next.

## Follow-up
Commit 4a14bb421740c15e520481940a3c91c23fdb8ae5 adds overlap-preserving scroll with peak budget covering both tables. Linear CPU scan, no GPU upload. Caller owns revision invalidation and slot lifetime. No tests or main merge.
