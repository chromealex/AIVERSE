# Player and victory queries for compiled standard rules

Implementation 0cd84b2da4.

ScriptStd.cpp rPlayers through rSetWinner use the same live match as the
standard victory pass. Expose roster and wave copies, byte slot conversion,
optional team scores and tickets, the eight mode names, territory and winner.
Share guarded defeat including its reason with std_rules. Keep gDefeat
from ScriptApi.cpp distinct because it skips dead players and bypasses
the guard.

Three script_players tests passed under the interpreter in fixed and float.
Initial test assumptions corrected after inspection. The 8 by 8 map counts
64 cells even with no owner. In noUnits the surviving team is returned by
game_core.result while the explicit winner stays unset. No native build.
ScriptStd.cpp still has other entry points. Continue with waves and triggers.
