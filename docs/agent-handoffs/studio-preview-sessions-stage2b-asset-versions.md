# Studio preview sessions — Stage 2b asset generations (partial)

Base 99a80be6, feature/studio-preview-sessions.

- StudioPreviewAssetVersions observes project-relative dependency metadata (file size and modification time, including missing optional files); rejects unsafe components and limits entries to 4096 per context. No directory-wide scan. Independent Scene observes model paths, wind sidecars, actual model-loader reads, materials.json and its reader requests, material override texture requests, and PostFX image requests.
- Before a cached context is reused, the renderer checks its recorded dependencies. A changed context is recreated only after resource-idle confirmation. A change during multi-tick preload or rendering fails the frame; a change before owner delivery clears the queued pixels and returns a retryable error. A new request can rebuild from the changed assets. Owner isolation and GPU retirement remain in force. Main Scene does not enable this audit.
- Metadata checks are demand-driven, not a proactive file watcher; idle panels need another request to refresh. This is not a content hash, atomic filesystem snapshot or security sandbox; same-size changes with restored timestamps can escape detection. Coverage is limited to the instrumented readers, not every terrain, sky, baked-lighting, procedural or native dependency. Planetary strict preload remains unsupported. A scan of up to 4096 entries per context is not yet profiled; queued results retain bounded copies of metadata.
- Registered portable CTest studio_preview_asset_versions. Focused test passed on GCC and Clang; evidence below. Full native compile, actual GPU texture reload/readback, native visual acceptance and performance not run. Next: linked native acceptance and authenticated HTML5 bridge. No main merge or Hospital pin change.

## Actual focused verification

Implementation: [7045aa92](https://github.com/chromealex/AIVERSE/commit/7045aa925eb9ece8914e2e53553a1d8992d90730).

Reconstructed the exact committed portable source files in an isolated Linux container. All three git hash-object results matched the fetched GitHub blob identities:

- StudioPreviewAssetVersions.h: c5619eb7de8725fcb85592c016d059ca0448d0a1
- StudioPreviewAssetVersionsTests.cpp: e14726dcc9ff6e240e3d6de04a78630eaa6956e0
- tests/TestCheck.h: fd05bba9eac84629863a9892278c1e0ecc1745ca

GCC 14.2.0 and Clang 17.0.0 both compiled with -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -I. and both printed `Studio preview asset versions PASS`. Two actual successful executions. The fixture uses temporary files, not a linked StudioScene, real GPU or native asset loaders. Symlink case is conditional on successful symlink creation. Full Studio build and native acceptance remain unverified.
