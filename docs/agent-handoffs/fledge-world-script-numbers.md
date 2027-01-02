# Script numbers in the simulation and compatibility VM

Implementation 3eb2732f2c.

Compared against `6f44f4c845`. The branch at intake reported 31.4% switched and 58.5% written.

## Scope

- `engine/fledge/script_numbers.fdg` writes signed Q16 magnitudes backwards into a 24-byte buffer. The standalone interpreter and native Lua VM use the same rounding, carry, zero trimming and sign rules. The two integer readers share a digit table. The Lua adapter borrows bytes for explicit bases. The standalone reader also tracks the cursor for float diagnostics. Native default conversion still uses Lua.
- `Vm::open` installed the ordered iterator unconditionally before its only prelude. Removed the unreachable Lua implementation and the temporary global raw next. The native iterator still reads values through the table and uses the mixed-key comparator.
- `tests/game/script_data.cpp` exercises both sandbox modes, invalid keys, boolean ordering, hidden globals, fixed formatting and explicit-base simulation input. `tests/fledge/modules/script_numbers_test.fdg` covers carries, minimum and maximum, overflow, invalid bases, embedded NUL and short output buffers.

## Evidence

`python3 tests/tools/fledge_script_numbers.py` extracts the original C++ loops from Git. On arm64 with Clang -O3, 327680 Q16 and 76578 base conversions matched, including every fractional part near zero and at signed limits, all input bytes and bases outside the accepted range. The first exported string reader took 37.206 ns versus 25.808 ns in C++. Switching to borrowed bytes and a lookup table brought the final generated game library to 23.375 ns versus 26.094 ns. Formatting took 20.370 ns versus 56.240 ns. These are medians of nine alternating pairs, excluding Lua stack dispatch.

`python3 tools/fledge/module_tests.py` passed script_numbers, twin_text, twin_base, twin_pairs, race_packing, race_restore, replica_guest, replica_authority, actor_match and actor_history. Repeated the four script modules after the byte change. Direct fixed and float script_numbers tests passed 2/2 each. Temporary space exhaustion interrupted the first native archive, standalone build and benchmark. Repeated the checks serially on the same volume.

The archive command ran out of space while writing its second copy. Rebuilt Script.cpp, nemi_game_fdg.c and script_data.cpp using their CMake object rules and linked the test directly with the game object list from the archive rule and remaining CMake libraries. The native script_data test passed all groups. The ordinary archive and replica CTest still need a clean retry.

Release standalone fixed passed 23/23 CTests. For seed 1, 120 seconds, workers 0, after one warm-up and nine alternating runs against the original `257968fad3` arm64 Release, median simulation times in ms were as follows.

| Scenario | C++ | Fledge | Equal checksum |
| --- | ---: | ---: | --- |
| tests/checksums/games/lua_lab | 607 | 113 | 5f5331f70130c008 |
| racing | 56 | 67 | 8736642723110005139 |
| road_race | 24 | 25 | 06bbb4b8f58a824c |

The first Lua timing invocation used the templates directory and exited 2. Repeated against the tracked test project. The racing workloads still miss the speed requirement. Retain the reference for further work. Both seed 3 fixed race runs with restore at 30 and 600 verification ticks matched the previous results `1925526124564444048` and `49fe9f093949e85a`.

At implementation HEAD, progress.py reports 31.4% switched, 58.5% written, 673682 legacy lines and 406953 left to write.
