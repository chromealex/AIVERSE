# Headless checkpoint logs

2026-12-29. Port `9e02c2e8aa`, base `23669bd1b9`, Fledge `daf7494932`. Before landing, `python3 tools/fledge/progress.py` reports **31.3% moved and 55.4% written**.

## Normal match

`engine/fledge/game/headless_sums.fdg` implements checkpoint capture, the file for `--checksum-log FILE` and the final checksum line in `apps/headless/main.cpp`. GPU-TWIN and SIMD exempt for serial replay sampling and text formatting.

- Start with `begin(run, build)`. The existing replay owns its seed, tick rate, delay, numeric mode, build identifier and sampling interval. The recorder supplies module, file paths and game data hash.
- Call `observe(rep, run)` after each completed step, following restore verification and before any scheduled save. The default interval from `Replay.h` is 20 ticks regardless of rate. Loaded matches keep absolute ticks. There is no initial row. Samples use `match_run.checksum`, including live reload marks.
- `finish(rep, run)` sets the final tick, full checksum and an independent copy of the executed commands. The log appends the final row even at tick zero or on a checkpoint. Only the text duplicates a boundary sample. The binary replay stores the final checksum separately.
- `write_log(rep, path, write)` takes the host's byte writer. An empty path succeeds without writing. The old CLI ignores a log stream failure, whereas a failed replay save returns 2. `summary(rep)` gives the final stdout line without its newline, including for quiet runs. Hex formatting uses `relaunch.hex16`.

## Related modes

`--record` uses the same checkpoints whether or not a log is requested. `--replay` checks matching ticks and the final checksum and has its own stdout. `--desync-report` and `--desync-diff` inspect named sections. `--verify-restore-at` compares the initial and every subsequent checksum, commands and bots across three restore paths. Save messages use the full checksum at the save tick. Playtests, benchmark modes, Lua twin checks and the actor runner return through separate paths. Actor stdout uses decimal. These modes do not write the normal match log.

## Checks

A temporary macOS arm64 C++ driver used the checkpoint, final checksum and output statements from `apps/headless/main.cpp`, the tick and RNG part of `Simulation::hashHeader` and the engine's Replay, Random and Hasher. The driver supplied a fixture build id and collected text on stdout. No players, module data, live edits or persistent components in this comparison. For samples 0 through 255, the seed is the sample plus one, start tick modulo 23, steps modulo 65, tick rate 20 plus the sample modulo 41 and interval 20, 7 or 1 in turn. Log plus stdout lines total 79,396 bytes with FNV-1a 64 digest `16690690503096703567`.

`tests/fledge/modules/headless_sums_test.fdg` reproduces this digest in both modes. It also checks the empty path, a denied write, a zero-step match, unsigned extremes and the repeated final line. A real HeroDuel starts recording at tick 23, records ticks 40 and 60, includes reload marks and round-trips the log through replay encoding. Mutating a command argument in the match afterwards leaves the replay unchanged.

Direct `fledge test headless_sums_test.fdg` and the same with `--feature float` passed **178/178 each** including imports. Initial compilation required an explicit u64 for the high bit test. Removed the temporary test link. No native headless binary or whole-engine build. Compared LF output on macOS only.

Next, integrate these calls in the normal headless loop and the replay recorder. The native entry point remains in place.
