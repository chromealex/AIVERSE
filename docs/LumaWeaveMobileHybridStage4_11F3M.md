# Stage 4.11F.3M

1a4f7d1b5b4a1c712a5ed2f6f5e5a73de63f94b6 adds Metal/GLSL atomic shadow queue compaction, 48-byte ray records with source candidate index and per-ray range, checked dispatch and counter reset. Counter counts attempted reservations; consumer must clamp and treat overflowed candidates as unknown, never unshadowed. Caller owns actual capacities and synchronization. Spatial light indexing, indirect args, SDF trace and reduction remain pending. No builds/tests or main merge.
