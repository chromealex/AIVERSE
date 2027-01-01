# Shared group benchmark

Base a9193ba27a, implementation ca30eac22c, compiler 7e23e18aa9.
tools/fledge/progress.py reports 31.3% switched, 58.4% written,
674001 legacy lines, down 41. Regenerate the game library before use.

MatchCall::GroupBenchmark now shares the first eligible combatant, row
selection, planetary goal, entity spawning and order with standalone.
The host settles the loan before submitting the order and continues to
step project-specific systems. Shared Fledge sampling takes live offsets
and motion flags. The radius still depends on the original group size.

## Checks

Ran 11 headless_bench tests on both numeric modes, then the four group
tests with the added memory check in both modes. Initial test compilation
required a mutable V3 and inferred i8 elements. Group failure leaves the
match checksum unchanged. The test reads the command wire format, checks
distinct live entities, the arrival boundary and the last histogram bin.

Compared the previous native arm64 Release runner to a native rebuild with
the new game object and a standalone Release build. Flat and planet use
the fixtures in headless_bench_test.fdg. Skirmish uses its default map.
Used --seed 7 --workers 0 --max-seconds 2, NEMI_BENCH_HIST and groups
of 8 with --profile or 5000 for rejection, flow on and off. Checked exits,
mean, histogram, presence of profile, group type, arrival, peak fields and
checksum. The first run differed on Skirmish peak MB. A native sizeof
probe gave 376 bytes per field and 24 per nested vector descriptor on
this host. Fledge now counts those headers and logical element lengths.
It cannot see spare C++ capacity. The revised standalone matched all 12
cases. The compatibility runner used the native field byte counter.

## Performance

Twelve measured rotations after a warmup, --quiet --max-seconds 10,
same seed and workers. Median process times in milliseconds.

| Map | Units | Flow | Native before | Native shared | Standalone |
|---|---:|---|---:|---:|---:|
| Flat | 32 | off | 63.82 | 64.37 | 23.87 |
| Flat | 32 | on | 57.33 | 58.24 | 12.53 |
| Planet | 8 | off | 92.16 | 93.37 | 11.89 |
| Planet | 8 | on | 103.85 | 105.82 | 12.77 |
| Skirmish | 64 | off | 304.76 | 305.83 | 42.62 |
| Skirmish | 64 | on | 318.45 | 320.09 | 30.98 |

The compatibility host still costs 0.55 to 1.97 ms extra in these
measurements. The standalone runner was faster in every case. The arm64
linker warned about reducing common-section alignment. Next move status
and dump output to the same Fledge player iteration as standalone.
