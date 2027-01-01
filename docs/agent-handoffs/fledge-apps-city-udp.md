# Real city traffic in standalone network builds

Implementation 23b8410930.

Baseline 38a59ed0ec. The network selection in apps/server/fledge/Default.cmake
now builds nemi_city from apps/city/fledge/main.fdg alongside server, netbot and
battle. CMake passes the same rule inputs and UDP sources to build_battle.py.
The native engine libraries are still needed by tests and the client. Configurations
outside standalone networking keep apps/city/main.cpp.

Configured tests/tools/fledge_network_targets for macOS arm64 Release with the pinned
checkout and AUTO, built nemi_city and ran CTest fledge_city_udp (1/1). The test runs
a four-second listener on a dynamically assigned port with two authenticated bots,
checks both directions of traffic and confirms the local mirror stays at tick zero.
Ran tests/tools/fledge_city_udp.py CITY --native ORIGINAL. All four combinations of
the original x86_64 C++ binary and the new arm64 executable passed with content
e657f68260efa333. The first mixed invocation preceded completion of the CMake link.
Reran after the target existed. No public network or external accounts were used.

The arm64 Release comparison in fledge-apps-city-cli.md used this CMake binary.
For 120 virtual seconds with 12 clients, median elapsed time over 11 runs was
72.57 ms for C++ and 52.46 ms for Fledge. Average step times were 22 and 18 us.
The authority and persistence checks are in fledge-media-city-serve.md. Verify Linux
and universal binaries separately before broadening the platform defaults.
