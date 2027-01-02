# CityNet account lifetime and counterpart review

Implementation 66381837ae.

Base 785ea6cf85. The native city executable and mirror still consume the C++
API. CityNet.h and CityNet.cpp can now wait for their callers.

Compared tests/tests_city_net.inc with tests/fledge/modules/city_accounts_test.fdg.
The new case passed in deterministic and float JIT. An external account starts
empty and the server replaces the forged seat on a purchase and opening.
After disconnect and a new server, another player cannot buy the shop. The
owner returns on a different seat. The server refuses to sell while she is
online. After another disconnect and more than a week, liquidation clears
the owner and business, returns the original 80 percent less fixed rounding
and resets the absence list. The wallet bound is the one in the C++ test.

The city-project, server, broadcast, client and meta handoffs cover content,
admission, account backends, seat policies, authority, traffic and client state.
The city-snapshot-speed stage recovered the 250-unit receive loop, measuring
1.39 vs 1.49 microseconds fixed and 1.40 vs 1.46 float in Release. The city
traffic stage covers incident radius, driver changes and projectile visibility.
The city-direction fix closes the last known continuous float discrepancy.
On arm64 both JIT modes and float Release matched 443/443 rows. The
new test covers the remaining restart and sale path using actual loopback
commands. Production CLI dispatch, listening sockets and CityMirror remain
separate. No C++ was removed by this stage.
