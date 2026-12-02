# Blocks E6-E7

587243fe906250e910c8e3df1a901d341bddbf23 adds per-world/camera/effect double-buffered GPU history, aggregate byte and entry limits, epoch invalidation, fence-gated leases and explicit idle shutdown. 128 bytes per low-resolution pixel per key. Conservative CPU fence gating can skip frames in flight. Host owns epoch, submission and native invocation. Allocation failure quarantines entry until idle shutdown. No builds/tests or main merge.
