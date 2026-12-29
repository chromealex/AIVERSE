# fledge-clients, stage 28: the ZIP of the sprite page

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `zip_store.fdg`: files that are packed already in one ZIP, with nothing about the computer. The sums come from `digests.fdg`.
- `examples/ui-sprites/generator.cpp` gives it the pictures, styles and the manifest of a control.

Results (Linux container, x64): `fledge_zip_store` writes 300 random archives byte for byte as the old code, `zipfile` of Python reads one and finds no
fault. The generator built for the desktop with a stand-in for `emscripten.h`, old and new: the same archives of 12 controls, 3 446 677 bytes.
`build.sh` had stopped linking when the drawing went into the library of the editor: it now builds `UiKit.cpp`, `Pictures.cpp` and that library too.
The same list of files links on the desktop; the web build itself was not run (no Emscripten in the container).

Still C++ there: the drawing itself (`tools/art2d`, area of the tools) and what the page calls.
