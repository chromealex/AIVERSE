# Studio preview sessions — Stage 2b map source (partial)

Implementation [eb6844a4](https://github.com/chromealex/AIVERSE/commit/eb6844a4859b4b087785674a4ded3d46e6ef8ce5). Base 901b84d6, feature/studio-preview-sessions. No main merge.

- MapDoc::loadPreview uses the existing map/terrain decoder with a detached owner and no history checkpoint restoration. PreviewMapReadScope restricts the map and terrain sidecar reads to regular files beneath maps/, rejects absolute/traversal paths and symlink components, and enforces a 64 MiB total raw input budget per load. Missing/incomplete sidecars fail the preview rather than silently dropping terrain. This is a trusted-local-project reader, NOT a sandbox against concurrent hostile filesystem mutation; model/texture dependencies resolved later by StudioScene are not covered by this input reader.
- StudioHost native open accepts an optional project-relative saved map. Current-map bindings follow the authored document; alternate maps stay pinned to a detached snapshot until explicit reloadPreviewSession. Rules and manifest post settings are taken from the open workspace; invalid rules fail closed. No alternate project or extension-provided rules loader. Rule/post/level-height changes invalidate pending and queued frames before submission/delivery. Project close clears source bindings. Changes to external assets, or disk maps without explicit reload, are not automatically watched.
- Portable path scope regression registered as studio_preview_map_scope. Native MapDoc loader integration and GPU asset completeness are not verified; full Studio compilation, CTest, Metal/Vulkan and performance not run. No claim of untrusted project sandboxing or complete render dependency validation. The raw input budget does not bound decoded map memory.
- Next: actual detached-map integration test with terrain sidecars, complete asset dependency validation and GPU two-context acceptance, then authenticated extension/HTML5 bridge and MCP/skill registration. Hospital pin unchanged.

## Actual focused verification

Reconstructed the three exact committed source/header blobs in a temporary Linux directory. Git hash-object matched:

- apps/editor/core/PreviewMapReadScope.h: 8b3ba3051b016e08151641d25aba8a33ffd46040
- apps/studio-native/tests/StudioPreviewMapReadScopeTests.cpp: 42edfe0c337151425d057a1c987e3e14b7c86bcb
- tests/TestCheck.h: fd05bba9eac84629863a9892278c1e0ecc1745ca

Both c++ and clang++ compiled with -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -I. and printed `Studio preview map read scope PASS`. Two successful runs of the standalone path/budget fixture, not a linked MapDoc or Studio test. Symlink cases in the fixture are conditional on successful symlink creation. Full native and GPU acceptance remain unverified.
