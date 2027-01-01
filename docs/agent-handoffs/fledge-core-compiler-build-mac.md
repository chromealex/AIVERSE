# Compiler, rigid bodies and Mac integration

Checked the integrated tree at 093409cc7c with generated core and game
46b8bd3292. The editor package import repair follows at 5e516e2571.
Fledge PR 149 merged at 82c0dd9f. The engine-next merge with daf7494932
keeps both cells.box and the physics package. Built 7e23e18aa9 with cargo
build --release --locked, fetched the five projects with --locked in a
clean home and regenerated all 21 version markers. See
[fledge-sim-rigid-integration](fledge-sim-rigid-integration.md) for the
450 C++ comparisons, JIT and Release checks, old save limitation and audits
still needed. The forest demo opts in explicitly.

The full macOS module_tests.py run spanned fixes. Exit 1, 1429 passed,
24 skipped, 18 failed. Separate reruns passed headless_rules and mod_tick
after the Lua diagnostic fix, shared_triggerlab with the templates set,
cave_trials in both modes and the six editor invocations after restoring
their dependency links. That leaves seven failing invocations. The old
run has the same observed values at bake.fdg:670 (four), capture_rig.fdg:217
(two) and road_view.fdg:1043 (one). No golden sums were updated.
Compare intermediate C++ and Fledge values before changing calculations.

Release arm64 Skirmish, deterministic, one worker, seed 1, twelve alternating
pairs after warmup against 257968fad3. Median loop at 1200 ticks 102 to
88 ms, mean step metric 66.54 to 60.38 us and p95 202.5 to 202.5 us,
checksum 3903ba358c23ab26. At 2400 ticks 255 to 225 ms, 86.64 to 80.59 us
and p95 235.5 to 230.5 us, checksum 6b8c4058502650e5. The earlier concurrent
build measurements were noisy. This does not cover every mode. Actor server
warm 20 ticks 1.500 to 1.089 s, cold 0.932 to 16.549 s under I/O contention.
Repeat cold start separately before claiming parity for that workload.

The full Mac build passed after resolving recording and Metal link errors
and the Finder staging race. Native recording checks passed 62 assertions.
A second build after regeneration and the 24 selected CTests were running
when this record was made. Report the final statuses separately.
Next isolate the three pre-existing checksum differences and check the
remaining consumers of the native compatibility runner before retirement.
progress.py reports 31.3% switched, 58.3% written, 264918 lines ready.

## Final results and AUTO integration

The repeat Mac build at the regenerated revision completed successfully
through nemi_client (100%). All 22 fledge_headless_* cases in that build,
markup_causes and markup_causes_metal passed, 24/24 in 701.48 s.

At 4149dd9e67 the combined fixture passed fledge_community_auto.cmake and
fledge_headless_auto.cmake after resolving the shared selection fixture at
2c0106f421. See [independent host](fledge-apps-community-independent.md)
and [planet selection](fledge-world-planet-headless-physics.md). CMake
selected the normal Fledge planet installer with the optional physics
target present. Run the paired binaries built with physics enabled next.
These two build selections leave the old sources for other consumers.
