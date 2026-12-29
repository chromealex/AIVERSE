# Lua Lab end states and per-system memory sampling

Implementation a8d62c3999.

Base 25ba69f6bb. The tracker prints 31.3% switched and 56.0% written.
The remote branch remained at 070e654eea during the build hold.

Compared separate in-memory runs of tests/fledge/rules/catalog_check.fdg
with the C++ checksums from tests/checksums/baseline.txt. No changes
to baseline data. All three full fixed-mode games now finish within
the diagnostic guard. Peak RSS was sampled with ps at one-second
intervals. These are compiler runs, not release binary measurements.

| Lua Lab seed | Final checksum | Sampled peak KiB |
| --- | --- | ---: |
| 1 | fb4eba5b78b09493 | 1804512 |
| 2 | b137b821323ec7e4 | 3762176 |
| 3 | 9e268bd3d0da00af | 2215616 |

Seed 2 ran during the weapon and neighbour changes, before the final
neighbour packing variant. Seeds 1 and 3 used the final packing.
Seed 2 previously exceeded the 6000000 KiB guard even after the initial
alliance buffer change. All 32 opening hashes passed again after packing.
The remaining 93 full game and seed combinations are unverified.

New tests/fledge/profiles/lab_memory.fdg wraps installed systems for
5000 ticks with bots, following the native simulation order. Tested via
a temporary link in engine/fledge, passing the repo root. All seven
sampled checksums agreed with the original probe. The last was
17db6ebe80f94a7e. Peak RSS increases inside movement were 161792 KiB,
orders 53952, vision 15840, weapons 9328, cadence 1168 and garrison 0.
The platform-specific sampler counts new process peaks only.

Next run the full binary checksum guard after native generation and
retain isolated processes. Further reduce movement and order allocations.
