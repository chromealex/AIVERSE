# Run Bunker Wars acceptance on the Fledge simulation
Apps, claude/project-thread-85kgdi.
Implementation 31167a0ade.


Ported all ten cases of games/bunker-wars/tests/BwAITests.inc with the
project controller, Shroomwars data and match_run. The suite compares
case names against the original. It exercises configuration, exact
sends, four complete games, same-seed checkpoints, typed seat rewind
and corrupt slot rejection, serialized continuation, hypnosis, counters
and trigger effects. External Expert vs Ashley retains the native skip
when NEMI_BW_GAME_DIR is unset or the game requires additional modules.

First check corrected Garrison.count_ access. Locked packages and both
numeric modes passed nine local scenarios each. The tenth returned early
because no external game was supplied. Root CTest bunker_wars_ai and
fledge_battle_auto passed 2/2. The native comparison was by source,
since the old module still uses smartTarget and typeStatWithMorale.
The separate mind suite remains unchanged. This replaces the acceptance
target with the pinned compiler, not arbitrary native client projects.
