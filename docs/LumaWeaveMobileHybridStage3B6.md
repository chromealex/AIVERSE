# Stage 3B.6

4c9d465b1984f182591d0a25cb4a3edae50cff96 adds shared Metal/GLSL sphere tracing function with finest-resident LOD fallback, bounded iterations, normalized direction, conservative advance, unknown on zero progress and approximate hit/clear/unknown output. Hit threshold is heuristic, not exact intersection; error must cover quantization, source and arithmetic. Caller supplies finite validated level metadata and complete coherent geometry. No standalone entrypoint, normal recovery, RHI dispatch or hybrid integration yet. No builds/tests or main merge.
