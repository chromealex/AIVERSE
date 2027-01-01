# Standalone actor session acceptance

Implementation cff58f9872.

Compare the remote mode of SessionProbe.cpp for the two-player character-only
arena. NEMI_FLEDGE_ACTOR_ARENA enables two optional CMake targets. The probe
checks slot 1, over 20 acknowledged inputs and disconnection after revocation.
The test pins the native decimal checksum 8766335436372162831 at tick 60.

The standalone network fixture built both targets in deterministic mode.
fledge_actor_arena passed. tests/tools/fledge_actor_server.py also passed
with native server and Fledge probe, and previously with the reverse pair.
All three exercised UDP then WebSocket on loopback with a ticket file edit.
This covers neither persistent worlds nor other entity types. Keep the
native targets until the remaining snapshot payloads and modes agree.
