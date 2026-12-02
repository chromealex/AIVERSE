# Stage 2E.11

Commit 4f74e4df3975aacd70da748d9f13696b38db0957 adds LumaWeaveHybridFusedDispatch.h: 464-byte uniform ABI, pipeline creation, budgeted RGBA32F output allocation and checked dispatch with layout and parameter validation. Caller owns resources and synchronization; budget covers output only. No renderer wiring, ray clipping or radiance resolve yet. Native depth compatibility and shader compilation remain unverified. No builds/tests or main merge. Next: clipping and resolve, then per-view orchestration and PRISMA integration.
