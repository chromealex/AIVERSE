# Stage 3C.2B

445c3eacf1d9ee8720db91eb6cdb4d34f340427c adds Metal/GLSL atomic fallback compaction, filtering valid exported rays by screen status/confidence and preserving source index in 48-byte records. Counter counts attempted candidates; consumers must clamp to capacity. Overflow selection is nondeterministic. Caller must reset counter in ordered work, validate dimensions/capacities and synchronize. No dispatch wrapper, frame transform, indirect args or consumer yet. No builds/tests or main merge.
