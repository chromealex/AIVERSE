# Stage 3C.2G

4faa875d713a55ade2a12e4424d399f143e7f047 adds SparseSdfRuntime::traceFallback with current page table and residency fences. 475c109da859a076a2c05068bdef1184cc1f19e0 adds runHybridFallback composing counter reset/compaction, optional indirect args and SDF trace, direct fallback otherwise. Caller owns pipeline and buffer lifetimes, actual capacities, same-device contract and ray export. No native renderer call site, resolve or radiance shading yet. Metal indirect group size and barriers unverified. No builds/tests or main merge. Next: hybrid hit resolve.
