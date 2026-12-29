# fledge-engine — stage 51: the big check repaired, one tree with the shared branch of the port

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-28.md.

The branch now has everything of the shared branch of the port (`claude/project-thread-85kgdi`), and with it `6.0.0` up to pull request 712. This
branch goes on with the shaders of `render`; the other areas have their own sessions ([areas](../fledge-in-engine.md#areas)).

What the big check (run on the commit of stage 48) had found, and what is changed:

- Clang on Linux, Android and for the web refused long texts inside arrays (`-Wstring-concatenation`): `tools/fledge/shaders.py` puts them in parentheses.
- GCC on Linux and MinGW refused `tests/render/rt_gbuffer_shader_compile.cpp`: a text there was not used any more.
- `tests/libraries` as a project of its own did not find `nemi_fledge`.
- macOS: half a turn of an arc in `contours.fdg` had 4 or 5 steps, as the last bit of the C library's `acos` fell. It has 4 everywhere.
- macOS and Windows: one test of `nemi_tests` looked for a line of the old terrain text, `skill_audit` for a header that is gone.

The sea: `6.0.0` had changed its GLSL; the same is in `sea_surface.fdg` and `sea_lens.fdg`. Two sessions had moved it independently and came to
the same code, the shared branch's text is kept. `sea_even.fdg` takes the rows of the picture from the lens, for backends that turn it over.

Results (Linux container):

- `fledge_contours`, `nereid_sea_renderer` (whole pictures of the sea, 313 s), `ecs_nereid_renderer_contract_test`, `shader_source_storage`,
  `light_shaders_glsl` pass on the tree with stages 51 to 55. `nemi_tests`: see docs/agent-handoffs/fledge-engine-kernels-33.md.

NOT RUN: the big check on GitHub for this tree (it starts after the push of stage 55), a Mac, Windows, phones.
