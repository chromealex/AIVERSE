# Sound propagation: around corners, through openings, through walls

A positional sound no longer flies in a straight line through the level. It takes the shortest free way around walls and through
doors, gets quieter and duller behind them, partly comes through the wall itself, seems to come from the door it came through,
and rings as long as the room of the listener does. When a wall is destroyed or a gate falls the way opens within a few frames.

Code: `engine/audio/propagation/`: `SoundSpace.h` (cells, surfaces, the search), `SoundPropagation.h` (keeps the field of an
`AudioEngine` up to date). Adapter for GameCore: `engine/view/game/GameAcoustics.h`. Skill:
`skills/world/aiverse-sound-propagation/SKILL.md`. Demo: `demos/sound-rooms`.

## In a game: `audio.json`

```json
"propagation": {
  "cell": 0.5,
  "height": 5,
  "structures": "stone",
  "types": {"gate": {"surface": "wood", "height": 3}, "hedge": "foliage", "fence": false},
  "maps": {"castle": {
    "boxes": [{"at": [12, 1.5, 8], "size": [10, 3, 0.4], "yaw": 30, "surface": "brick"}],
    "openings": [{"at": [12, 1, 8], "size": [1.2, 2, 1]}]}}
}
```

| key | meaning |
|---|---|
| `cell` | size of a cell in metres, 0.25..8 (1). A wall thinner than a cell is never lost. Large maps get larger cells by themselves |
| `height` | metres of air above the ground (6): sound flies over walls that are lower |
| `reach` | longest way in metres (60) |
| `ground` | surface of the ground (`earth`) |
| `structures` | surface of every type with `structure`; without it only `types` are walls |
| `types` | by type id: a surface, `false` (sound passes) or `{"surface", "height"}` (height 3). The shape is `walls` of the type, else its footprint |
| `maps` | by map file name without extension: walls that are not objects, and holes in them |

An object counts from the moment it is finished until it is destroyed. No `propagation`: straight lines as before.

Surfaces: `concrete`, `stone`, `brick`, `wood`, `glass`, `metal`, `drywall`, `curtain`, `foliage`, `earth`, `carpet`, `water`. Each has a
loss through one wall and a share it absorbs at a reflection.

## In code

```cpp
#include "engine/audio/propagation/SoundPropagation.h"          // CMake: aiverse_audio

audio::SoundPropagation travel(audioEngine, {.corner = {-20, 0, -20}, .cell = .5f, .size = {80, 8, 80}});
travel.space().box({0, 1.5f, 0}, {10, 3, .3f}, 0, "brick");      // centre, size, yaw, surface
travel.finish();                                                 // the level has just loaded
// every frame, after setListener()
travel.update();                                                 // a slice of the search when the listener or a wall moved
travel.space().open({0, 1, 0}, {1.2f, 2, 1});                    // a door opens; box(...) shuts it
audioEngine.soundField()->path({4, 1, 9});                       // how a source is heard: gain, cutoff, distance, from
```

Every positional voice of the bank, `playClip` and `playStream` uses the field, voices that already play follow it smoothly.

## MCP

| Operation | What it does |
|---|---|
| `audio_sound_paths` | the ways from points of the open map to a listener: metres, decibels, low-pass, corners, reverberation of the place |
| `audio_sound_walls` | sets or removes `propagation` of `audio.json`; the block is checked against the rules and the open map first |

## How it works

1. **Way.** One search from the ear (lazy Theta*, any angle) gives the shortest free way to every cell in reach. A source then costs one
   look-up, so sources move freely. Loss at the corners follows Maekawa's formula from the detour, stronger for highs.
2. **Wall.** The straight line loses what the surfaces on it say, 6 dB more per octave. Both parts arrive together, the louder
   one gives the direction.
3. **Room.** 96 rays from the ear measure how closed the place is, its size and its absorption; Eyring's formula gives the
   reverberation time of the reverb bus. In the open air the reverb goes away.
4. **Time.** The search runs in slices, by default 3000 cells a frame. The mixer gets a finished field and never waits.

## Checked

CTest `sound_propagation`: free way of exact length at any angle, never longer than a plain search of the grid, brick stops what an
open door lets through, the direction points at the door, no leaks through thin turned walls, room against yard, the mix is louder
after the door opens and has no clicks, bad JSON is refused with its path. `game_acoustics`: a match with a wall, the wall falls, the
simulation checksum is the same with and without sound. `sound_rooms_demo`: the house of the demo. `tests/audio/sound_space_mcp.py`: both
operations.

## Limits

- Doors between open and shut are open or shut; there is no half.
- One shortest way per source: two doors of the same room do not add up.
- No echoes from a single far cliff; rooms sound by their statistics.
- Only for the player. Creatures hear through ECHO (`skills/world/aiverse-echo/SKILL.md`), which is part of the simulation.
