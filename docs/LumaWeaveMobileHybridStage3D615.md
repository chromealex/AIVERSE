# Stage 3D.6.15

Commit 2de9be18778d53b8ebdd6b11b15a6fef85af4561 adds bounded GPU storage copies of retained packed bricks and page records between arenas. Destination pages and slots must be unique; physical slot must remain unchanged. Host supplies actual matching arena dimensions, validated resident source identity/revision/generation, cleared destination mappings, leases and synchronization. Partial failure requires discarding incomplete snapshot. No automatic copy planning, slot remapping, residency integration or overlapping reader improvements yet. No builds/tests or main merge.
