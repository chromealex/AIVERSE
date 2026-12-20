# PALIMPSEST · 5.2.0 · Q4

Branch feature/aiv520_palimpsest, base eef0da6d26a079655aa55a40acb3ca79723c0ee7.
Gameplay delivery record. The Q4 queue resumes after CHRONOS stage 2 and
the TRANSMUTE browser handoff. See docs/gameplay/mechanics-5.2.md.

1. Reuse portals-rewind for a bounded opt-in history on a live ECS entity.
   Start with a single structural piece. Whitelist its presence, health,
   armour and anchor flag. Exclude all debris, actors, clocks, inventory and
   counters. Resolve exact ticks only. Check stale handles, gaps, eviction,
   overflow, invalid values and persistence.
2. Check occupancy and resource ownership before a proposed restore. Reject
   missing supports, claimed debris or unsafe geometry without partial writes.
3. Commit through structure, collision and navigation owners. Keep unrelated
   objects and their clocks unchanged. Register opt-in native persistence.
4. Verify the bridge scenario across save and replay, independent hosts,
   Studio, MCP, graph authoring, performance, captures and a web demo.

The first stage is read-only with respect to the source component and world
time. GPU and SIMD exemptions cover one sparse snapshot and archive I/O per
call. No geometry solver, support traversal or batch simulation is introduced.
