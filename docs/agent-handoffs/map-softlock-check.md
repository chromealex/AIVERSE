# map-softlock-check

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** A prover over regions, gates, one-way links and actions with needs and effects, an adapter for game maps, frames and a report, and the block `softlock` of a map for doors that live in scripts. The search knows nothing about games; the adapter reads the movement grid and triggers of the match and changes nothing. Puzzles go to the existing solvers.

**Files.** `engine/playtest/SoftlockCheck.h`, `engine/game/SoftlockMap.h`; document `docs/softlock-check.md`, skill `aiverse-softlock-check`, page `demos/softlock`.

**Checked.** Tests `softlock*` and the operations over MCP: `docs/evidence/map-softlock-check-520.json`, `docs/evidence/systems-520-studio.json`. Integer search without platform code; run on Linux x64 with gcc. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. 

**Limits.** One player only; timing and jumps are not judged.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.
