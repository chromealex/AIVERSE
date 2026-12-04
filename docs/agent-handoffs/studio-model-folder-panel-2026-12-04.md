# Studio asset history panel, 2026-12-04

Revision fcd0d17a7d9d842d103d4edcf828f1c1d992b96d on codex/studio-model-folder-dec04.
Opt in via the modelFolder flag on the existing asset step or linked owner step.
Single steps retain their semantics. One model and one folder must be adjacent.
No change to native viewport placement. Current checkpoint format is unchanged.
Older Studio builds cannot recover a pending version 6 batch.

Release Studio built and opened a separate native QA project on Apple M3 Ultra.
WKWebView history at 1440 by 900 and a roughly 240 pixel dock showed both controls.
Clicked paired Undo and Redo and saw B/Pack become Pack then B/Pack. After restarting,
Studio still offered Undo. view_screenshot recorded both positions in the devlog.
Release --model-folder passed including reopen, stale version and authenticated
linked navigation with confirmation. Four Release CTests passed before additional
linked assertions. First UI typecheck lacked jsonc-parser and the first isolated
build missed the relative branding path. Installed package dependencies in the
build tree, retained the repository layout and rebuilt. Typecheck, Vite and
323 web tests passed. Python UI contracts ran 55 with one skip. Catalog and skill
audit passed. Linux CI evidence is in linux-egl-forest-2026-12-04.md.
Next rerun recorded checks, validate manifest, run Mac quick and verify publication.

apps/editor/core/Workspace.cpp
apps/studio-native/StudioSession.cpp
apps/studio-native/tests/StudioSessionTests.cpp
apps/studio-web/src/panels/HistoryPanel.tsx
apps/studio-web/src/panels/historyLogic.ts
apps/studio-web/src/types.ts
apps/studio-web/tests/historyLogic.test.mjs
docs/agent-handoffs/linux-egl-forest-2026-12-04.md
docs/devlog/entries/2026-12-04-studio-model-folder.json
docs/devlog/media/2026-12-04-studio-model-folder/history-0.png
docs/devlog/media/2026-12-04-studio-model-folder/history-2.png
docs/devlog/systems.json
docs/features/studio-model-folder-history.json
docs/studio-model-folder-history.md
skills/editor/studio-ui/SKILL.md
