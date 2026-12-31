# BW route probes and Bishop saves

Base a3b96dceb2. Registration 6918e1f04f. Implementation cec99de342.

Compared Routes.cpp maySend and BwAIWorld.cpp with game/routes.fdg and
game/bw_ai_world.fdg. Without route definitions both flying and ordinary
sends can travel after the two SendGate checks. Avoid allocating empty
RoutesData for each pair. With no gates or route definitions check just
the lane lengths in the BW matrix. Recheck restrictions each turn. Reuse
the unit row and look up orders, transforms and owners once per march.

The first test driver named a missing routes suite and attempted array
equality on bytes. After switching to route_queries and checking each
element, module_tests.py passed bw_ai_world, route_queries and
bw_ai_controller. The new scene changes gate direction between frames.

## Deterministic Release arm64

Used the 257968fad3 desktop reference link line, original objects, original
seven BwAI sources and generated BW library from that revision. Registered
createBwAIModule version 1 per engine/game/native/Build.cmake. Compared
with the standalone AUTO build of the documented BW project registration.

With seed 3 and one worker, headless_speed.py initially showed a regression
on expert/easy (16 alternating pairs, 217.5 to 237 ms). After the change
the comparison was 227.5 to 215.5 ms. A separate run of eight pairs per
case up to 240 seconds gave the following median loop times. No slower
step or loop was reported.

| Profile case | Ticks | C++ ms | Fledge ms |
| --- | ---: | ---: | ---: |
| easy | 2451 | 226 | 215.5 |
| bishop | 1481 | 105 | 100 |
| ashley | 1961 | 145 | 135.5 |
| custom | 3241 | 312.5 | 306.5 |

## Old save limitation

The strict cross-load failed on Bishop. At tick 780 even the original
binary reading its own 12-second save diverged from uninterrupted play.
BwAI.cpp archives bScan_ but omits the scan arrays. BwAIBots.cpp runs
look when bScans_ is empty. Both cross-loads reproduced the complete
original self-load trajectory through tick 1411 (5e036aa71645b496).
Fledge reading its own sidecar preserved the scan and matched continuous
play through tick 1481 (bef721816859f942).

tests/tools/fledge_headless_bw.py with --seconds 240 --legacy-bishop
checks all four pairings for that case and passed all four profiles.
Default strict comparison remains unchanged. Keep both checks while old
archives are supported. Next profile additional maps and float separately.
