# Float Strategy v4 in AUTO
Apps, claude/project-thread-85kgdi.
Implementation 0066600666.


Compared examples/native/strategy Strategy.cpp and AdmissionConsumer.cpp
registered as strategy_demo v4 to the Fledge installer on Skirmish, both
x86_64 float. tests/tools/fledge_headless_strategy.py --float passed seed 3
(240 ticks, 18 commands, 12 checkpoints). Float catalog comparison passed
seed 7, 300 ticks, c4ac702e7bfe705a, including cross-loads, local replay
and rejection of replays with a different build identity. AUTO and strategy
CTest passed 2/2. Keep the explicit project pairing. Next verify Pulse v2.
