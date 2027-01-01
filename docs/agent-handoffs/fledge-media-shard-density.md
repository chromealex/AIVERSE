# Compact shard neighbourhoods

Base ab3f93cae2, implementation 18ff022ffe. Shared progress.py on the
base reported 31.4% switched and 59.1% written. This is a performance
change to the Fledge server and rule step. It changes no file readiness.

The dense 200-person step spent about 75 microseconds just on nearby
queries. Replacing short sorted merges with insertions gave little benefit.
WorldShard now builds a prefix index over the frozen, ID-ordered view.
One ID enters nine ranges. A short query visits one such range, retains
the original 3D squared-distance test and returns the same ordered prefix.
The grid has at most four interior cells per entity plus a border. At least
64 visible points are needed. Bounding the halo and coordinates protects
fixed-point arithmetic. The radius is limited to 63/64 of the cell pitch
to leave room for rounding on boundaries. Wider queries, extremes and
sparse scenes retain world_regions.near. The original grid stays available,
so compact worlds pay for both indices. No generated file needs updating.

The crowd step keeps each walker row across appends, which cannot reorder
existing pool rows. It looks up a friendly recipient only when the stateless
draw allows a gift or the last departure step can transfer a purse.

## Verification

On arm64 Darwin with Fledge 7e23e18aa9, shard_density, shard_cluster,
shard_trial and world_shard passed 16/16 per mode. The new differential
tests compare every returned index with the original query at duplicate
points, grid boundaries, radius cutoffs, vertical offsets and negative
coordinates, including halo violations and sparse fallback.

Ran tests/tools/fledge_shard_trial.py and tests/tools/fledge_shard_cluster.py
against both matching native builds. Also ran the latter with only the
population changed from 60 to 200 in the two probe bodies. Each comparison
matched 12/12 runs in each mode. Median milliseconds after a warmup and
three samples, including the C++ reference from ShardTrial.cpp.

| Case | C++ fixed | Fledge fixed | C++ float | Fledge float |
| --- | ---: | ---: | ---: | ---: |
| 200 spread step | 0.05367 | 0.04238 | 0.03858 | 0.03550 |
| 200 gather step | 0.04929 | 0.04217 | 0.03554 | 0.03250 |
| 3013 spread step | 0.83258 | 0.39821 | 0.72808 | 0.31471 |
| 60 clean | 17.257 | 13.841 | 17.040 | 13.091 |
| 60 loss | 19.839 | 16.089 | 19.652 | 15.204 |
| 60 balance | 22.276 | 17.369 | 21.690 | 16.351 |
| 200 clean | 58.475 | 42.272 | 57.860 | 40.185 |
| 200 loss | 64.801 | 47.344 | 63.984 | 44.855 |
| 200 balance | 73.516 | 52.128 | 73.199 | 48.279 |

Step timing excludes index setup. The 70-tick cluster timings include it.
To check that work was not just moved outside the timer, also rebuilt
the old Fledge modules from ab3f93cae2 and alternated old and new binaries
four times, three samples each after warmup. All result fields matched.
In clean, loss and balance order the fixed 200-person medians fell from
53.850/59.854/66.786 to 42.380/47.817/51.842 ms. Float fell from
51.427/57.096/63.338 to 40.607/45.712/49.493 ms. At 60 the compact
index is disabled. Fixed varied within 0.5% (13.932/16.073/17.237 to
13.972/16.013/17.321), float improved from 13.719/15.686/16.899 to
13.346/15.448/16.556. These local medians do not establish timings on
other CPUs. Next exercise the real consumers before switching their hosts.
