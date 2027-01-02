# Standalone city command dispatcher

Synced 38a59ed0ec. Registration adbc4e4c19. CLI and builder 583ecf5dc9.
Tests 1ed7f488be. Requires city_serve from 586d207ddf. Last integrated
progress.py reading was 31.4% switched and 58.9% written.

## Scope

- `engine/fledge/game/city_cli.fdg` follows the pairwise parser in
  `apps/city/main.cpp`. The first argument is load, serve, bots or ticket.
  It accepts signed decimal prefixes, applies duplicate options in order
  and ignores an unmatched final option. All 20 options use the same
  defaults as native. It preserves the ticket expiry clock and the
  distinction between usage errors and exceptions.
- `apps/city/fledge/main.fdg` supplies file access confined to the project,
  the compiled rule binding, wall and monotonic clocks, Linux VmRSS, console
  streams and real UDP. The listener binds to loopback as in the original
  `UdpListener::open(port,true)`. Bot connections use the given destination.
  The first mirrored bot polls CityNet and updates the local mirror. The
  server alone advances the world. The dispatcher calls the existing
  city_load_run, city_serve, city_bots, city_mirror and ticket implementations.
- `tools/fledge/build_battle.py --app city --release OUTPUT` supports both
  numeric modes and optional --rules, --rules-project and --rules-map.
  Project scripts require compiled bindings. The load API retains its
  existing limits of 1–250 players and nonnegative seconds. The bots
  duration retains the native unsigned conversion. Use nonnegative values.
  UDP is plain. A ticket controls admission and does not encrypt packets.

## Checks

The first check rejected a generic reader capturing a host callback that
could retain a GPU pointer in a streaming worker. The project-specific
file reader now captures only the project directory. A first unit test
used invalid empty callbacks, replaced with named functions that assert
on unexpected I/O. `city_cli_test.fdg` passed 2/2 under JIT separately
in deterministic and float modes. Tests include all option pairs,
invalid keys, expiry, project error precedence and RSS conversion.

Ran the complete CLI built with the pinned compiler 7e23e18aa9 against
a fresh arm64 Release reference from the same native main, CityNet,
CityMirror and CityMeta with the reference engine libraries. The initial
link missed the meta service. Adding its original Service.cpp fixed it.
Run `python3 tests/tools/fledge_city_cli.py NATIVE CITY --repeats 11`
and repeat with `--seconds 120`. The test uses no external network.
Eight failing commands matched both streams and status. Tickets for the
same synthetic key, name and expiry matched byte for byte. Composed rules,
a selected map, nested patches, reconnections, both replication policies
and all report fields except durations, CPU share and RSS matched.

## Release timing

macOS arm64 deterministic. Each row gives the median of 11 alternating
runs after warmup. Step is the original CLI's reported average rounded to
microseconds. Wall time in ms includes process startup and all output.
The CMake executable was built in the integration tree with NETWORK=AUTO.

| Seconds | Players | C++ step | CMake step | C++ wall | CMake wall |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 4 | 1 | 2 | 1 | 15.24 | 4.79 |
| 4 | 4 | 8 | 5 | 15.98 | 5.38 |
| 4 | 12 | 23 | 18 | 18.07 | 7.03 |
| 120 | 1 | 2 | 1 | 21.06 | 7.97 |
| 120 | 4 | 8 | 5 | 34.94 | 17.48 |
| 120 | 12 | 22 | 18 | 72.57 | 52.46 |

Also tested the direct --release compiler output. Its step medians at
1/4/12 players were 2/6/23 us for both durations. In the 120 second
12-player case C++ measured 22 us. Concurrent builds initially caused
erratic wall timings (up to 146 ms even for short loads), so compare
uncontended startup separately. The CMake run above was faster on both
measures at every size.

The integration owner is testing actual UDP with native peers and CMake
selection separately. No claim here about live player admission, physical
clients, float Release or sustained memory use. Keep the native target
until the project and platform checks have passed.
