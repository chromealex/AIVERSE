# Stage 3C.3B

00be9ff75b77f8103919719f4c8430d35a908a25 adds checked dense hit allocation and ordered clear/scatter dispatch. 543b2d1a90a3dbe994c5a30cb1e5483dfa8acc32 adds shared shader source selection policy: confident screen, approximate SDF hit, low-confidence screen, SDF clear, unresolved. This is a policy helper, not yet invoked by radiance resolve. Caller owns capacities, fences and synchronization; source indices must be unique. No builds/tests or main merge. Next: radiance resolve and runtime ownership.
