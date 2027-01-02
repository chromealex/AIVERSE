# Compiled standard wave rules

Implementation ea87a6c79f.

Compared ScriptStd.cpp rRngUnit through rWaveObjective. Project scripts
can read detached wave definitions, access one-based counters, operate
the same lane clock, issue typed orders and use match events and RNG.
Existing std_rules and GameCore perform search, placement and orders.

Three script_waves tests passed in fixed and float under the interpreter.
The first fixture used a boolean structure marker. The loader requires
an object, so the test now places a real hall and verifies its priority
over a nearer unit. Other checks exercise two actual spawns, duplicate
wave suppression, stale handles, narrowing and RNG continuation.
No native build. ScriptStd.cpp remains in use. Continue with triggers.
