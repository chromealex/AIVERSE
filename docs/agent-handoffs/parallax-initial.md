# PARALLAX · 5.2.0 · Q3

Gameplay delivery record on feature/aiv520_parallax from
eef0da6d26a079655aa55a40acb3ca79723c0ee7. Q4 returned after the PALIMPSEST
history handoff. The roadmap is docs/gameplay/mechanics-5.2.md.

1. Reuse physical-interactions, CarryableDef and the engine's turn functions.
   Compute a single proposal from confirmed views, depth and object extents.
   Reject invalid geometry and size limits. Check fixed and floating results.
2. Check visibility, support and occupied volumes using SpatialWorld queries.
3. Revalidate authority at the command tick and commit geometry, mass and
   navigation as one operation. Handle two competing players.
4. Verify a plank bridge, disconnected cameras and replay across hosts. Add
   authored settings, MCP, Studio, graph surface, capture and browser demo.

The first stage is a pure single-command preview. It owns no simulation
state, device bindings or presentation camera. GPU and SIMD exemptions
cover this one per-command bounds and scale calculation. The host supplies
authoritative camera values derived from admitted commands.
