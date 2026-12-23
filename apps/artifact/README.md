# AIVERSE in one web page

`aiverse.js` is the engine for a page that has no server and no build: 2.6 MB with the WebAssembly inside, because a page in a chat may load a
script but not fetch a binary. The page describes a game to `AIVERSE.play({...})`; the engine draws it in 3D, simulates it, plays the sounds and
reads the controls. It is on npm as `aiverse-play` (`package.sh` makes the package). The guide for writing games is [the skill](../../skills/workflow/aiverse-artifact/SKILL.md).

- `World.h`: the arena. Things are entities with components (Pose, Part, Look, Plant, Body, Walker, Shot, Lamp), bodies live in the physics scene.
- `main.cpp`: picture on the shared demo stage, camera, InputFlow controls, plants, particles, sound, and the `aiv_*` functions for the page.
- `player.js`: short names for the page, first screen, touch controls, error messages. A misspelt key stops the game with the list of the right ones.
- `games/`: three samples. `check.cjs` plays them in a browser and checks the world.

```sh
# the web libraries of the engine: aiversebuild --target web, or ninja aiverse_client in an Emscripten CMake build
apps/artifact/build.sh EMSCRIPTEN_BUILD OUT
python3 -m http.server 8520 --directory OUT &
node apps/artifact/check.cjs http://localhost:8520/ FRAMES
```

Limits: WebGL 2, one thread, up to 8192 things, 48 is a comfortable number of plants. Rules run in JavaScript, so this player is for small games
and prototypes; a deterministic, networked or saved game is a normal AIVERSE project.
