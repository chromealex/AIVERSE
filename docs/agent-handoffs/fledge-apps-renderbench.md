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

Next: the walk (`WalkTimeOfDay.h`, `WalkBodyCam.h`, `CameraTour.h`, `WalkSwitches.h`, `MacroFlyCamera.h`, `SunStudy.h`).
