# Actor traversal on a live session
Apps, claude/project-thread-85kgdi.
Implementation 9b02a1b9e5.


The native ActorConfig.cpp accepts locomotion at the top level and
ActorMotor.cpp starts each player with a private motor state. Configure
a three-tick dash and require the acknowledged slot's movement state
in the compiled Fledge probe. The previous probe only checked inputs.

tests/tools/fledge_actor_server.py matched the original C++ server at
60 ticks (201170444942737140). Native probe to standalone server,
standalone probe to native server and both standalone passed UDP
admission and WebSocket reconnect and revocation. The ordinary map,
objects and split content checks also passed. CTest fledge_actor_arena
and fledge_actor_catalog passed in the rebuilt deterministic fixture.

The live check requires owner state, not an actual midair grapple.
Remote pose filtering is covered by the actor_wire_modes module tests.
Shared grids and persistent worlds still need native services.
