# fledge-clients, stage 40: the command assetpipe

Owner: tools. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

`tools/nemibuild/fledge/asset_command.fdg` is the command; `AssetCommand.h` runs it; `tools/assetpipe/main.cpp` holds what it asks the engine for
(packs, atlases, imports). `number` of `command.fdg` and `PROTOCOL` of `unpackers.fdg` are public for it.

Results (Linux container, x64): 9 300 random commands give the same output, exit code and files as the program before. The Fledge test "sizes on
the line" passes.

NOT RUN: `nemi_tests` with this stage, macOS, Windows, a pack from `demos/museum/prepare_web.py`.

Next: `tools/mcp/main.cpp`, then the programs of `tools/terrain`.
