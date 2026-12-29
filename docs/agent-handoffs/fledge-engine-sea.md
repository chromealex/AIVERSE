# Fledge port: the open sea

Branch `claude/project-thread-85kgdi`, compiler 90dc4d3cc0.

- `engine/fledge/sea_floor.fdg`: the bed around the eye, an object with state: levels, the order of asking the host, the way of the wind, ice.
- `engine/fledge/sea_look.fdg`: lens, round grid, sectors in view and colour of the water for the shaders.
- `engine/fledge/sea_waves.fdg` got the height of the surface over a place, belts of wind and the places of the sheets.
- `engine/fledge/Held.h`: the guard of an object with a memory of its own, taken out of `engine/collab` for everybody.
- C++ sides: `engine/render/NereidSeaFloor.h` with `engine/render/fledge/SeaFloor.cpp`, and `SeaWaves.cpp`. `NereidSea.h` and `NereidSeaWaves.h` keep what talks to the GPU.

Checked with gcc 13, Linux: 40 seas on planes and planets, 2,120 frames with moving eyes, ground that arrives late, ice, a clock that both versions
share: 9,176 uploads, all blocks of the shaders and all answers have the same bits as the C++ before. The time of `prepare` is 7.4 s against 7.8 s for all
frames, most of it in the ground of the test. `tests/fledge/sea_floor.cpp` also with clang.
Not run: a GPU, pictures of the sea, Windows, macOS, web, phones.
