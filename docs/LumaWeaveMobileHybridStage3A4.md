# Stage 3A.4

Commit d95eeb2e22a2a781f6342b097520654cf6810625 adds bounded owner-thread SdfJobs with priority selection, revision replacement, unique tickets, cancellation, retry and checked publication. Workers must return results to owner thread; no worker pool or actual generation is implemented. Priority supplied by caller; take scans entries linearly. Cancellation does not erase resident data; stale resident invalidation and eviction must be handled separately. No builds/tests or main merge. Next: geometry invalidation and brick generation, planetary frames, Metal/Vulkan GPU pool.
