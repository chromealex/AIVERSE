# fledge-clients, stages 41 and 42: shaders for WebGPU, two demos, old projects

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `tools/webgpu/fledge` is a new library, `nemi_shader_tool_fdg`, with the whole program `nemi_glsl_webgpu_spv`. It calls glslang through its C
  interface. `nemi_fledge_add_glslang` of `platform/cmake/Fledge.cmake` adds such a library; `nemi_fledge_add_gfx` uses it too. The table
  `GlslangHost.h` has one function more, `program_map_io`.
- `demos/shared/fledge/{house,bench}.fdg`; the tests of both demos link `nemi_demos_fledge`.
- `apps/editor/fledge/project_migrate.fdg` does `nemibuild --migrate`, the MCP operation `project_migrate` and the review of Studio. The wrappers
  `ProjectSteps.*` and `OldNames.*` are gone, as `ProjectMigrate.cpp` was their only caller.

Results (Linux container, x64), old code against new: 1 100 shader programs, 22 500 steps of the bench, 112 500 of the house and 30 600 projects, no
differences but the order in which refused links are listed. `sound_rooms_demo` and `melting_demo` pass, the six Fledge tests of `project_steps` too.
The test `webgpu_glsl_prepare` passes.
Times are in `docs/fledge/clients.md`.

NOT RUN: `nemi_tests` with these stages, the demos in a browser, Windows (the DLL with glslang), macOS.

Next: `tools/mcp/main.cpp`, `tools/atlas/AtlasBuild.cpp`, `tools/models/ModelConvert.cpp`.
