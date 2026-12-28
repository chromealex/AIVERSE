# fledge-render — stage 3: calculations, second part

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-calculations-1.md.

- `engine/fledge/subsurface.fdg`, `subsurface_presets.fdg`: light inside of materials. `engine/render/Subsurface.cpp` calls them;
  `SubsurfacePresetsData.h` is gone. glTF reads it in `gltf_looks.fdg`, so `GltfDress.cpp` has only MACRO now.
- `engine/fledge/macro_profile.fdg`: MACRO of a material. `engine/render/MacroProfile.cpp` calls it.
- `engine/fledge/macro_plan.fdg`: which grains a view draws. `engine/render/Macro.cpp` calls it. Only tests use it; the owner chose to port such
  code, not to delete it (2026-12-28).
- New library `nemi_materials` for the first two.

Old against new on random input, the results are the same: 20000 blocks of light inside, 40000 MACRO profiles, 20000 patches and views with 5000
scenes. Tests: `tests/fledge/subsurface.cpp`, `macro_profile.cpp`, `macro_plan.cpp`. Speed: docs/fledge/render.md.

- `macro_look.fdg`, `macro_points.fdg`, `macro_surface.fdg`, `macro_screen.fdg`: the rest of MACRO on the CPU. 62501 lines of random cases are the
  same as from the C++ (`tests/fledge/macro_detail.cpp`).
- Own copies of noise, the Morton curve and a sort are deleted: `noise/picture`, `noise/lattice`, `spatial/curve` and `sort_by` of Fledge.
  The first three come from chromealex/fledge pull request 76; pin `noise` and `spatial` to main of Fledge after it is merged.

NOT RUN: a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Slower than the C++, to fix first (owner: not slower): GLB, STL, STRATA, the check of a MACRO profile, a grain, rows and presets of light inside,
a point of a MACRO picture. Numbers: docs/fledge/render.md.

Next: these speeds, pictures for MACRO of a glTF, animation.
