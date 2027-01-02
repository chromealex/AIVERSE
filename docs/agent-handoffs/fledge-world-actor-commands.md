# Headless actor saves retain commands executed after a load

Implementation b65f30812a.

Base `efb57ddf0d`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared `apps/headless/ActorRunner.h`, `engine/sim/Simulation.h:164–168`
and `engine/sim/Simulation.cpp:581` plus its serialization of pending,
executed and sequence data. The runner rejects an external replay
recording, yet its three-argument SimConfig keeps recordCommands enabled.
The Fledge actor runner had disabled recording inside the simulation.
Consequently a command taken from a loaded pending queue disappeared
from the next save after it ran. The world checksum did not reveal the
difference. `engine/fledge/game/headless_actor.fdg` now enables command
history for both the original and restore-verification matches.

Added a regression to `tests/fledge/modules/headless_actor_test.fdg`.
It saves two valid key commands due at ticks 0 and 1, resumes through
the actor runner with restore verification, then opens the first-tick
save. Before the fix the assertion for one executed and one pending
command failed. Now the next step records both commands, and the final
unsigned checksum matches the runner output. As in ActorRunner, quiet
and profile leave the two result lines intact and no tick-time or
checksum file is emitted. The external record and generation restrictions
remain in place.

Pinned `fledge check` passed. The interpreter filter `actor save`
passed 2/2 fixed and 2/2 float. No native run or whole build here.
Next cross-load an actor save containing queued inputs with both runners.
A separate gap is combined character and grid content under
`GameCore::gridContent`: the standalone actor host does not install the
grid and the shared registration callbacks in `game/outside.fdg` still
need their actor implementations. This change only addresses standalone
actor command history.
