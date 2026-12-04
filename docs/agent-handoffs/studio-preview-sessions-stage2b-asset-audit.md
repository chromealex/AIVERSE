# Studio preview sessions — Stage 2b asset audit (partial)

Base 0225283f, feature/studio-preview-sessions.

- Independent StudioScene opts into strict external-model streamer diagnostics; ordinary Scene still shows proxies and counts rejected assets as completed for editor progress. Invalid/missing model paths, unsupported geometry, model upload errors and model/instance caps fail an independent preview. Material override resolution warns on missing slots/references and failed texture loads; resident referenced ordinary PBR, subsurface, MACRO and graph texture indices are checked. Strict mode re-resolves override layers each sync so a previous cached failure cannot silently disappear.
- StudioPreviewRenderer checks the audit after preload and capture; an errored output never carries successful RGBA payloads. Normal asynchronous retirement rules remain unchanged.
- Strict planetary preload is explicitly unsupported (ordinary planet Scene unchanged); do not claim planet preview compatibility until forest/terrain/model readiness has its own integration. Built-in primitive materials, imported formats that discard broken references before the audit, terrain/sky/post dependencies and external file-change tracking are not fully audited. No full render asset completeness or security sandbox claim.
- Portable audit fixture registered as studio_preview_asset_audit; full linked Studio, native GPU, real frame comparisons and latency/memory acceptance not run. Next: linked detached-map and GPU acceptance, additional strict dependency coverage, then authenticated extension/HTML5 bridge and MCP/skills. No main merge or Hospital pin change.

## Actual focused verification

Implementation: [a3d32bc4](https://github.com/chromealex/AIVERSE/commit/a3d32bc4eb26702bebd3d3d00d52fdcd5741dd69).

Reconstructed the three exact committed source/header blobs in a temporary Linux directory and checked git hash-object:

- StudioPreviewAssetAudit.h: 7571a9cc7768adb6b8a3aba6f6647c011dffbdd0
- StudioPreviewAssetAuditTests.cpp: 64c7d26c14941a137c993c6ca19081159708ec32
- tests/TestCheck.h: fd05bba9eac84629863a9892278c1e0ecc1745ca

Both c++ and clang++ compiled with -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -I. and printed `Studio preview asset audit PASS`. This is a standalone diagnostic fixture using test texture handles; no linked native renderer, RHI or actual GPU texture was exercised. The integration and native acceptance gates remain open.
