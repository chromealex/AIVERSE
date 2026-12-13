# UI sprites • 2026-12-13

Game UI • `feature/aiv20261213_ui_sprites` • implementation `5f1fd4b725726ffe3c7c3dfacf3c4743cd6de2db`
from `2730b18d7faebebbece26c34e060b29d124e657a`. The 32 implementation paths are
enumerated in `docs/features/ui-sprites.json`. The worktree was isolated because
the original checkout had an unresolved devlog merge. No integration or publication.

## Delivered

- `tools/art2d/UiSprites.h`, `UiSprites.cpp`, `ui_sprites_main.cpp` and root CMake targets
  implement offline export for four finishes, optional accent and two scales. GPU-TWIN: exempt — bounded offline authoring of a fixed sprite set, never a runtime pass.
- `apps/editor/core/UiOps.cpp` exposes preview/create. `apps/studio-native/StudioTools.h`
  and the Branding tab in `apps/studio-web/src/panels` use the shared baker via studio.op.
  Version 1 JSON stores physical bounds and border, PNG carries alpha, RCSS sets
  display scale. Existing saves, maps, screens and client runtime are unchanged.
  Export requires an unused directory, rejects symlink parents in the project UI path
  and has no map Undo. The recipe covers a fixed selection of icons. Use a new folder
  for a variant and change the RML link. No prompt service or automatic screen layout.
- `examples/ui-sprites/index.html` compares the actual CLI outputs.
  Each kit uses the same class names. Load one sheet at a time.
  See `docs/ui-scripting.md` and `skills/ui/aiverse-game-screens/SKILL.md`.

## Verification

Mac x86_64 Debug, AppleClang, external build tree. Initial Studio configuration
needed a web bundle. The isolated web build initially lacked sibling editor JSON
and branding assets. Restoring the sibling inputs fixed both checks. A standalone
arm64 link against x86_64 artifacts failed. CMake supplied the matching architecture.
A first preview exposed nested JSON due to chaining Json::set. Separate assignments
and regression coverage fixed this. Empty inline fixture elements submitted only
nine patches until explicitly given block layout, as documented for screens.

- `cmake --build "$BUILD_ROOT" --target aiverse_ui_sprites aiverse_ui_sprite_tests aiversemcp aiverse_studio_session_tests`
  passed. `ctest --test-dir "$BUILD_ROOT" -R '^ui_sprites(_mcp)?$'` passed in two
  focused selections. `docs/evidence/ui-sprites-mac-1213.json` records the clean
  rerun at the implementation SHA. All eight style/scale combinations submitted
  19 textured draws through the real RmlUi parser to a recording render interface.
  Checked rects, resolution, borders, transparent edges, repeatability and invalid recipes.
- `python3 tools/mcp/audit_registry.py "$BUILD_ROOT/aiversemcp" --engine . --feature-manifest docs/features/ui-sprites.json`
  passed. Real stdio calls proved exact PNG preview parity, reopen, duplicate refusal,
  invalid arguments and symlink protection. `aiverse_studio_session_tests --ui-sprites`
  passed read-only preview, stale project rejection, creation and duplicate refusal.
- `npm run typecheck` and `npm run build` passed (Vite chunk size warning).
  `python3 -m unittest tools.studio.test_design_system tools.studio.test_web_bundle`
  ran 10 cases with 1 skip. Playwright Chrome checked gallery first load and reload,
  375 and 1100 px, all four selectors and an identical downloaded Relic PNG.
  A missing favicon was fixed. The Studio layout check used the real React panel
  with fixed preview responses from the exported sheets. Browser viewport width
  below the shell minimum clips the entire app. Retested with the dock itself
  constrained to 240 px inside an 800 px shell, all controls fit. The accompanying
  images show this isolated layout check, not a native WKWebView session.
- `python3 tools/skills/catalog.py check` passed 330 skills. Scoped strict audit passed.
  Full `python3 tools/skills/audit.py --strict` failed on the existing
  `modeling_undo` reference in the unrelated modeling skill.
- `cmake --build "$BUILD_ROOT" --target aiverse_studio` passed. Existing unused lambda capture and deprecated WKProcessPool warnings appeared.

## Next

Exercise the native window and capture an actual project before publishing.
Check phone rendering, non-Mac hosts and preview latency. Review the unrelated
modeling skill diagnostic with its owner. Run the strict feature check again,
sync the updated main and pass the merged-tree Mac quick suite before squash.
CI, merged-tree quick, site publication and hardware rendering NOT RUN.

## Stage 2 scope • 2026-12-13

Generate new coordinated designs in the existing baker from an optional seed.
Verify variation beyond tint, exact preview replay, existing presets, safe export
and use of the same native code in Studio, CLI, MCP and a local WebAssembly example.
