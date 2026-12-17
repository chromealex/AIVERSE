# Multiplayer in 5.1.0

## Run the desktop sample

Open **Game** in Studio. Choose **Place · Bundled sample** or a project
scene from **Place scene**, then press **Place · Dedicated + 2 clients**. Wait for
both numbered windows and the UDP port badge. Move a character, then select
**Reconnect client 2**. The second player resumes its existing character while
the first stays connected. **Stop all · Place** closes only this group.

To add a project scene, copy `examples/place/arena.json` into `place/arena.json`
in the project root. Add more regular JSON files directly in that folder for
additional rooms. Use the Place physics scene format from `docs/replica.md`.
GameCore maps and scripts are not automatically converted. Save before launch.
The server reads the chosen file on start. To apply edits, stop and start again.
Switching projects leaves an active group running with its original scene.
The selector refreshes while idle. The host checks the active project, lifetime
and filename again at launch. Subfolders and symbolic links are excluded.
Each group runs one authoritative server and two client processes on loopback.
The server issues separate short-lived local ticket files and deletes them on
consumption. The session itself is transient. Closing Studio ends the group.
The typed desktop bridge method `studio.placeGroup` accepts `start`, `status`,
`reconnect` and `stop`. Pass the current generation for either mutating action
on a running group. The browser mock cannot launch native processes.

## Choose a role before creating the simulation

Set `SimConfig::role` in host code. Offline and Authority own their world.
LockstepPeer routes input to its session and advances from session frames.
ReplicaClient and Mirror route player intent out. Replay consumes recorded
commands. Network data cannot grant local authority. An unspecified legacy
role can narrow on attachment only with an empty pending queue.

## Publish from ECS

See `apps/place/PlaceServer.cpp` for the working example. Construct
`net::replica::EcsReplica` with the server, ECS world and a reserved reliable
channel. Bind a live entity to a schema class, set its authenticated owner
slot and publish public fields with `publish`. Use `publishOwner` for private
bytes. Place uses this for the player's remaining spawn budget. A spawn
request carries the current lease. The server verifies slot, entity, lease
and budget independently. Old clients need the updated character.v2 schema.

Unbind before entity destruction. Rebuild bindings after world restore.
Clear the private cache on disconnect. The server keeps player state during
the configured reconnect grace period. Network slots, tickets, leases and
local process handles are session data and must never be saved as world state.
The general ECS bridge requires explicit field selection by each host.

## Verification

Run the Place, Replica, execution and Studio session tests. For the packaged
sample use `python3 tests/place/studio_group.py "$PLAYER" "$SCENE"` and repeat
with `--windows`. The headless run also exercises concurrent isolated groups.
Use AIVERSE_PLACE_FAST_DEBUG for the Debug load budget. Process control,
admission and field routing are CPU control and I/O. Physics stays with Box3D.
