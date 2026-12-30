# Damage between actors and grid units

Implementation 516230db22.

Base `dd3c5c28ac`. Latest integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Used `tests/shared_match_test.cpp` arena(), shotsHurtTheGrid() and
unitsHurtCharacters() as the oracle. The Fledge tests use the same
32 by 32 arena, tick rate, seed, loadouts, positions and damage table.
Before the fix both first-shot assertions failed. One hit remained on
the actor host in each case. The three guard and health tests passed.

In `engine/actor/ActorPeople.cpp` each hit goes into the world's GridHits
queue. `engine/game/SharedMatch.cpp` drains it after character units
exist. In Fledge the callback fed a private recording queue even when
the grid had its own. `engine/fledge/game/actor_play.fdg` now looks up
the resource at each ASK_HIT_BODY call. The grid applies damage exactly
once using the current character entity and its slot. Only isolated
actors without the resource still use h.hits, as read and cleared by
actor_match_record.fdg and cleared by actor_keeper_record.fdg. No
changes were needed in actor_shots or shared_match.

Pinned interpreter filter `shared damage` on
`tests/fledge/modules/shared_damage_test.fdg` passed 6/6 fixed and 6/6
float. This covers the nearest target, attacker and death event, a
stone building, friendly fire on and off, a guard acquiring and killing
a character, respawn, wall occlusion, healing and fractional HP. An
additional case exercises crossing.refresh, rollback and save/load
before subsequent hits and checks the drained queue. Earlier drafts
had invalid fallible lambda and compound assignment syntax, corrected
before the behavioral checks.

No native run or access audit in this stage. Next compare the adjacent
flyingShotsBladesAndGrenades() cases and exercise actor-only recordings
when the full runner is available.
