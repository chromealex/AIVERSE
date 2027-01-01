# fledge-render — rays through relief from one frame to the next

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-relief-graphs.md.

- `relief_history.fdg`: matrices that only turn and move, what a pixel shows of a relief in two frames, how a point moved between them.
- `relief_pieces.fdg`: flat pieces, patches and clusters of triangles, their boxes and trees, rows for the graphics card.
- `relief_pixels.fdg`: packed pixels, which of them can be asked again, the plan of a frame.
- `relief_budget.fdg`: how many rays, places and draws a frame may have.
- C++ that is left: `engine/render/MacroSurfaceRayHistory.cpp`, `MacroSurfaceRayPieces.cpp`, `MacroSurfaceRayCalls.h`.
- Next: `GeometryScene.cpp`, `Lights.cpp`, the passes of `Renderer3D` with `engine/fledge/gpu*.fdg`.

Compared with the C++ before: equal bit for bit apart from the order of boxes in trees (docs/fledge/render.md). The parity test
`spatium_migrations_render` checks the whole box, the links and that each face stands once, no longer all bytes of the tree.

Checks on Linux with GCC (Release): the 85 tests of the changed parts (graphs, relief, PRISMA, models, materials, shadows, software OpenGL and
Vulkan) and `macro_scene` pass. The general suites: docs/agent-handoffs/fledge-render-baked-light.md, which landed together with this.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
