# spatial-sound-propagation

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** Shortest free ways of sound around walls and through openings, loss and dullness behind walls, room echo, geometry that changes at runtime. One field per audio engine; the game adapter reads structures and never writes the world.

**Files.** `engine/audio/propagation/SoundSpace.h`, `engine/audio/propagation/SoundPropagation.h`, `engine/view/game/GameAcoustics.h`; document `docs/sound-propagation.md`, skill `aiverse-sound-propagation`, page `demos/sound-rooms`.

**Checked.** Tests `sound_propagation*` and the operations over MCP: `docs/evidence/spatial-sound-propagation-520.json`, `docs/evidence/systems-520-studio.json`. Run on Linux x64 with gcc and in Chrome. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. 

**Limits.** Ways through cells, no single reflections.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.
