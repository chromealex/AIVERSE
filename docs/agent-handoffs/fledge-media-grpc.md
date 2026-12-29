# fledge-media — calls to servers (gRPC)

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-video-show.md.

- `hpack.fdg`: packed headers. The code of Huffman is read by 8 bits and a list of limits, not bit by bit.
- `grpc_link.fdg`: one connection of HTTP/2. The host keeps the bytes that wait; they are no longer moved for each frame, so large messages are 5 to 15
  times as fast.
- `grpc_text.fdg`: addresses, times, results, headers, pieces of messages, tries, HTTP/1.1.
- `net_web.fdg`: the frames of WebSocket are now one code for the game and gRPC. `http://host:0` and `[::1` without its end are no addresses; the second
  one stopped the program before.
- `engine/grpc/*.cpp` keep sockets, TLS of the systems, the order of calls and their callbacks.

Other than before, only for wrong input: an address with a user or with signs that no URL has is refused; a size of a chunk or of a body that is no number is a
fault or 0, a negative one too.

Checks: one program, built with the old and the new files, gives the same sums with gcc 13 and clang 18: random headers, blocks of a writer that uses the table,
300 talks of a client and a server in random parts, 6000 rows of random frames, 4000 messages of HTTP/1.1, frames, texts. `tests/fledge/grpc_show.cpp` is
that program with the sums of the old C++. `nemi_grpc_tests` runs the whole client against its server.

Times and what is slower: docs/fledge/media.md.

NOT RUN: MSVC, MinGW, macOS, iOS, Android, a browser, a real server.

Left in `engine/grpc`: `pb/Pb.h` (its code comes from tools/protoc, which writes C++), TLS, sockets, `Channel.cpp`, the two transports.

Next: voice chat, then the server of a match.
