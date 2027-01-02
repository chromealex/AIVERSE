# Stock actor authorities

Implementation 1db64cf564.

Compare apps/actor/server.cpp and Session.cpp. Nonpersistent actor
projects can use any mode supported by the simulation and wire records.
Retain the shared-grid and unsupported snapshot checks. Use the same
bounded file ranges as the headless actor runner for streamed collisions.
Close world readers on shutdown, unsupported views and listener failure.

Before this change only fps_training ran in the standalone server.
The native tick 60 results for fps_training, fps_arena, fps_tactical,
fps_survival and racing are pinned in tests/tools/fledge_actor_catalog.py.
Each project passed all four combinations of native and Fledge server
and remote probe. Both languages agreed on the checksum. Live UDP and
WebSocket exchanges verified admission, acknowledgement, reconnect and
ticket revocation. The standalone probe also checks the personal race
or last standing view on those maps. The split-pack authority matched
the native checksum 7576565886808094901 with a damaged loose cell.

The deterministic arm64 network fixture passed fledge_actor_arena and
fledge_actor_catalog. Both targets remain opt-in. Commanders, shared
grids, persistent recovery, failover and additional movement records are
still separate work. Nine affected modules passed module_tests.py.
Progress 31.3% switched and 57.5% written.
