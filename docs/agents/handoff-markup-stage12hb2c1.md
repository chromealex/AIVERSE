# MARKUP Stage 12H-B2-C1 — native reviewed draft and read-only transaction status

Base: a1d4d10dff183a0c05926ef09b43a2ddbbbacce6, feature/markup-completion, PR #342.

StudioHost now retains the exact native canonical draft and the five sanitized request fields in a one-shot review slot. The binding includes project, lease, annotation preview, exact frame key and simulation tick. A new review replaces the old one; failed draft attempts clear the previous slot. Existing preview reset on refresh/close/stop/lease change destroys it. The review ID is a correlation value, not an authorization credential. A future native caller must consume the review, establish trusted build/project/session Scope separately and revalidate the owner.

The Game MARKUP status response now includes read-only native Object transaction status even when a verified readback is pending and no frame exists. No Preview/Accept/Rollback mutation RPC was enabled. No changes to the authority, network, replay or save contract.

Changed: StudioMarkupReviewedDraft.h, StudioHost.h/.cpp, CMakeLists.txt, tests/markup/markup_reviewed_draft.cpp. Portable regression covers exact binding, replacement, invalid scope, explicit invalidation and one-shot consumption. Tests authored, NOT RUN; native/HTML compilation, actual Object adapter/Simulation regression, GPU/Metal, catalog and full CTest still NOT RUN. No runtime patch publication attempted.

Next: validate native integration, obtain genuine build ID and project manifest SHA-256 using the Agent Bridge identity algorithm, generate native per-session entropy, wire trusted local Preview/Accept/Rollback with one-shot consumption and local before/after imagery. Keep release and network mutation disabled until real native acceptance.
