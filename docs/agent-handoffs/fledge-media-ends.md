# fledge-media: ends of WebSocket, who speaks when

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-web.md.

- `engine/fledge/net_ws.fdg`: one native end of a WebSocket as an object. `engine/net/WebSocket.cpp` keeps sockets, addresses and random bytes.
- `engine/fledge/speech_desk.fdg`: the cache of spoken lines, those that are being rendered, who waits, what each character says next.
  `engine/audio/SpeechPlayer.cpp` keeps the texts, sounds and players and knows them by number.
- `engine/render/SunVsmResidentCostPolicy.h`: `retainedRecords` is `uint64_t`; with `size_t` the web build stopped at a `static_assert`.

Checks, old code against new: 1,200 random connections over played sockets, 250 random scenes of speech with the sound itself, all the same;
memory flat. The web client `nemi_client` builds and links with Emscripten 6.0.13 at 272e8640d1 with that change.

Not run: the tests of the engine with this code; the common build runs them.

Next: the match server (waits for a compiler with Fledge PR 133), what is left of sound and platforms.
