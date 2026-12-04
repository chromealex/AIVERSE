# Lazy CPU ripple fallback — 2026-12-04

Base 6825a920d44a6979dab977526ae22c6d5267c0c4; branch codex/nereid-lazy-ripple-fallback-dec04.

The full-source GPU selection route now prepares compute before CPU atlas construction. Eligible tiled translucent material groups submit a deferred query with shared immutable event ownership. CPU fallback uses original absolute double X/Z, double radius, exact legacy bounds and tie order, and the original packed float payload. LENS value-copy retains source ownership. CPU packets are materialized only for non-admitted or failed paths, including fallback on a late mobile-route change. A GPU-only view binds existing dummy white in the unused CPU atlas slot. No new GPU allocation beyond previous GPU selection. Existing per-item GPU selection disables batching; CPU fallback restores it. Non-tiled and opaque retain old behavior. Counters distinguish group deferral from draw packet deferral/materialization. No physics or ECS changes.

Extended native review regression with exact old/new CPU packet comparison after ingestion, current, wind, limit changes and snapshot lifetime after clear. Native compilation and runtime GPU tests pending; no PASS or measured speedup claimed. No main merge or default enable. CI follows the new branch. 
