# Remote CityNet bots

Base 9b9271a802. Broadcast initialization fix def2f75cb0. Bot implementation e49990aa21.
The integration tree measured 31.4% switched and 58.9% written with progress.py.

## Scope

`engine/fledge/game/city_bots.fdg` follows `apps/city/main.cpp` runBots.
The same game/city_load_run preparation, seat projection, per-player thumb
and wander helpers feed game/city_client on each connection. The project is
prepared before parsing the final colon and the signed decimal port prefix.
Each named bot optionally gets a ticket expiring in one hour. All opened
connections close even after partial dial or mirror setup failure.

The host passes a connector such as net_ways.connect_udp, a monotonic
millisecond clock, a Unix seconds clock and sleep in milliseconds. An optional
view factory takes the prepared project, first client and seed. Its update
follows the extra first-client poll. Polling, command submission, the inclusive
duration boundary, sampling each second and city_load.far keep their order.
An empty group cannot open a mirror and returns a connection error. Only
nonnegative player counts are supported. As in runBots, the elapsed time
comparison treats the duration as unsigned.

## Checks

* With pinned Fledge 7e23e18aa9, JIT passed 14/14 in each numeric mode for
  city_bots, city_client, city_load_run and city_broadcast. The bot tests
  cover the missing port, signed narrowing, partial connection cleanup,
  no welcome, mirror failure and all 201 frames of an inclusive second.
* Ran `python3 -B tests/tools/fledge_city_bots.py <reference-build> --release`
  against both Darwin arm64 references. Each matched 342 outgoing packets
  byte for byte including their timestamps and sender, 18 JSON reports and
  all status codes. The helper extracts the original runBots and wander,
  compiles the original CityNet and injects loopback connections, fixed
  clocks and sleep. One, four and twelve peers use empty, malformed and
  valid keys respectively. The fourth peer in the four-player group never
  gets a welcome.
* Median elapsed ms for three virtual seconds, five repeats after warmup,
  including project setup, client loop, peer packet capture and reporting.
  These sub-millisecond samples are local comparisons only.

| Mode | Runtime | 1 | 4 | 12 |
| --- | --- | ---: | ---: | ---: |
| Fixed | C++ | 0.089 | 0.156 | 0.373 |
| Fixed | Fledge | 0.080 | 0.139 | 0.311 |
| Float | C++ | 0.097 | 0.160 | 0.382 |
| Float | Fledge | 0.081 | 0.139 | 0.329 |

The first JIT attempt exposed FDG0020 when the broadcast module read a
second global alias of project.EMPTY_PREMISE. It now reads the existing
value at the point of use. The larger test run exposed one remaining
reference to the old alias in city_broadcast_test, fixed in b8ca3f179e. Two test callbacks needed named function bodies.
The first Release probe used an unsupported explicit byte cast. It now
stores the checked integer directly.

## Next

Wire the host and mirror factory into the city CLI and test with a real
UDP listener. Only the mirror callback contract was exercised here. This
stage leaves the native entry point and build selection intact.
