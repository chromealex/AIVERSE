# Idle command and ability passes in the standalone match
Apps, claude/project-thread-85kgdi.

Implementation 9ca7faa5ae. Compared the submission order in match_run
and expiry in engine/game/Combat.cpp at 257968fad3. The sent queue is
detached before callbacks as before, except an empty batch needs no new
array. Skip empty buff filters and caster-only work when there is no
ability state. Timed summons and buffs still expire at the original ticks.

match_idle_test.fdg passed 286/286 including imports in fixed and float.
Covered staged commands separated by empty batches, sequence order, stable
expiry with no casters, exact expiry boundary and silent summon removal.

ARM64 Release AUTO with 7e23e18aa9, skirmish seed 1 and one worker.
Before this change the 2400 tick loop initially took 341.5 vs native 313 ms
while compiling. With less contention it tied at 286 ms, with a slower step.
After this change plus 3626f695ae and 80ad2bf1f8, twelve alternating pairs
during the full build, the 1200 and 2400 tick checksums matched 257968fad3
(3903ba358c23ab26 and 6b8c4058502650e5). Native to Fledge median loop
127.5 to 116.5 and 313 to 306.5 ms. Instrumented mean ticks regressed
86.90 to 102.47 and 104.60 to 114.57 us. Performance gate still open.
Isolated movement and order improvements do not establish end-to-end parity.
Repeat under idle conditions and profile path searches. Progress 31.3%
switched, 58.3% written.
