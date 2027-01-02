# City mirror in the local match

Implementation 9d3c435ce1.

Baseline 9b9271a802. The original CityMirror.cpp and CityMirror.h are identical to 257968fad3.
The new game/city_mirror.fdg attaches a command sink, applies snapshots, prunes far units,
predicts the pilot through city.fdg and forwards events only to collectors. The local world never steps.
Detach explicitly when retaining a local match. Native callers still use CityMirror.

Two city_mirror_test.fdg cases passed under JIT in both numeric modes. They cover loopback
movement, local tick zero, stale units, shots, chain event payload and clearing, cash, debt,
ownership and tenancy. An initial test used angle zero for east. Corrected to quarter turn.

Run python3 tests/tools/fledge_city_mirror.py BUILD --release with each original Release build.
Each mode matched all 120 frames for shown count, local tick, hero position in Q16, alpha
and command count, including start, stop and disabling prediction. Seven samples of 20000
updates after the last packet on arm64 gave median C++ / Fledge ns per update of
31.29 / 22.40 deterministic and 30.34 / 21.94 float. This measures interpolation without
prediction or new packets. It excludes network and server costs. Next connect runBots.
