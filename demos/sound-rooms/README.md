# Sound in a house: around corners, through doors, through walls

A radio, a hammer and a fountain sound in and around a house of four rooms. The robot listens, and you hear what it hears.
`audio::SoundPropagation` (docs/sound-propagation.md) finds the way of every sound; the lines are the ways the mixer uses. Doors
open and shut, the walls may be concrete, wood, glass or cloth, and one button switches the walls off for comparison. No recordings.

`House.h` / `House.cpp` hold the scene without a device, `View.cpp` draws it with the engine's renderer. Logic test: CTest
`sound_rooms_demo`. Frames of a scripted run: `aiverse_sound_rooms_demo_native PREFIX wait:5 shot:start 1=0 wait:8 shot:shut 3=5 wait:60
shot:corridor` (widgets: 0 walls, 1 door, 2 no walls, 3 place).

Build: `bash demos/sound-rooms/build.sh "$WEB_BUILD" "$OUT"`. Check and publish: `demos/shared/README.md`.
