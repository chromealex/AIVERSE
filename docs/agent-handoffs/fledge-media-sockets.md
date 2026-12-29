# fledge-media — sockets, TLS of OpenSSL and of Windows

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-match-relay.md.

- `engine/net/fledge`: a new library `nemi_net_fdg` (`tools/fledge/generate.py nemi_net_fdg`), linked by `nemi_net`.
- `sockets.fdg` behind `engine/net/Socket.h`, `tls_openssl.fdg` and `tls_schannel.fdg` behind `engine/grpc/Tls.h`, `native.fdg` for functions
  that are found while the program runs.
- Thin layer in C: `NetHost.c`, `NativeCall.c`. docs/fledge/media.md says why.

Checks: `tests/fledge/sockets.cpp` on Linux, and under Wine built by MinGW, both linked and as a DLL; `tests/fledge/tls_layout.cpp` compiled by MinGW;
`nemi_grpc_tests`, `nemi_net_tests`, `nemi_battle_tests` on Linux; old and new TLS side by side. In a container without IPv6 one check of
`nemi_net_tests` fails (net_tests.cpp:169), as before.

NOT RUN: MSVC, real Windows, macOS, iOS, Android, a network with IPv6, a broadcast with more than one network.

Next: the camera of Linux, TLS of Android and Apple, windows and pads of the platforms, codecs of the systems.

Later the library became `engine/system/fledge` (`nemi_system_fdg`): fledge-media-desktop.md.
