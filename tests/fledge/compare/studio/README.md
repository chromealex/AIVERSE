# Old C++ of Studio and the services beside their Fledge

One folder for each stage. Each program makes random input, gives it to the old headers and to the Fledge, and prints where the texts differ. They were
written to be used once, so they are dense and their scripts expect the folders of a work folder: `setup.sh WORK_FOLDER BUILD_FOLDER` makes one.

- `cmp22` to `cmp41` compare modules that nothing calls yet: `tryNN.fdg` (`*_try.fdg` in 22 to 25) exports the module, `cmp.cpp` has the old headers. In the
  work folder: `build.sh` makes the library, `../next/objs.sh $PWD/o "-O1" -- FILES` compiles files of the engine that the old headers need, the C of
  `engine/fledge/generated` (`p_*.o`) and of `apps/editor/fledge/generated` (`ed.o`) is compiled by hand once, `r.sh ROUNDS` compiles, links and runs four
  seeds. What the linker still lacks is printed. `40` is the best one to copy from.
- With `-DNEMI_NUMERIC_FLOAT=1` for `cmp.cpp` and all objects the same runs with floating point.
- `cmp` to `cmp21` compare parts that C++ calls through a bridge. They include files of the engine as they were before the stage (`old/...`, `*_before.cpp`,
  `StudioSession.cpp` and so on); those are not here: take them from Git, the parent of the commit that changed the file.
- `shadow/` has small stand-ins of headers that would pull in too much.
- `links.sh` links the modules of the engine that modules of the editor use.

| Folder | Compares |
| --- | --- |
| cmp | services, agent bridge, telemetry, mock plugins |
| cmp2, 5 to 14 | rules of Studio in groups: documents of materials and lights, World Processes, topology, panels, layers, session, scene |
| cmp15 | render bench |
| cmp16, 23 | LIVEPATCH: patches of objects; the session and all other patches |
| cmp17, 18, 20, 27, 32 | toolkit: routes and streaming of buildings, their generator, voxels, shops of buildings and lifts |
| cmp19, 21, 26 | MARKUP: texts and stories, its window, its classes |
| cmp22 | PULSE |
| cmp24 | mods and the texture library of the atlas |
| cmp25 | scenes and prefabs |
| cmp28, 29 | InputFlow, hands of MARKUP, all input of Studio |
| cmp30, 31 | drafts and reviews of MARKUP in Studio; previews and the host |
| cmp33 to 36 | lists of a project, placing groups, repairs of resources, index of assets and sources of buildings |
| cmp37, 38, 39 | list of the scene and focus on plants; lights of actors, shader drafts, keys; planets |
| cmp40 | files of Studio, characters, boxes of objects, the map of PULSE |
