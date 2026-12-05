# Optional Medical SDK · feature/medical_sdk

Base 96e5fff40. Build owns the package and installation. Modeling and Simulation retain shared APIs.
Release separately from base Studio. No auto-download or project-local executable discovery.
Validate clean engine, installation, incompatible or incomplete assets, MCP registration, Studio and removal. Not run yet.

## Mac installation and regression · 2026-12-03

Registration 01e174589. Tested implementation 9e7235980b940a3aa572b8770da28c80f969b8f6 on feature/medical_sdk.
All changed paths listed in docs/features/medical-sdk-plugin.json. Native ABI apps/editor/core/StudioPlugin.h, module https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/tools/medical-sdk/Plugin.cpp, host apps/editor/core/StudioPlugin.cpp,
manager tools/medical-sdk/package.py, UI apps/studio-web/src/StudioExtension.tsx and https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/apps/studio-web/src/medical-sdk/entry.tsx, tests https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/tests/medical_plugin.py and https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/apps/studio-web/tests/medicalPlugin.tsx. See https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plugin.md.

Configured build-volume plugin-default with CMake defaults, compile_commands excluded medical sources.
Built medical_sdk_package separately in medical-sdk/debug with AIVERSE_BUILD_MEDICAL_SDK=ON
and AIVERSE_MEDICAL_WEB_DIST set to the independent Vite output. Built native Studio, MCP,
session tests and the relevant SDK and modeling targets in this same compatible tree.
Initial build caught a name collision with project(), fixed by using directory.
Restored the release date from main after a roadmap insertion. Site check rerun.

Local development package MedicalSDK-macOS-arm64.zip, 7.2 MiB, stripped debug symbols and
ad hoc signature. SHA-256 2160cfd71dbb6044c1e7d12ba7ea5656dd7b60b0ce261f8cafe764f6ff8ecb7a.
Real install.command and remove.command in an isolated user directory. MCP 498 clean and
500 installed. Incompatible ABI and corrupted files rejected. Studio WKWebView checked
with and without the distribution. Viewer GPU comparison, undo/redo and reopen, atlas
exam 3/3, at least 8 px gaps. No user install or project modified.
24/24 serial CTest, 320/320 web, 55 Python Studio tests with 1 skipped. UBSan fixtures, 309 skills, 162 library entries and site check (117 entries, 0 errors) passed.
Full commands and results in docs/evidence/medical-plugin-mac.json, docs/evidence/medical-plugin-mac.log.txt, docs/evidence/medical-plugin-host.txt. Chrome captures use the actual
ModelGraphPanel and installed module via a test bridge. No public upload or main integration.
Next steps are signed and notarized release packaging, other OS checks, and the merged-tree
Mac quick gate before squash to main. No headset, new clinical validation or XR claims.
