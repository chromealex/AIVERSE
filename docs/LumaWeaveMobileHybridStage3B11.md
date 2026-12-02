# Stage 3B.11

b1843eb0cce82ba4611b64f32ba03c167608ae45 adds monotonic global minimum revision barrier, removal of older resident bricks, stale upload rejection, LRU pressure eviction attempt and explicit verified-idle shutdown. Global invalidation is conservative but expensive; local revision tracking remains pending. Same-revision cancellation must still be enforced by CPU job tickets. Eviction may not free a slot until GPU completion; retry later. No builds/tests or main merge. Next: connect CPU streaming and hybrid ray fallback.
