# FOLD · 5.2.0 · Q4

Gameplay record on feature/aiv520_fold from
eef0da6d26a079655aa55a40acb3ca79723c0ee7. Q3 returned after the PARALLAX
handoff. See docs/gameplay/mechanics-5.2.md for the release roadmap.

1. Reuse PortalSet and its local coordinate transforms. Validate the pair,
   aperture and round trip of one point. Reject degenerate, closed, unmatched
   and out-of-bounds seams. Check fixed and floating modes.
2. Route bodies, rays and projectile crossings through the shared portal owner
   with a per-tick crossing budget. Preserve velocity magnitude and orientation.
3. Refresh navigation links and visibility. Resolve closed or unloaded exits
   without duplicating entities in transit.
4. Exercise a large room behind a small doorway, player and bot movement in
   both directions, save at the seam, replay, authoring, MCP and a web demo.

No new persistent state in this stage. GPU and SIMD exemptions cover a
single portal-pair query with no body updates or bulk geometry.
