# Character Creator macOS header · 2026-12-04

Implementation 9a1e023ba6fb101e5e010ed47d90601c88ec9215 on feature/medical_sdk. Native Studio WebKit supplies the macOS host signal. The existing StudioPanel header reserves space only when the main titlebar is absent. No renderer or bridge changes.

- apps/studio-web/src/panels/generated/HumanCreatorPanel.tsx
- apps/studio-web/src/panels/generated/HumanCreatorPanel.css
- apps/studio-web/tests/vividReference.tsx
- apps/studio-web/tests/vividReference.mjs

Use the isolated VIVID fixture with --header. Checked widths 240, 360, 440, 441, 680 and 1080 px with or without a project and with or without the main titlebar. See docs/evidence/vivid-header-host.txt and docs/evidence/vivid-header-mac.json. Screenshots vivid-creator-header.png and vivid-creator-narrow.png are in /Volumes/KINGSTON/AIVERSE-builds/medical-sdk. The narrower page uses the actual 1440 x 900 window. Windows and Linux were not run. Recheck if the system titlebar size changes.
