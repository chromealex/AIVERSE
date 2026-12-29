# fledge-clients, stage 44: the MCP server

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `tools/nemibuild/fledge/mcp_server.fdg` answers one line at a time: `nemi_build_fdg_mcp_answer`. It lies in the library of `nemibuild`, not in that
  of the editor, because operations of the editor call the latter while a line is answered.
- `tools/mcp/main.cpp` keeps the socket (`LineClient`), the start of a program without waiting for it and the `Workspace`.
- `nemimcp` links `nemi_build_fledge`.

Results (Linux container, x64): sessions of random lines, old against new, no differences, see `docs/fledge/clients.md`. The Fledge tests pass.

NOT RUN: the MCP tests of ctest with the real workspace, Windows, macOS, a real Studio.

Next: `tools/models/ModelConvert.cpp`, `tools/nemibuild/main.cpp`.
