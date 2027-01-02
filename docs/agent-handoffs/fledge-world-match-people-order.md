# Reproducing actor matches on Apple Clang

Implementation 4109dd0fd6.

Base 0a1292a3be. Shared progress 31.3% switched and 57.6% written.

## Inputs

All fourteen modes of tests/fledge/match_people.cpp originally differed on
Mac. The operands of a string concatenation made multiple calls into one
mt19937_64, in an order left to the compiler. At seed 77 Clang gave the
first gun damage 33 and range 57.30. The original actor_matches.txt
fixture records 40 and 73.17. Explicit sequencing of the draws reproduced
both rules and map text byte for byte for seeds 77 and 78. fixtureOrder
checks sampled weapon, armor, money, collider and loot values in parsed
JSON before stepping. Four modes then matched the historical digests.

## Native comparison

22e5f6574b recorded six C++ results. 745237da3f extended the list to
fourteen. Reviewed their parents f1d8e34c1a and e6bb3c7fe2, including
ActorModule, ActorSystems, ActorMelee, ActorBuildings and ActorProjectiles.
404e3c7734 subsequently reversed the steering sign in ActorSystems.cpp
for untyped vehicles and VehicleDrive.h for typed vehicles. be771e05bd
applied that change to Fledge. The actor tests already check longer drives
in tests/actor/vehicles.inc. The new steering check enters an untyped car
at rest, asserts yaw equals minus dt/4 after one full right input and
checks the return to zero on the opposite input.

Used isolated Apple Clang C++20 builds on Mac x86_64 fixed, using the
flags and dependencies of nemi_fledge_match_people_tests. For the native
comparison, compiled engine/actor sources and headers from Git, including
the old OrientedBox.h and the corresponding VehicleDrive.h. Recompiled
engine/game/HostSystems.cpp with those actor headers as well. An initial
probe using the current host factory crashed due to mixed actor layouts.
The shared engine and libraries outside those files came from the
current build. No old C++ was added to the engine.

The f1d8e34c1a actors reproduced 13 historical modes. Cars was
289d9845a190afad with the new typed steering and old untyped steering,
then reproduced the fourteenth historical value with the f1d8e34c1a
VehicleDrive.h. The second oracle used the 2b2a783bbe native actors
(including ActorMotor.cpp and ActorSystems.cpp) with the corresponding
typed steering. Only the ten digests changed by that C++ reference have
been updated. All 14 current Fledge results agree.

| Mode | Before steering fix | C++ after fix and Fledge |
| --- | --- | --- |
| Plain | fc992195edb11428 | fc992195edb11428 |
| Mechanics | c273e991a93a0651 | 6487d53d32b20b90 |
| Bomb | d26d0541cdc12af8 | b458629c9476413e |
| Ring | c648c668aedb582c | c648c668aedb582c |
| LastStanding | 635206b43663f756 | f8f200cf97db0ba1 |
| Blades | ab5a8f8ea9a3911c | ab5a8f8ea9a3911c |
| Houses | d982622f304d120c | 4f04954a5b91fc3c |
| Cars | c3bce7b340e338c7 | 519ea90053b15a07 |
| Crowd | 16c01a65da9ca265 | b4165b5f04bbf971 |
| Programs | f12d47d1d5820f85 | 06b8f807e5ed9ab7 |
| Alone | 2eda45bbed48b496 | 2eda45bbed48b496 |
| Hunters | 2be695831167e95e | 5c9a620dffe342d4 |
| Homes | 9a216723baa23257 | 200899e833b5acae |
| Placed | d955962188893211 | 15bd97a47d46fa39 |

## Verification

The final test executable passed both new checks and all 14 modes in
each of the two builds (current Fledge and 2b2a783bbe native actors),
exit code 0 in both. Each exercised 24 seeds per mode, up to 300 ticks
per match. Programs recorded 11,460 splits and 3,776 jumps in both
builds, versus 11,305 and 3,691 before the steering fix.

Manifest JSON and git diff --check passed. No runtime source changed.
CTest itself, float, arm64, Linux and the full suite were not run here.
Next run ctest -R '^fledge_match_people$' on the integrated Mac and
Linux trees and check that both use the same fourteen reference values.
