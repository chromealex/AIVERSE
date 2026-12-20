# Workshop simulation measurements for 5.2.0

## Plan on 3c3272df40

The existing Workshop native action test checks admission of all 19 cards across the 11 mechanics and records a 160-tick GameCore replay. Compare it with the same six placed entities and all owners installed without commands. Use the same seed, tick rate and single-thread mode in both cases. Validate the trace first. Alternate warmed repetitions. Report the first 40 ticks covering the command burst as well as all 160. Sample elapsed step time separately from allocation counts, requested bytes and serialized state size.

Scope is the shared simulation cost of one small map. No per-mechanic attribution, rendering, GPU timing or platform extrapolation. The release has no agreed resource limits for these systems. Retain the open performance status pending criteria, target hardware and representative scale. This work adds only a manual test consumer under the existing eleven manifests.
