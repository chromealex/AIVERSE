# Indexed Lua project parameters

Base a62d917969. Implementation 27bca7b8c9. Test 2244162a4b.
Coordinated progress.py reading 31.4% switched and 59.1% written.

game/twin_syntax.fdg project_parameters binds each formal to a
project_arg node with its zero-based decimal index in text. This includes
positions past the supplied arguments and duplicate names. The VM must
read missing slots as nil and continue resolving locals from the end.
The project_function timer form still uses empty text. The existing
return parser already emitted false and the reason in order.

Compared engine/game/ScriptEngine.cpp beforeDamage (one argument),
allowBuild (five, including explicit nil for an invalid builder) and
hookAllows (two results, only boolean false vetoes). A temporary native
triggerlab script called can_build(player, _, x, _, builder, extra)
with (1, 'hall', 2, 3) and verified the last underscore read 3, both
missing fields were nil and the results were false and 'reason'. A direct
before_damage call also verified a missing second parameter. The native
arm64 runner logged 22 then 21, seed 1, workers 0, two seconds, checksum
e210222a6fadcd96.

A separate probe spawned a footman at (12,12) and called game.damage
from start. The native runner entered before_damage, passed its nil
check and logged 21 but then exited 2 with FDG1008 at match_transfer.fdg
line 20 (1 versus 138215), reproduced twice. That probe is not a full
match oracle. Recheck nested dispatch with the current runner.

Fledge 7e23e18aa9 ran twin_parameters, twin_project_syntax and
twin_after_syntax, 6/6 in each numeric mode. Covers zero through 200
positions, invalid names, excess formals, legacy nodes and both return
expressions. VM tuple lookup and veto integration are separate. No Ready
or generated changes.
