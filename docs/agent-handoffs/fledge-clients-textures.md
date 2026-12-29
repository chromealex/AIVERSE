# fledge-clients, stage 45: files and textures of a build

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `apps/editor/fledge/texture_files.fdg`: ASTC by astcenc, BC6H and BC7 by Compressonator, the search for astcenc. `encodeAstcKtx2` and
  `encodeCompressonatorDds` call it, so the export of materials in Studio does too.
- `apps/editor/fledge/file_rules.fdg`: `applyFileRules`, with the cache of ASTC files. Its keys are those of before.
- C++ keeps PNG (stb), the pack and `runCodec`: a program with a limit of time and no output, which `std/process` of Fledge does not have.
- `texture_pack.fdg` and `texture_blocks.fdg` there are links to the modules of the engine.

Results (Linux container, x64): 2 100 random packs, old against new, no differences, see `docs/fledge/clients.md`.

NOT RUN: `nemi_tests`, the real encoders, a whole build by `nemibuild`, Windows, macOS.

Next: `tools/nemibuild/main.cpp`, `tools/audiopack`.
