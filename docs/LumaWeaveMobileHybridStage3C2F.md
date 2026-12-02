# Stage 3C.2F

621eaec1a5a083768d916a55a04c19b2ee543c02 adds checked direct/indirect fallback trace dispatch, StorageUniforms layout, buffer alias checks, orthonormal transform validation and ray-step budget. Caller supplies valid page version, actual capacities, matching page mask/brick count, ordered indirect args and residency slot fences. Metal indirect group size and barriers remain unverified. SparseSdfRuntime integration still pending. No builds/tests or main merge.
