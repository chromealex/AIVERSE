# Fledge vision dispatch and planetary placement

Target `6.0.0`, base `183c6849c7`. Plans `0135d31fee`, `2b9ea3ed97`, `209b524018` `6e671b6eab`, `5f291e9813` and `2b34577edd`. Implementation `704b2b270a`, `d6e8acd488` `759dff3062`, `8fe5766e75` and `a770c5a5b3`. Corrected the outstanding caller list at `829782198d`.

## Ownership

GameCore already dispatches MatchSystem::Vision to Fledge. Retired the unused native cache definition, test-only sysVision and flat cache / planet C++ adapters with six internal exports. Kept the GPU viewer path, reference switch, snapshot resource identity and on-disk fields. The translator list still describes the historical 2f0b06df1c checkout. The generated library changes include renumbered internal symbols.

Planetary visibility now reads corner heights at the body's offset in the shared surface. The fast path overwrites ordered side lists and trims the unused tail. Reference and diagnostic runs still start empty. The building search preserves candidate order, rounding and seam rejection while returning footprint coordinates by value and reusing scratch coordinates. Compared against GameCore.cpp from `257968fad3` and the previous surface and visibility paths.

The final sight pass uses a direct row offset for cells within the observer's face and walks rays starting at the observer's coordinates. The fallback handles both traversal orders across corners. The checkpoint writer handles four and eight zero bytes with one multiply and reads the component row once, retaining lazy materialization. No change to checkpoint cadence.

## Checks

- Historical C++ Release arm64 at `257968fad3`, the prior mixed runner and direct MatchSystem calls reproduced all six flat and four planetary digests. Native reference comparisons exercise rollback and saves. The final mixed build passed fog_sight, planet_sight and all 20 vision_fast_equals_reference_flat and vision_fast_equals_reference_planet checks.
- `python3 tools/fledge/module_tests.py` passed vision_dispatch, city_vision, vision_los, headless_derived, planet_border, planet_height_rows, script_build, bot_navigation and planet_footprint. Also passed float vision_dispatch, headless_derived, planet_footprint, script_build and planet_height_rows. An initial test used an invalid u8 cast, corrected to typed field assignment and rerun. Two bodies, all six faces, 960 footprint cases and 26166 offsets plus padding and bounds. The visibility test checks ticks 0 through 5, ordered cells, cache hits, overlap, observer changes and independent cell heights.
- Independent ordered traversal for 762 start cells across four face widths and seven radii, including repeated corners. The edge search agrees from every starting column at each edge and one step either side in fixed and float. restore_digest passed in both modes with a byte-wise oracle over 20800 bytes and diagnostic words. Also passed headless_restore, headless_restore_log and restore_checks in fixed mode and headless_restore in float.
- The historic tests/checksums/check.sh baseline still fails for the same 93 of 96 cases documented in fledge-apps-compiled-openings.md. No fixture changes. Ran the original C++ binary against the same packages. Feeding the new Fledge-only lua_lab rules to the original executable gave three different results. Extracting tests/checksums/games/lua_lab with git archive at 257968fad3 for the old runner restored the original Lua scripts and matched all three seeds. Compared the sorted game, seed and final checksum triples for 96/96 at 8fe5766e75. At a770c5a5b3 compared the same 96/96 again, including three seeds with the original Lab scripts. All 32 opening checks matched and 30 catalog templates passed three restore paths from tick zero.

## Performance

`tools/fledge/headless_speed.py`, deterministic arm64 Release, 12 alternating measured pairs after warmup, 1200 ticks, seed 1 and one worker. Require identical summaries and checkpoints. Before the optimizations Planets took 18.28 us per step and 38 ms per loop vs original C++ 17.99 us and 36 ms. After visibility changes alone it still took 38 ms. Placement and checkpoint changes lowered the loop to 37 ms. Final Planets C++ vs Fledge step 18.015 vs 17.030 us, p95 103 vs 103 us, loop 36 vs 36 ms, d775fab8a9e066ae. Skirmish step 63.809 vs 18.717 us, p95 193 vs 31 us, loop 99 vs 35 ms, 3903ba358c23ab26. Both passed.

The native system microbenchmarks repeat tick zero and include a whole state transfer. Earlier measurements over six alternating runs summed across nine flat and six planetary cases gave 8.61 and 4.93 ms on the historical C++ implementation and 118.92 and 118.79 ms on the pre-existing mixed path. They do not measure standalone gameplay. Final six-pair medians for flat and planetary respectively in ms were 8.60 and 4.96 original C++, 118.74 and 118.36 before this stage, 117.61 and 115.82 after. This stage removes dead adapters and retains the existing mixed dispatch. No additional workload was switched to per-call transfer.

## Remaining

The old mixed match transfer is expensive. A separate Planets stress test with --verify-restore-at 0 --verify-restore-ticks 1200 still took 545.5 ms on Fledge versus 461.5 ms on original C++ over six pairs. The ordinary match samples every 20 ticks. The verification path checks every tick. Removing claim and territory only in diagnostic copies pointed to the cost of hashing each grid cell. Keep every check and optimize that path separately. Keep native project factories and protected content on the paths that support them. No GPU execution, cross-platform build or full repository test suite in this stage. Next tackle the remaining native project dependencies for standalone headless.

`python3 tools/fledge/progress.py` reports 673575 of 981936 native lines remaining, down 153, 31.4% switched and 59.8% written.
