# Playtest and softlock output across hosts

Implementation d37b416872.

Base b20237c3d3 and compiler 7e23e18aa9. Last shared measurement
31.3% switched and 58.4% written. Regenerate nemi_game_fdg.

playtest_output.fdg owns the repro command, replay path, map, maximum
duration, result, incidents, softlock diagnostic text and exit status.
The host supplies resolved paths, retains the project factories and
writes artifacts. The standalone host retains its write errors. The
first check caught an omitted findings list, restored before testing.

New tests cover script failure, playerless draw, half-second rounding,
map override, all four softlock verdicts and ordered diagnostic lines.
Both numeric modes passed eight tests including imports. In the merged
tree module_tests.py passed twelve modules covering these cases,
playtest files and setup, avoidance, sparse movement and flat paths.

On arm64 Release, compared the previous compatibility runner to the
relinked host and previous standalone to the merged runner. The four
observed matches from fledge-apps-playtest-run.md matched for both
pairs including run bytes. Skirmish, perk_arena, underlord and boss_arena
softlock outputs, JSON and status matched with and without frames.
All eight live softlock cases returned safe. Other statuses were tested
with fixtures. No whole editor or engine build was run here.

## Combined match timings

Combined 8b5b397de9 avoidance and f32eaeffce blocked paths. Rotated
Skirmish seed 7 workers 0 with dump after one warm-up, 21 runs each.
Median wall and simulation time in milliseconds.

| Length | C++ 257968fad3 | Fledge b20237c3d3 | Combined |
| --- | ---: | ---: | ---: |
| 60 seconds | 115.51 / 97 | 107.81 / 99 | 64.95 / 56 |
| 120 seconds | 265.29 / 247 | 271.08 / 263 | 144.39 / 135 |

All normalized stdout matched, including checksums 640ddf7bef24bc00
and e3ecb1b0cd5666b8. All eight roster scenarios matched the prior
native and standalone executables. Compared full checksum logs and
cross-replayed between the original and new builds for seeds 1, 7,
42 and 17 at 180, 120, 300 and 140 seconds with 0, 4, 0 and 2 workers.
Every checkpoint matched. Timings only cover standalone fixed matches.
