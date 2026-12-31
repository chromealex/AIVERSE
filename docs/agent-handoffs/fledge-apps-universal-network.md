# Universal Darwin network programs

Base `457746a3cc`, implementation `ff2e15f829`, branch codex/nemi-darwin-net. Latest integrated progress.py reading was 31.4% switched and 58.7% written.

## Scope

`apps/battle/fledge/Default.cmake` now calls the same architecture predicate as headless. Both orders of arm64 and x86_64 are valid for Apple. `apps/server/fledge/Default.cmake` consults this selector before choosing server, netbot and battle in AUTO. The voxel target consumes the same _standalone_network decision. The independent battle-only build works as before. No change to explicit OFF, protected content, deterministic-only network execution, custom server hooks, native project exclusion or checkout validation.

`apps/headless/fledge/Standalone.cmake` already emits two separate C inputs and uses Runtime.cmake to include the correct input in each compile. Keep both target-arch arguments. A single translated source can compile into a two-CPU executable while recording the wrong server build identifier.

## ABI

The arm64 and x86_64 server translations declared the same socket, bind, send_to and recv_from interfaces. Darwin descriptors cross as int64_t, sizes as int32_t, addresses as pointers and flags as _Bool. A separate clang -fsyntax-only check on each architecture confirmed sizeof(intptr_t) = 8, sizeof(socklen_t) = sizeof(int) = 4, sizeof(bool) = 1, AF_INET6 = 30 and sockaddr family offset 1. SocketHost.c checks address sizes 128/16/28 and port and address offsets. NativeCall.c uses intptr_t for cells and AppleCalls.c compiles native callback signatures for each target. No transport ABI changes. The test checks Mach-O slices and UDP imports before running supported slices.

## Checks

* `tests/tools/fledge_battle_auto.cmake` passed, including both CPU orders in the battle-only build, denied protected and OFF configurations, unsupported CPU lists and the existing network AUTO cases.
* `python3 -B tests/tools/fledge_voxel_target.py` passed all eight selection cases. The temporary fixture includes actual network and voxel targets, checks both CPU inputs in all four make rules and verifies the native fallback for float and OFF.
* Used the real pinned checkout 7e23e18aa9 with the voxel fixture and Unix Makefiles on the designated volume. Selected deterministic Release AUTO with CMAKE_OSX_ARCHITECTURES=arm64;x86_64. Built individual targets sequentially with -j2. All four standalone programs built successfully.
* Ran `tests/tools/fledge_network_universal.py --network SERVER NETBOT BATTLE --headless HEADLESS` against those binaries and the existing universal deterministic headless reader. On each CPU a UDP bot joined its own server, and a WebSocket bot of the opposite CPU joined the same room. Both clients agreed on team 1, each server shut down cleanly, and the headless reader verified each replay at 21 ticks, 2 commands, 1 checkpoint. The two replay trailers ended in apple-arm64 and apple-x64 respectively, both deterministic. Both battle slices passed the UDP ping and TCP control loopback checks.
* CTest `fledge_voxel_universal` passed (4.70 s). Both server slices ran the existing voxel loopback CLI, busy listener refusal, diagnostics and native golden checksums at ticks 1, 3 and 9.

The CMake tests are registered in apps/server/fledge/Programs.cmake and games/voxel-sandbox/native/CMakeLists.txt. All sockets used local loopback. No external server or release package was tested. The ABI checks do not exercise media, camera or TLS callbacks. Parent integration should run the merged-tree gates and refresh progress.
