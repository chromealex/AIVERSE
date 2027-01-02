# Dedicated voxel server and project reader

Implementation df4b82ced7.

Base `bab863ba0a`. Before landing, 31.3% switched and 56.4% written.

Compared `games/voxel-sandbox/native/Project.h`, `engine/data/JsonCompose.cpp` and `games/voxel-sandbox/apps/server.cpp`. The reader in `engine/fledge/game/voxel_server.fdg` accepts a relative file callback and returns the manifest, composed and resolved rules, and first map. It reuses the shared relative-path predicate and composition reader. The loop admits UDP before WebSocket into the first available slot, polls before stepping, carries excess elapsed time forward, runs at most eight ticks per iteration and prints the unsigned checksum and sent count on completion.

`games/voxel-sandbox/apps/fledge/server.fdg` provides file access, the shared standalone template directory, monotonic time and the existing UDP and WebSocket listeners. It closes the UDP door if WebSocket setup fails. Port plus one narrows at bind time while the status message displays the full addition as in C++. Integer parsing follows the signed and unsigned 64-bit-host C++ conversion limits using the existing decimal reader. Error wording for invalid numbers follows libc++ conventions and may vary on other native platforms.

Staged the entry as `main.fdg` with the transport sources and verified pinned `fledge check` in fixed and float modes. Interpreter filter `voxel server` in `tests/fledge/modules/voxel_server_test.fdg` passed 3/3 fixed and 3/3 float. Tests cover includes and inheritance, path rejection, command-line narrowing, a nine-tick run over two in-memory pairs, startup failure and cleanup. No listeners were bound, no native build was performed and the build helper was left to the integration owner.

Next stage this entry in the standalone build helper and verify the actual executable and project checksum against the C++ server.
