# fledge-media — stage 6: messages of a match

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-net-link.md.

- `engine/fledge/net_message.fdg`: a layout of letters for each message, and one reader and one writer for all. Limits and refusals are there.
- `engine/fledge/NetMessage.cpp`: the functions of `engine/net/Protocol.h` and `BattleProtocol.h`. `fields` lists the values of a message once,
  for both ways. A new message needs a layout, a `fields` and the two functions.
- Gone: `engine/net/Protocol.cpp`, `BattleProtocol.cpp`. The bytes are the same, `kProtocolVersion` stays 3.
- `ByteReader` in `engine/sim/Command.h` has `rest` and `skip` now.

Results (Linux container, x64):

- Old and new code in one program: 300 000 messages of 24 kinds, whole, damaged and random bytes: 0 differ.
- `tests/fledge/net_message.cpp` records a digest that the old C++ gives too, with gcc and clang. Address and undefined sanitizers: clean.
- Times are in docs/fledge/media.md.
@CTEST@

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly for this stage, the whole suite.

Next: the secure transport (`SecureUdp.cpp`, `MatchTicket.cpp`), the simulated network, then rollback. Monocypher stays C like Opus.
