# Stage 4.11F.3L

545e288b4a4a0103b25235a8c56a38253ff8a5f0 adds Metal/GLSL tiled surfel/light pair dispatch, 48-byte candidate ABI, checked capacities and pair budget. Each candidate contains origin, direction/range and irradiance/shadow flag. Caller owns actual buffer capacities and initialized light/surface records. Dense pair evaluation within selected batches; no spatial light index, compaction, shadow tracing or reduction yet. No builds/tests or main merge.
