# Studio Plugin Manager · 2026-12-03

Owner build, feature/medical_sdk. Reuse the verified installer and Studio background bridge. Download, install, upgrade and remove the optional Medical SDK per user. Validate lifecycle and rollback in an isolated profile, desktop bridge and docking before delivery. Include the localized website catalog, the GitHub release link and checks for archive metadata and language navigation.

## Delivery on feature/medical_sdk

Registration b2ef753a1, tested implementation 8d98a36adb4183781f54b0fa10c0fe82eeaf53a2. The complete file list follows and is tracked in docs/features/studio-plugin-manager.json.
GitHub release https://github.com/chromealex/AIVERSE/releases/tag/plugin-medical-sdk-v1.0.0 targets the separately verified distribution at 9091cbec4a6c1d6ebadae3286a2f652bb3630df0. AIVERSE v3.2.0 retained Latest. Downloaded SHA-256 2160cfd71dbb6044c1e7d12ba7ea5656dd7b60b0ce261f8cafe764f6ff8ecb7a.

Mac arm64 WKWebView with production panel in a Vite test harness and four independent processes. Verified GitHub 1.0.0 download and install, test-only local 1.1.0 update, cancellation and confirmed removal, restart and clean profile. Offline fixtures cover wrong hashes, downgrade refusal, unexpected files, recovery and rollback. The MCP registry counted 499 clean and 501 installed. A separate clean tools/call studio_plugins_status returned latest 1.0.0 with empty active and installed, no profile files created.
25/25 CTest and 320/320 Studio web tests, 55 Python Studio checks with one skip. Site build generated 747 pages including nine plugin pages. Checked localized links, SHA-256, images and browser layout at 360, 1024 and 1440 CSS px. An initial Python 3.12 HTTPS certificate failure was resolved with the system CA fallback and verified against GitHub. See docs/evidence/studio-plugin-manager-mac.json, docs/evidence/studio-plugin-manager-mac.log.txt, docs/evidence/studio-plugin-manager-host.txt.
Limitations include ad hoc signing, Apple Silicon only and no real newer release. No end-to-end detached-window drag test. Next steps for MAIN are a merged-tree Mac quick gate, squash and site publication from clean main. No deployment of the site or engine release from this branch.

### Files
- CMakeLists.txt
- apps/editor/core/PackageOps.cpp
- apps/editor/core/StudioPlugin.cpp
- apps/editor/core/StudioPlugin.h
- apps/studio-native/CMakeLists.txt
- apps/studio-native/StudioHost.cpp
- apps/studio-web/src/App.tsx
- apps/studio-web/src/nestedDock.ts
- apps/studio-web/src/panels/StudioPanelRenderer.tsx
- apps/studio-web/src/panels/generated/PluginManagerPanel.css
- apps/studio-web/src/panels/generated/PluginManagerPanel.tsx
- apps/studio-web/src/types.ts
- apps/studio-web/src/windowGroups.ts
- apps/studio-web/tests/nested-dock.mjs
- apps/studio-web/tests/pluginManager.tsx
- docs/agent-handoffs/studio-plugin-manager-initial.md
- docs/agents/feature-policy.json
- docs/devlog/entries/2026-12-03-build-studio-plugin-manager.json
- docs/devlog/media/2026-12-03-build-studio-plugin-manager/manager-installed.png
- docs/devlog/media/2026-12-03-build-studio-plugin-manager/manager.png
- docs/devlog/media/2026-12-03-build-studio-plugin-manager/plugins-mobile.png
- docs/devlog/media/2026-12-03-build-studio-plugin-manager/plugins-site.png
- docs/devlog/systems.json
- docs/evidence/studio-plugin-manager-host.txt
- docs/features/studio-plugin-manager.json
- docs/handoff/studio-html5/plugin-manager.md
- https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plugin.md
- site/i18n/de.json
- site/i18n/en.json
- site/i18n/es.json
- site/i18n/fr.json
- site/i18n/ja.json
- site/i18n/ko.json
- site/i18n/pt-BR.json
- site/i18n/ru.json
- site/i18n/zh-CN.json
- site/manifest.json
- site/style.css
- skills/workflow/aiverse-editor-extension/SKILL.md
- tests/studio_plugin_manager.py
- tests/studio_plugin_site.py
- tools/medical-sdk/catalog.json
- tools/medical-sdk/manager.py
- tools/medical-sdk/package.py
- tools/site/build.py
- tools/site/render.py
