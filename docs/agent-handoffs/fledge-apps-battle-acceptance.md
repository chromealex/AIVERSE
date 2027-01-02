# Hosted battle acceptance in standalone network builds

Implementation 36c330cab7.

Compared the original target and tests/net_mobile/battle_tests.cpp with
the Fledge suite in de3bc5fed4. The old target pulled UnitBattle.cpp
and the removed directControlBotCommand into a build of all tests.
NEMI_FLEDGE_NETWORK now registers the same target and CTest name using
the locked runner. The native fallback and editor remain unchanged.
Run the suite serially with the installed templates and real loopback.

The lightweight network fixture configured on arm64 with headless enabled.
CTest nemi_battle_tests passed in 61.88 seconds. Its four groups reported
6, 5, 8 and 2 passes respectively, zero failures. This includes the UDP
echo and installed topdown_arena. The target is a CMake utility, not
a standalone test executable. The full editor build remains unverified.
Next verify the standalone programs and community host.
