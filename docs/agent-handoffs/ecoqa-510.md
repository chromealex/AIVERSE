# Ecology performance recheck

Base 16a91f03b481ae200ec13ceb3d7c1fbc4f826fca.
040724c6f00dbad615e1b7ee4f443d1f4f3c71e6 added tests/planet_ecology_bench.cpp.
The initial probe required the CubeSphere translation unit. Linking it
resolved the missing symbols. Planetary smoke runs completed for both
habits, then the combined probe compiled. The longer planar run spans
16384 simulated ticks. Extend the tree lifespan beyond that period to
keep the full cohort active. Next record separate processes per fixture.

ed1ad467634284a9541ab8702c786ebca053a6c9 changed the lifespan in
tests/planet_ecology_bench.cpp. See [command](../evidence/eco-510-ed1ad46763.json)
and [log](../evidence/eco-510-ed1ad46763.log.txt). Set B and TMPDIR to
a writable task directory under the build root. Apple clang 17, arm64,
-O2, fixed arithmetic, one fresh process per fixture.

| Scenario | Records before / after | Children with lineage | Samples | Mean CPU ms | Wall median / p95 / max ms | Peak RSS bytes |
|---|---|---|---|---|---|---|
| Planet grass | 3968 / 4096 | 128 | 32 | 11.569 | 9.637 / 19.496 / 25.253 | 91176960 |
| Planet trees | 3968 / 4096 | 128 | 32 | 48.264 | 47.047 / 58.755 / 59.206 | 94633984 |
| Flat trees | 63488 / 65536 | 2048 | 512 | 30.317 | 30.534 / 32.343 / 37.758 | 1189625856 |

Each sample is a scheduled update of 256 plants, once per 32 ticks.
The first active update is included. Two passes worth of slices use
the default flat limit or the planetary binding limit. The benchmark
checks processed counts and matching newborn histories with parents.
The planetary fixture occupies one face of a 1024 m sphere. Flat roots
are 30 m apart. RSS includes fixture setup, allocator and live state.
No time or memory threshold was specified. The 59 ms planetary forest
peak and flat process footprint above 1 GiB merit profiling before
assuming smooth frame delivery. This measures CPU simulation only.
It does not measure rendered frames, GPU execution, photo foliage,
Studio integration, other platforms or the full world pipeline.

2b770b11882f7fd8e534645ad2df6970f29a61ea saved the measurements.
0306330fc1b661fa4d4c4af53c85459f7902c555 linked them in
docs/features/living-ecosystem-traits.json and docs/features/grass-ecosystem-traits.json.
Both structural checks and the partial compliance audit passed.
Both --ready runs still report platforms, publishing and a stale prior
suite report. Repeat the original integration suites and keep the new
benchmark evidence. Mac quick NOT RUN on this branch.
