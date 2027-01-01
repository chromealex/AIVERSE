# Mixed network room in CTest

Implementation a162ba45c5.

Compared the native server and netbot room lifecycle with the two
standalone Fledge programs built for deterministic macOS arm64.
The test uses the loopback binding introduced in 65b7b20ec9.

- Direct run of tests/tools/fledge_server_netbot.py passed. The UDP
  creator received slot 1 and the WebSocket joiner slot 2. Both
  observed a team 1 win without desync. SIGTERM yielded a clean exit.
- Reconfigured tests/tools/fledge_network_targets with WITH_HEADLESS
  enabled. CTest fledge_server_netbot passed in 1.33 seconds.
- All 24 selected module tests passed, including server_arbiter,
  netbot_random, registration_access and route_queries.

Keep external hosting, non-loopback transports and other platforms
separate. Next compare the float headless catalog with native runs.
