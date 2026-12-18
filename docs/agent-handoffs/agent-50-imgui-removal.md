# agent-50-imgui-removal: remove the ImGui editor (5.0 theme 9)

Roadmap `studio/imgui-editor-removal` (target 5.0.0). Manifest `docs/features/imgui-editor-removal.json`.
Branch `agent-50-imgui-removal`, based on main 4f8862a3. Owner rule for this round: no push, no PR, no CI
run from the branch; CI runs once on main after MAIN integrates. The removal is a separate commit so MAIN
can include or drop it.

## Stage 1: inventory and plan (2026-12-18)

### What `apps/editor` contains

Measured with an include-closure scan over every tracked C++ file outside the ImGui UI (seed: CMake
sources of the `aiverse_editor` executable plus `apps/editor/windows/*`).

| Part | Files | Users |
|---|---|---|
| `apps/editor/core/` (241 files) | `aiverse_editor_core` static library: `Workspace`, `MapDoc`, every `*Ops.cpp`, project history, collab, NativeBuild, FileAssoc | `aiversemcp`, `aiverse_studio` and its tests, many CTest executables. Stays. |
| 26 shared files at `apps/editor/` top level | `AuthoredWaterQuery.h`, `AuthoringComponents.h`, `AuthoringWater.h`, `ClientHost.{h,cpp}`, `Devices.h`, `DocumentEntityIdentity.h`, `EditorEntityAdapter.h`, `EditorSceneNodes.h`, `EditorSelection.h`, `EditorSpeech{.h,.cpp,_mac.mm}`, `EditorTransformGizmo.h`, `EditorWorldEdit.h`, `Physis{Authoring,DiagnosticDemo,GizmoGeometry,LiveEdit,NaturePreview,RemoteEdit}.h`, `SceneRenderable.h`, `TerraWeave{ForestPreview,ForestTiles,PlacementMask,SparsePreview}.h` | Studio native host, core ops, `tests/editor/*`, PHYSIS and TerraWeave tests. Stay. |
| ImGui UI: 43 top-level files + `windows/` (57 files) + `animation/AnimationEditor.h` | `main.cpp`, `Editor.{h,cpp}`, `EditorShell`, `EditorTheme`, `EditorUtil.h`, `EditorWindow.h`, `EditorAgent`, `EditorPlayOps`, `EditorWorld`, `EditorFxOps`, `EditorClientPlay`, `EditorOpenFile`, `EditorProjects`, `EditorGameWizard`, `EditorMcpConnect`, `EditorNativeBuild`, `DetailsPanel`, `GameHud`, `EditorActor.cpp` (linked from `engine/actor/CMakeLists.txt`), `NatureGizmos.h`, `PhysisFieldEditor.h`, `PhysisSceneOverlay.h`, `ScriptHudDraw.h`, `ViewportGpuRetirement.h` and the other UI-only headers; 51 `AIVERSE_EDITOR_WINDOW` registrations | Only the `aiverse_editor` executable. No file outside the UI includes them except the archived, unbuilt `examples/experimental/genre-integration/source` snapshot. |
| `apps/editor/branding/` | `icon_1024.png`, `AppIcon.icns`, `AiverseEditor.ico`, `editor.rc` | `icon_1024.png` is used by `tests/tests_editor.cpp` and the file-association logo; art comes from `tools/branding/logo/make_logo.py`. Only `editor.rc` is an `aiverse_editor` build input. |

The `aiverse_editor` target is already opt-in: `AIVERSE_BUILD_EDITOR` defaults to OFF, and every
workflow, preset, release script and `aiversebuild` invocation passes OFF. Nothing in CI builds it.
`NativeBuild` already builds project-specific Studio (`aiverse_studio`), not the ImGui editor.

### References to the ImGui editor outside its sources

- CMake: the `aiverse_editor` block in `CMakeLists.txt` and the `if(TARGET aiverse_editor)` hooks for
  fx preview, dictation, i18n/ui, GameHud, open-file/project icons, hosted client play;
  `engine/actor/CMakeLists.txt` (`EditorActor.cpp`); the `AIVERSE_BUILD_EDITOR` option and its use in
  several `OR` conditions.
- Workflow path filters: `gpu-batching.yml`, `terraweave.yml`, `texture-rhi.yml`,
  `spectrafx-validation.yml`, `physis.yml` (shared headers, still valid), `enhanced-input.yml`,
  `prisma-final-validation.yml`, `studio-validation.yml` (`apps/editor/**`, still valid).
- `-DAIVERSE_BUILD_EDITOR=OFF` in about 30 workflows, `run-tests.sh`, `CMakePresets.json`,
  `tools/aiversebuild/main.cpp`, release and Studio verification scripts, Python test helpers and all
  nine READMEs. Kept working: passing OFF stays accepted after the removal.
- Tools: `tools/studio/migration_audit.py` (+ test) reads the `apps/editor/windows` inventory;
  `tools/numeric/numeric_mode_debt.json` lists five window sources; `tools/branding/logo/make_logo.py`.
- Manual capture scripts that drive a running ImGui editor over the agent link:
  `tools/editor/{alpine_beauty,alpine_cards,nereid_legacy_water_shots,prisma_waterline,terra_forest_perf,terra_horizon_shots}.py`,
  `tests/shader_graph/editor_smoke.py`, the non-Studio branch of `tests/modeling/mcp_preview.py`. None is a CTest case.
- Release index: `tools/release/publish_builds.py` still recognizes `aiverse_editor` in old packages; kept so
  older archives index correctly.
- Docs and skills: README (all nine languages: Agent window config, editor flag), `docs/breaking-changes-5.0.md`,
  `docs/migration-5.0*.md`, `docs/agents/editor-unification.md` and its AGENTS.md routing row,
  `docs/agents/mcp-coverage.md`, `docs/studio-html5-parity.md`, `third_party/fonts/README.md`,
  `engine/physis/AGENTS.md`, skills `aiverse-script-hud`, `aiverse-lens-native`, `aiverse-prisma`,
  `aiverse-spectrafx`, `aiverse-physis`, `aiverse-roads`, `aiverse-terraweave-caverns`, `aiverse-water`.
  Handoffs and evidence under `docs/agent-handoffs`, `docs/handoff*`, `docs/evidence` are historical
  records and are not rewritten.

### Parity checklist

- `docs/studio-html5-parity.md` § Window inventory: one row per legacy window (51). Its own header says
  inventory coverage does not establish workflow parity. Rows still name open Windows checks for:
  animation_graph (skinned playback), console, fog, materials (visual acceptance), rules (WebView2),
  studio_frame_capture, lens_cameras (runtime), Game window settings (runtime), Windows WebView
  interaction, physical Vulkan and native Unicode overlay text in general.
- `docs/devlog/systems.json` `studio-only-editor` is `in-progress`; `imgui-editor-removal` is
  `in-progress` with "Windows verification is pending".
- `docs/agent-handoffs/release-50-pr-integration.md`: "No ImGui removal or release until the missing
  workflows pass."

### MCP operations only the ImGui editor registered

GUI operations registered by the ImGui shell and windows with no registration by name in
`apps/studio-native` or `apps/studio-web/src`: `animation_assets_open`, `device_list`, `device_set`,
`fx_preview`, `graph_gpu_owner_profile`, `graph_live_owner_profile`, `graph_live_owner_snapshot`,
`graph_live_owner_watch`, `material_preview`, `play_command`, `play_units`,
`region_ownership_diagnostics`, `shader_graph_preview`, `shader_graph_preview_status`, `view_lighting`.
Core stubs exist for `device_*`, `play_*`, `region_ownership_diagnostics`, `graph_*_owner_*` and
`view_lighting` (listed by `aiversemcp`, refuse without a GUI host). After removal these tools have no
live implementation. The Studio panels cover the same workflows interactively; agent access needs Studio
registrations. This is a removal blocker for MCP parity, not for the build.

### Plan

1. Main CI: the Windows MSVC job on `main` already builds the Studio frontend; add `npm run test:web`
   so the Studio web suite runs on Windows (this commit).
2. Removal (separate commit): delete the ImGui UI files and `editor.rc`, the `aiverse_editor` target and
   its hooks; `AIVERSE_BUILD_EDITOR=ON` fails at configure with a pointer to Studio; keep `apps/editor/core`
   and the shared headers where they are. Moving them would rewrite include paths in about 300 files that
   other agents edit in parallel, and the layer checker does not cover `apps/`, so no move is needed.
   Update tools, docs, skills and READMEs.
3. Verify on Linux: configure with Studio and tests, build `aiverse_editor_core`, `aiversemcp`,
   `aiverse_studio`, the editor test executables; run the Studio web suite and focused CTest cases.

### Evidence for this stage

- Studio web suite on Linux x64 at 4f8862a3 (Node 22.23.5): `npm run test:web` in `apps/studio-web`,
  552 tests, 547 pass, 0 fail, 5 skipped.
- `python3 tools/agents/check_feature.py docs/features/imgui-editor-removal.json` after this stage.
- NOT RUN: any CI (owner rule), macOS (no Mac here), Windows.

Next: removal commit.
