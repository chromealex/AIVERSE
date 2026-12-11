# Game code outside the engine

The engine has no genres and knows no concrete game. Code written for one game lives here, as that game's native
modules (docs/native-modules.md), never under `engine/` or `libraries/`:

| Game | What | Path |
|---|---|---|
| Bunker Wars port | computer player, rules `"ai": {"controller": "bw"}` | `bunker-wars/native/bw-ai` |

A game's project builds with its modules through its own `native/CMakeLists.txt` (or `-DAIVERSE_NATIVE_DIR` pointing
at `games/<game>/native`). A module registers what it adds (an AI controller kind, a native module) itself; the engine
core only sees the names in the project's data. Each game keeps its tests next to its code (`games/<game>/tests`),
built by the engine's CMake when tests are on.
