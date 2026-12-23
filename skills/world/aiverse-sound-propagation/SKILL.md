---
name: aiverse-sound-propagation
description: Let sounds of an AIVERSE level travel around corners, through doors and through walls, with the reverberation of the room, following geometry that changes while playing. Use for muffled sounds behind walls, occlusion, hearing through an open door, indoor echo, shooters, stealth, castles, dungeons.
---

# Sound propagation

Reference: `docs/sound-propagation.md`. Code: `engine/audio/propagation/SoundPropagation.h`, for GameCore `engine/view/game/GameAcoustics.h`.

1. Decide what is a wall for sound: `structures` for all buildings, `types` for exceptions (`false` for fences and fields), `maps` for walls that are not objects.
2. Try it without saving: `audio_sound_paths {"listener": [4, 1.6, 10], "sources": [[18, 1, 10]], "propagation": {"cell": 0.5, "structures": "stone"}}`. Read `decibels`, `cutoff` and the corners in `way`. A source behind a closed wall has only two points or none in `way`.
3. Save with `audio_sound_walls`. `solidCells` of 0 means that nothing on the map is a wall yet.
4. Choose `cell` about half of the narrowest door. A door narrower than one cell may close.
5. Own world without GameCore: one `SoundPropagation` per level, paint walls with `space().box`, call `update()` every frame after `setListener`. On a door call `open` or `box`; do not rebuild the object.
6. Do not add volume or low-pass changes for walls in scripts on top, they would count twice.
7. Check: CTest `sound_propagation`, `game_acoustics`; record the mix at both sides of a wall (`aiverse-audio`).

Rules: presentation only. Creatures hear through `aiverse-echo`, never read the sound field from the simulation.
