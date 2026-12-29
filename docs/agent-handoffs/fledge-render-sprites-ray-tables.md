# Fledge render: sprites and the tables of rays

Moved: `SpriteBatch.cpp` (all but the calls of the card) and `RtMaterials.{h,cpp}` (tables of pictures, materials and things).
New files: `engine/fledge/{sprite_rows,ray_tables}.fdg`, `tests/fledge/{sprite_rows,ray_tables}.cpp`.

Results: old and new code gave the same numbers with GCC and Clang (random frames, digests in the tests). All 22 files that use these headers
pass the syntax check on the merged tree. Slow places: docs/fledge/render.md.
Not run: a build of the engine, `nemi_tests`, tests on a graphics card, Studio, MSVC, macOS, iOS, Android, WebAssembly.

Next: the scene of rays (`RtScene.cpp`), its logic is written in `ray_scene.fdg`.
