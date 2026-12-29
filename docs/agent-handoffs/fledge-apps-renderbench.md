# Render bench in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Rules are in `engine/fledge/bench_*.fdg`, called through
`engine/fledge/BenchRules.h`; the headers of `apps/renderbench` keep their names and hold files, clocks and the device.

- Done: check of `scene.json` and its reference page, start of a walk, key of baked light, hashes of the geometry, reports of slow frames and of
  the card, lines of a walk. PRISMA effects, `physicalSky` and rooms are still read by their C++ parsers, whose words are given to the check.
- Checked, old headers beside the new ones in one program: 100,000 random recipes with 659,838 things wrong and all recipes of the repository in
  every profile, 100,000 keys of baked light, 1,000,000 starts, 1,500 folders of geometry with their memo, 1,000 runs of up to 150 frames with
  trace, report, card and lines: 0 differ. `WalkStats`, `WalkStart`, `GeometryInputs` and `scene_check_test.py` pass in hand-made links;
  `apps/renderbench/main.cpp` passes a syntax check (gcc).
- Differences: slow frames of exactly the same time keep the order they came in (any order before); `--start` does not take hexadecimal
  numbers; the memo of the hashes is written in the order of names; an encoder of no length broke the memory of the old report of the card.
- NOT RUN: CTest, whole build, other compilers, macOS, web, a real run of the bench.

- The walk (`bench_day`, `bench_tour`, `bench_body`, `bench_fly`, `bench_switches`, `bench_sun`): 2.9 million random answers of the old headers
  and the new ones compared to nine digits (1.5 million steps of the worn camera, 690,000 places of films, 270,000 steps of flight, 195,000 of
  switches, 90,000 of times of day): 0 differ, but for a worn camera with a negative `landDip`, whose limits were the wrong way round.
  `WalkControls`, `WalkBodyCam`, `CameraTour` and `macro_review_ground` pass in hand-made links.

Next: what is left of `Bench.h`, `BenchStreaming.h`, `WalkRange.h`, `BenchTerra.h` is glue over the renderer and waits for it.
