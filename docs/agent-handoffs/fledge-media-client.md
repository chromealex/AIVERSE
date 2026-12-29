# fledge-media: the client of a match

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-calls.md.

- `engine/fledge/net_client.fdg`: the rules of `NetClient`: greeting, a new connection after a drop, giving up, ping, the pause of MARKUP and the edits
  made in it, telling the result, a phone that goes to sleep. `engine/net/NetClient.cpp` has the connection, the messages with their texts, the
  session, the simulation and the callbacks. Numbers that both sides need stand in `Facts`.
- What the game or a callback throws does not go through Fledge: it is kept and thrown again after the call.
- Test with the sum of the C++ of before: `tests/fledge/net_client.cpp`, a played server and a small game.

Checks on Linux, old against new: 60,000 random rounds, all that the client sends, says and plays is the same; gcc and clang; 2500 rounds with the
address and undefined behaviour checkers without a fault in the client; `nemi_net_tests` 1198 of 1199 (the one that fails needs IPv6, which the
machine has not), `nemi_battle_tests` 154 of 154, both built from the tree before the merge with the new client. About 0.2 us more for a frame.

Not run: the engine as a whole after the merge, Windows, macOS, phones, the browser.

Next: the flow of WebSocket and HTTP, what is left of the sound, the web files; the match server waits for a compiler with Fledge PR 124.
