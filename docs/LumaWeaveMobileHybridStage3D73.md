# Stage 3D.7.3

Commit f5b7f30265facc07fe7aaddc49a9a65917d6a826 adds genre-neutral geometry change events with entity/generation identifiers, before/after region bounds, monotonic global revision, bounded dirty tracking and exact revision acknowledgement. Missing required bounds trigger global invalidation. Host must resolve ECS world transforms, supply events, propagate changes across regions, use matching truncated radius and acknowledge only after all consumers process changes. No actual ECS subscriptions, per-brick revisions, GPU invalidation or tests yet. No main merge.
