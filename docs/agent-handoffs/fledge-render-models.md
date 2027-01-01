# fledge-render — stage 2: files of models, first part

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-textures.md.

OBJ with its materials, PLY, STL, 3DS and the tangents are in `engine/fledge/model_*.fdg`; `engine/render/ModelObj.cpp`, `ModelPly.cpp` and `Model3ds.cpp` are
gone. `engine/render/ModelFiles.cpp` makes a `Model` of what a reader gives. How it works, what is different and the times:
`docs/fledge/render.md`.

- 3000 random files of each format, a third of them spoiled: models, messages and warnings are the same as those of the C++, which ran with the
  address and undefined behaviour sanitizers. `tests/fledge/model_files.cpp` records the result; turns and colours that depend on the
  sine and power of the C library are printed but not checked there.
- `fledge test` of the parts passes.

NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly, the whole suite.

Found in Fledge: `c ? $"text" : other` is not read (FDG0002); a value of `math.sin(x)` or `f()?` of type f32 needs `let s: f32 =` before a vector takes it.

Next: VOX and VXL, MDX and MDL, 3DO, W3D, BSP, DAE, then FBX and glTF with their libraries.
