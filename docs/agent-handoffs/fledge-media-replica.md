# fledge-media — replication of objects

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-speed.md.

`engine/net/replica/Replica.h` is the same for games. Behind it:

- `replica_layout.fdg`: checks of a class, how fields become numbers and back, bits, changes of long texts.
- `replica_server.fdg`: the grid of objects, who sees what, acknowledgements, choosing within the budget, writing snapshots.
- `replica_client.fdg`: reading, moments kept of each object, values between two moments, the clock.

All rows belong to the C++ host. It keeps messages (hello, reliable fields, input frames), connections and callbacks. Values that are set wait
and go into the numbers together (`settle`); a client asks for the values of more and more objects at once when a game goes through them.

Checks, old and new C++ in two programs with the same seeds: 5 600 matches with random classes, losses and damaged packets, 0 differ
(snapshots, reliable messages as a set for each broadcast, all values of the clients, clocks, statistics); 600 of them with the address and
undefined behaviour sanitizers. The order in which free numbers come back depended on the order of messages, so both programs sorted them.

Times as shares of the C++ (Linux, x64, compiler of `generated/VERSION`):

| Case | Setting and sending | Reading at a client | One value |
|---|---|---|---|
| 200 objects, all move, 4 clients | 1.0 | 0.9 | 1.05 |
| 2 000 objects, 16 clients | 0.95 | 0.9 | 1.1 |
| 5 000 objects, mostly still, 32 clients | 0.85 | 1.1 | 1.0 |
| 3 000 objects in a crowd, 16 clients | 0.95 | 0.3 | 0.6 |
| 20 000 objects, 64 clients | 0.7 | 0.7 | 0.65 |

CTest with the shared branch merged: 89 of 91 passed at first. `nemi_replica_tests` found that a box with more cells than hold
objects measured the distance to every object; fixed, it passes. `nemi_net_tests` fails one check that needs IPv6, which the container
does not have.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly for this stage, the whole suite.

Next: rollback, smoothing, reports of desyncs, recorded matches; then the servers, the mixer, input, xr and platforms. Reliable fields, input
frames and the hello of replication move with the C++ hosts at the end.
