# fledge-view, stages 1 and 2: interface, picture of the map, forms and descriptions of particles

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `ui_patch.fdg`, `ui_touch.fdg`, `ui_colour.fdg`, `ui_reader.fdg`, `minimap.fdg`, `fx_shapes.fdg` with exports in `exports/view.fdg`.
  Table and measurements: docs/fledge/view.md.
- `fx_effect.fdg` has the fields of an effect, `fx_read.fdg` reads and checks a file, `fx_write.fdg` writes one. `EffectFile.cpp` takes them over.
  `FxEffect.cpp` keeps the shader graphs, particle programs and files of distances until those are in Fledge too.
- For C++: `Interface.cpp` behind the headers of `engine/ui`, `MapPicture.h`, `ParticleShapes.h`. Deleted: `engine/fx/FxMeshes.cpp`.
- `ui::patch::Axis` and `Layout::visit` are gone. `tools/art2d/UiControls.cpp` (area apps) uses `samples` and `Layout::cells` now.

Old C++ against Fledge on random input: no difference in a bit. `tests/fledge/interface.cpp`, `map_picture.cpp` and `effect_file.cpp` hold digests of the
C++.

Run on Linux x86-64, GCC, Release: `nemi_tests` 280964 checks, 0 failed; the tests of `ctest -R fledge_` that were built, the vfx and
spectrafx tests (`spectrafx_vulkan_allocator` skipped itself), `camera_sprite_vfx_prepared_api`, `ui_sprites_mcp`: passed.
NOT RUN: `fledge_shaders_gles` (no EGL there), macOS, MSVC, WebAssembly, Android, iOS.

Traps: `reflect.decode` of a struct with `vec3` does not compile in Fledge bfaf6c4b, so `fx_effect.fdg` has its own `Triple` and `Paint`. A library
may not give a global list to a function, so lists of words are texts with spaces.

Next: the calculation of particles (`ParticleSystem.cpp`, `FxEmit.cpp`).
