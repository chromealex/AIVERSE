# Rehab Lab · Medical SDK stage 6

Base a8e2bc70cf058be7516d94686011a6845e4a3ecf after syncing origin/main. Registration 221e6e99fbdbbf57918e2fa546a056d45de95c79. Tested implementation b7a1f1a63e72bf78f05ea936efd245003aea4771 on feature/medical_sdk. VIVID editor tool, no additional simulation or device access. See docs/medical-rehab.md for units, assumptions and the sample workbook.

## Acceptance

- Motion Compare uses calibrated positions, elapsed time or normalized duration, and bounded interpolation between valid samples. At four seconds the same motion at half speed produced a 125.0 mm RMS difference by elapsed time and 0.0 mm after duration matching. A displaced wrist remained detectable. The approach does not align local tempo changes or remove translation.
- Range & Balance recovers an approximately 87.1 degree excursion and half the peak angular speed. Tested bilateral difference, horizontal movement of estimated COM, separate plate channel and missing frames. These are teaching measures, not clinical scores.
- Adaptive Exercises uses Studio GraphCanvas and a native linear sequence. Tested calibration, display, repetitions, rest, feedback, target cap, tracking interruption, invalid plans, hard stop at 80 degrees, undo and redo. The graph counts increasing angles only. Automatic layout was changed after visual review to prevent wires crossing cards. Rebuilt the ZIP and repeated the installed-panel test after correcting the shoulder connector.
- Progress Replay preserves paired sessions, settings, graph and notes in a portable local workbook. Exported the pair, deleted a note and restored it from the exported document. Verified shared cursor at 4.00 and 2.00 seconds. Protect exported data. Use de-identified recordings only.

## Evidence

See docs/evidence/medical-rehab-mac.json, docs/evidence/medical-rehab-mac.log.txt and docs/evidence/medical-rehab-host.txt. Native WKWebView in a Vite test harness loaded the production extension from an isolated Plugin Manager profile. All four tabs at widths 1180, 300 and 240 CSS px, minimum measured control gap 8 px. Chrome using native MCP captured the installed panel. This editor extension requires its native host. No standalone browser simulator or site deployment.

After implementing all four capabilities, 26/26 filtered native tests, 320/320 Studio web tests and 55 Python Studio checks with one skip. Verified the MCP registry with 499 base and 501 installed tools and no SDK panels in base web assets. The local site build produced 747 pages and passed all nine localized plugin catalog checks.

## Distribution

https://github.com/chromealex/AIVERSE/releases/tag/plugin-medical-sdk-v1.2.0 targets the tested commit. Mac arm64 ZIP 7364104 bytes, SHA-256 29a231bfee12dc995d6a2119bfd03be206856a754cfe7a4008d741271d8ddf04. Ad hoc signing without notarization. The manager from d0ec0446a found the update via GitHub in a fresh 1.1.0 profile, verified the archive, installed 1.2.0 and removed it. AIVERSE 3.2.0 still holds Latest.

Next steps for MAIN are the merged-tree Mac quick gate, squash and site deployment. The next planned capability is the stage 7 ownership audit. No changes to main in this worktree.

## Implementation paths
- CMakeLists.txt
- apps/editor/core/AnatomyAtlasOps.cpp
- apps/studio-web/src/medical-sdk/RehabLab.css
- apps/studio-web/src/medical-sdk/RehabLab.tsx
- apps/studio-web/src/medical-sdk/entry.tsx
- apps/studio-web/tests/rehabLab.tsx
- docs/agent-handoffs/medical-rehab.md
- docs/agents/feature-policy.json
- docs/devlog/entries/2026-12-03-vivid-medical-rehab.json
- docs/devlog/media/2026-12-03-vivid-medical-rehab/compare.png
- docs/devlog/media/2026-12-03-vivid-medical-rehab/elapsed.png
- docs/devlog/media/2026-12-03-vivid-medical-rehab/exercise.png
- docs/devlog/systems.json
- docs/evidence/medical-rehab-host.txt
- docs/features/adaptive-exercises.json
- docs/features/motion-compare.json
- docs/features/progress-replay.json
- docs/features/range-balance.json
- docs/handoff/studio-html5/medical-rehab.md
- docs/medical-rehab.md
- docs/medical-sdk-plan.md
- docs/medical-sdk-plugin.md
- skills/visuals/aiverse-modeling/SKILL.md
- tests/modeling/anatomy_atlas_mcp.py
- tests/modeling/medical_motion.cpp
- tools/medical-sdk/Rehab.cpp
- tools/medical-sdk/Rehab.h
- tools/medical-sdk/catalog.json
- tools/medical-sdk/package.py
