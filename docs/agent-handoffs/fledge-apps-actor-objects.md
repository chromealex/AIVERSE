# Object snapshots across running authority peers

Implementation e9deb85ff2.

The Session.cpp records in 8b1db3177a extend the standalone deathmatch
arena. Keep the restrictions on shared maps, persistence and other modes.
The test includes a near and a distant vehicle and item. The Fledge
client checks one visible vehicle and a stack of three type 1 items.
The original client uses its slot and acknowledgement checks.

Ran tests/tools/fledge_actor_server.py for each of the four native and
Fledge client/server combinations. UDP admission, WebSocket reconnect
and revocation passed in both arenas. Native and standalone tick 60
checksums were 8766335436372162831 for characters and 7949285123188010324
with mechanics and objects. CTest fledge_actor_arena passed. For the
unmodified C++ SessionProbe pass --native-probe. No live fire in these
socket checks. Projectile byte and delta tests are in the sim handoff.

Progress 31.3% switched and 57.5% written.
