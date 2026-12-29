# fledge-media: the calls of gRPC

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-rollback.md.

- `engine/fledge/grpc_calls.fdg`: the course of the calls of a channel: time limits, the row before the gate, sending again, the order of events, the end.
  `engine/grpc/Channel.cpp` has the texts, the callbacks, the streams and the gate that channels share.
- `engine/fledge/grpc_answer.fdg`: what the headers of an answer mean over HTTP/2, gRPC-Web and the WebSocket bridge, and the headers of a question.
  `Http2Transport.cpp`, `GrpcWebTransport.cpp` and `WebTransport.cpp` (browser) use it.
- What `authToken` throws does not go through Fledge: it is kept and thrown again after the call.
- Values of "-bin" headers are decoded by the host, once: `heardEnd(..., plain)` for headers that were decoded already.
- Test with the sum of the C++ of before: `tests/fledge/grpc_calls.cpp`, two channels against a played server that answers well, wrongly, late or not at all.

Checks on Linux, old against new: 60,000 random rounds, all that both sides heard is the same; gcc and clang; 3000 rounds with the address and
undefined behaviour checkers without a fault; `tests/grpc/grpc_tests.cpp` 317 checks, 0 failed. `WebTransport.cpp` compiles with em++. About 0.1 us more
for one `poll()`.

Not run: the engine as a whole after the merge, the browser, Windows, macOS.

Next: the client of a match (`NetClient.cpp`), the flow of WebSocket and HTTP, what is left of the sound, the web files.
