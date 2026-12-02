# Stage 3B.3

c5762e34a5495662dcba34ffc270a307ceec7504 adds 32-byte aligned page entries, signed relative coordinates, level and physical slot, power-of-two hash table, <=50% load and bounded 32-probe CPU reference lookup. One immutable table per grid/version. Caller must reject failed insertion or rebuild larger table, check physical slot capacity, and perform checked int64-to-relative-int32 conversion. GPU lookup, serialization from residency, buffer allocation and fence-safe table versions remain pending. No builds/tests or main merge.
