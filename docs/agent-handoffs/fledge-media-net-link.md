# fledge-media — stage 5: messages over UDP, WebSocket, HTTP

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-video.md.

- `engine/fledge/net_link.fdg`: the reliable channel and the channel of the newest snapshot. `NetLink.cpp` wraps it for `engine/net/Reliable.h`
  and `LatestChannel.h`. The state is in the C++ classes; Fledge changes it in place.
- `engine/fledge/net_web.fdg`: WebSocket handshake and frames, HTTP/1.1 heads and bodies, addresses. `NetWeb.cpp` wraps it for
  `engine/net/WebSocket.cpp` and `PlainHttp.cpp`, which keep sockets and time limits.
- Gone: `engine/net/Reliable.cpp`, the bodies in `LatestChannel.h`, SHA-1, base64 and the texts of WebSocket and HTTP in C++.
- Changed calls: `readPacketHeader`, `onData` and `receive` take the bytes of a packet; `packetBody` gives what follows the header.

Results (Linux container, x64):

- Old and new code in one program: 20 000 talks between two sides with loss, order and doubles changed, 0 differ. 200 000 texts, frames and
  addresses, 0 differ, without broken numbers (differences in docs/fledge/media.md).
- `tests/fledge/net.cpp` records a digest that the old C++ gives too, with gcc and clang.
- Time for a tick with one message of 60 bytes: 1.2 µs, the C++ took 0.28. With 20 000 bytes: 13.8 µs, the C++ took 16.
@CTEST@

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly for this stage, the whole suite.

Next: messages of a match (`Protocol.cpp`, `MatchTicket.cpp`, `BattleProtocol.cpp`), the simulated network, then rollback.
