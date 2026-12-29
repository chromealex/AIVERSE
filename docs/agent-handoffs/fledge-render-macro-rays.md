# fledge-render — single rays and places of MACRO

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-clipmap.md.

- `grain_shapes.fdg`: bodies of grains, where a ray leaves one. `grain_rays.fdg`: the first grain on a ray, shade, rays at triangles.
  `relief_rays.fdg`: rays to the heights of a picture, with grains on them, to a function of heights. `macro_optics.fdg`: what the shaders need of a material,
  highlights, light that bends, plates, coats.
- `crystal.fdg` is a link to the module of the shaders. `macro_look.fdg` has `grains_wanted` for materials that are checked already.
- The headers only declare. Those with functions of the caller (`MacroMicroShadow.h`, `MacroComposite.h`, `MacroCombinedReliefRay.h`) keep a small template for them.
- `analyticSmooth`, `boundedGrainSupport`, `clipCrystal*`, `microfacetFade`, `coatingExtinction` and `microfacetPi` are gone: only these headers used them.
- Still C++ around it: `TerrainControlMacro*.h`, `MacroUploadedRelief.h`, `MacroFocus.h`, `MacroScreenTiles.h`.

Compared with the C++ before, on random and spoiled inputs, with GCC and with Clang: the same bits. Digests: tests/fledge/macro_rays.cpp.
Speeds: docs/fledge/render.md.

Ran on Linux in the cloud with GCC: 290 tests of rendering, models, MACRO, lighting and Fledge: 197 passed, 91 did not run because their programs were not built,
`terraweave_photo_mcp` and `terraweave_meadow_mcp` failed because `nemimcp` was not built there. `nemi_tests`: 280,963 checks, 0 failed.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly. Next: rays of MACRO at terrain, sun shadows.
