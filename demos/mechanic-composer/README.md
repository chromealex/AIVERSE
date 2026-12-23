# Mechanics from words

Write what a unit should do, in Russian or English. The engine finds the ECS systems that do it, writes the change of the rules and plays the same match twice:
the far field without the mechanic, the near one with it. The page shows both numbers, the systems and components used, and the rules before and after.

`Arena.h` / `Arena.cpp` hold the plan and the two matches (`docs/mechanic-composer.md`) without a device; `View.cpp` draws them with the engine's renderer.
Logic test: CTest `mechanic_composer_demo`. Build, check and publish the page: `demos/shared/README.md`.
