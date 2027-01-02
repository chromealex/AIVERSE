# Gather Lab community and project dispatch

Implementation 82b8c65b27.

Based on 99b828cfd3. Progress from tools/fledge/progress.py was 31.3%
switched and 55.5% written.

Compared GatherModule.cpp and Community.h against gather_community.fdg
and gather_lab.fdg. The project dispatcher now accepts ai_gather_lab.
The depot checks ownership and health before granting work. Election
uses discipline and delivered goods. Only confirmed deposits teach a
successful outcome, add evidence and publish knowledge. Empty failures
penalize a trial, while loaded interruptions cancel it. SOCIETY runs
before the shared budget. Story, evolution and creativity run before
planning, with one action stamp per actor.

Pinned fledge check passed both new modules. The focused fixed interpreter
tests in gather_lab_test.fdg passed the three insufficient budget cases
and the two-tick election. The initial assertion expected a reservation
on tick zero. Source review showed that observation precedes election,
and the corrected test confirms no lease then a lease on the next tick.
The long delivery test, float mode, C++ comparison and bidirectional
restore remain pending under the machine schedule. Nonzero LLM intervals
are rejected pending the separate bridge stage. No legacy deletion.
