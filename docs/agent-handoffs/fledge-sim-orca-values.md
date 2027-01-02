# Reuse per-lane ORCA constraints and limit the dense neighbour sort
Simulation, claude/project-thread-85kgdi. Implementation 9f3e9e272e.

After f89c47d37d and ab4f051af6 the native 100-unit order case still
took 151.09 us/step versus 161.01 in standalone (16 pairs). Matched
Avoidance.cpp's sorted distance and entity order. Where every candidate
uses a slot, retain only the nearest prefix with stable insertion. Keep
the complete list where idle agents or shared destinations can skip a
slot. The shared solver uses scalar intermediates in the original order
and reuses independent line vectors owned by each lane. The original
attempt at generic value structs failed FDG0022 with this compiler.

movement_hot passed 6/6 in both numeric modes including lane reuse,
the full-sort comparison and idle and flow fallbacks. avoidance_scratch
also passed 6/6 per mode. Rebuilt Release and compared 21 maps with
257968fad3 including the 5000-unit orders case. All logs matched.
The 100-unit order case then took 140.18 us/step against 149.12 native
and 48 versus 52 ms for the 300-tick loop (eight measured pairs).
Skirmish still needs work outside the step. At 1200 ticks the step
was 61.79 against 66.06 us but the loop took 117 versus 101 ms.
Progress 31.3% switched, 57.8% written.
