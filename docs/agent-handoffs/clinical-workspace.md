# Clinical Workspace · feature/medical_sdk

Shared Studio UI presentation update for time-series, measure, section, xray and annotate.
Apply the approved docs/medical-sdk-windows.md design inside the two tool surfaces.
Preserve draft and playback state, data colors and 8 px spacing. Verification below.

## 2026-12-03 · Physics / Studio UI

feature/medical_sdk implementation a2c55cea3153dab25e774f16eb2ef2edb060dd42.
Exact changed paths in git diff a2c55cea3^ a2c55cea3 and the updated manifests.
Shared UI and tokens only. No new MCP or native operations. The header identifies
the source and tool. Collapsing the aside preserves the current draft and cursor.
The body scrolls independently of the timeline. Controls stack at 670 CSS px.

Commands and results in docs/evidence/clinical-workspace-mac.json and its log.
All eight CTests and 320 web tests passed. Typecheck, production build, catalogs,
registry and site checks passed. Python Studio suite ran 55 cases with one skip.
See docs/evidence/clinical-host.txt and docs/handoff/studio-html5/clinical-workspace.md
for WKWebView and Chromium evidence. Captures in docs/devlog/media/2026-12-03-physics-clinical-workspace.
The native host used a development harness. Windows/Linux and packaged launch untested.
Next use ClinicalWorkspace for new SDK tools. Stage 2.1 and main integration remain separate.
