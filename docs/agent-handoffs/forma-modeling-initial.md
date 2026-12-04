# Forma model import

Modeling, feature/aiv20261204_forma_modeling, base 28d2c65349432bebd1e2255d58c7cacf077d8899. Scope and paths in docs/features/forma-modeling.json. Optional external Forma CLI to native Modeling mesh documents. Verify two parts, material factors, revision conflicts, reopen, undo and GLB export. No runtime or simulation changes. NOT RUN at planning.

Planning commit 2675de31af30215012580096fa8dfd1adfe5e893 updated docs/devlog/systems.json, docs/agents/feature-policy.json, docs/features/forma-modeling.json and this handoff. Forma 91b530c3827dd2c85edc5704e29312062acdf361 built with cargo build --release --locked --bin forma. Native host configure initially lacked the Studio web bundle. Next use the existing bundle and implement the adapter.

## 2026-12-04 — external authoring adapter

Modeling owner, feature/aiv20261204_forma_modeling. Implementation 305311df9a2ad28b0b4743c55232a0269bc1af80. See docs/features/forma-modeling.json for exact paths. tools/models/forma.py uses the existing AutoLOD accessor reader and native Modeling Workspace. No runtime, save, graph schema or renderer changes. Original script remains external. The optional tool (GPL-3.0-or-later) runs in its own process. No vendoring or packaging. Import only trusted source. Whole-document replacement is opt-in and revision checked. Model export is separately retryable. Release note for 3.3.0 — import named Forma mesh parts and material factors for further editing.

Ran python3.12 -B tests/modeling/forma_import.py aiverse_modeling aiversemcp with AIVERSE_FORMA pointing at the locked release build. Two tests passed against the pre-existing Mac forest-impostor-contour hosts (docs/evidence/forma-modeling-live-1204.json). The older registry's tools/list matched mcp_registry but lacked unrelated building, lighting and macro operations. The native example exported 280 vertices, 268 triangles, zero degenerate and two draws. CPU aiverse_modelview --headless-capture cpu produced docs/devlog/media/2026-12-04-studio-forma/stand.png.

Chrome Playwright mounted this checkout's ModelGraphPanel through a local test bridge to the existing native Modeling CLI on a copy of the fixture. Selected stand, Geometry dependencies, post, changed copper to steel, used Undo to confirm copper, reapplied steel, saved and reloaded. Revision 2 showed steel (docs/evidence/forma-inspector.png and docs/evidence/forma-reopened.png). Desktop WKWebView interaction, Metal, Windows, mobile and web runtime, remote CI and merged-tree Mac quick gate NOT RUN. Next verify fresh Mac targets and filtered runner before integrator review.

## Fresh Mac verification

Tested d384a7b2efbdc4160dfdec2e46530547cc3b958d, same implementation as 305311df9a2ad28b0b4743c55232a0269bc1af80. Built aiverse_modeling_cli and aiversemcp in an isolated Debug macOS arm64 tree. Used an existing web bundle for Studio configuration. python3.12 -B tools/mcp/audit_registry.py aiversemcp --engine . --feature-manifest docs/features/forma-modeling.json found 502 operations, matching registry, no missing feature tools. Repeated the live command from the prior entry with fresh binaries on PATH, including a 240 to 300 mm base change and invalid Pipe input. Both cases passed. See docs/evidence/forma-modeling-fresh-1204.json and .log.txt.

With AIVERSE_FORMA unset, ./run-tests.sh --no-build --build-dir "$BUILD_ROOT/forma-src-1204/mac" --filter '^modeling_(forma|volume_csg)$' passed 2/2 in 8.54 seconds. Summary under test-reports/20261204-165252-65436. python3.12 -B tools/skills/audit.py --strict and python3.12 -B tools/site/build.py check returned zero errors. Ready for integrator review subject to native desktop interaction and the full merged-tree Mac quick gate. No release or site publication.
