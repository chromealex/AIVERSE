# Headless options · 2026-12-29

Port `66cf2d528b`. Reference `apps/headless/main.cpp` at `4202467356` (Args, main and play).
All 49 switch names match. `engine/fledge/headless_options.fdg` owns the
argument list, defaults, last-write semantics, flag values, two-argument
diff, restore constraints and dispatch order. It does no I/O.

Use `parse(args, default_project)` without argv[0]. The host supplies the
templates directory plus `/skirmish`, handles failures as exit 2, and applies
`planet_hpa` to `NEMI_PLANET_HPA` only for 0 or 1. Read the module for actor
selection only if `needs_project`. Dispatch with `mode(a, actor)`, then
`play_mode(a)` inside play. Check `validate_grid` before playtest and
benchmarks, and `validate_restore` after loading the match and its tick.
The parser returns errors for malformed numbers instead of allowing an
uncaught C++ exception. Observer thresholds accept finite decimal prefixes
and exponents. Hex floats, NaN and infinity from libc stod are outside this
grammar.

Direct tests of `tests/fledge/modules/headless_options_test.fdg` from the
engine package passed 20/20 with imports in fixed mode and 20/20 with
`--feature float`. The numeric fixture uses the original Args and argv loop
in a standalone harness with `engine/core/Fixed.cpp`, a supplied default
templates location and no execution. For 4096 lists, 13 folded fields per
list, the C++ and Fledge sums were 5796610619352555078 (fixed) and
662197794330491515 (float). The initial corpus included a max-seconds value
wrapping to zero with restore enabled. The parser correctly rejected this.
The numeric comparison now starts at 4294967297 and the error has its own test.

No full build or all-module run at this stage. Next connect the host, existing
match setup, replay, and reports. Keep the native entry point for now.
