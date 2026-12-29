# fledge-render — PRISMA settings

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-shadow-casters.md.

- `post_effects.fdg`: the list of effects with their numbers, ranges and texts; ready looks (`post_styles.fdg` is generated).
- `post_settings.fdg`: the block of a game and of a map on top of it, one effect as JSON and back, qualities of traced reflections.
- `post_cost.fdg`: sizes and steps of the effects at each quality, the model of their cost, the report for the editor.
- `post_volumes.fdg`: zones in the world with their own effects, as people write them and as a camera gets them.
- `frame_plan.fdg`: the order of the passes of a frame and which pictures share memory. If each pass already stands behind what it needs, nothing is sorted.
- Next: `ShaderGraph.cpp`, the texture graphs (`engine/render/graph`), live tuning when objects with state can live in Fledge, then the passes of `Prisma.cpp`.

Compared with the C++ before, on random and spoiled settings, with GCC and with Clang: the same digests. Digests: tests/fledge/post_effects.cpp.
One text differs on purpose: the note of the cost report names the file where the model is now. Speeds: docs/fledge/render.md.

RUN: cloud Linux x64, GCC, build with the engine: ctest 33 of 33 selected tests (shadows, STRATA, PRISMA, materials, Fledge), nemi_prisma_graph_tests; nemi_tests 280962 checks and nemi_gameplay_tests without a failure.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
