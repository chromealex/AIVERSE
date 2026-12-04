# Studio independent preview — Stage 3l Windows dedicated package window

Base f3327822, feature/studio-preview-sessions.

- Added independent Win32 window and WebView2 environment with distinct profile directory, in-memory HTTPS document, shared CSP/page/fixture, mandatory resource interception and navigation/frame/popup/permission/download/external-drop guards. No shell asset mapping or broadcast registry. Native grant before navigation, direct reply to actual sender; document-start bootstrap completion awaited.
- Async environment/controller/bootstrap callbacks hold weak ownership; late controller is closed when mount was retired. Project lifetime and path revalidated during initialization. Close/process failure/project teardown disconnect the native message handler before forgetting its grant. Window count bounded even while initialization pending. Reuses existing COM helpers.
- Shared fixture env AIVERSE_STUDIO_PREVIEW_PACKAGE_FIXTURE_MAP for real native capture and shell RPC denial. Windows WebView2 profile directories are separate, not guaranteed ephemeral; cleanup/retention policy and real interception behavior must be checked. CSP and application routing are not an OS sandbox.
- Native Windows compile and WebView2/Vulkan runtime NOT RUN. Requires WebView2 runtime supporting existing Controller4 and WebView4 interfaces. GPU test target still Metal/Linux only. Installed SDK loader and Hospital pin integration remain open; no main merge.
