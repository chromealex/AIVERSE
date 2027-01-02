# Gather Lab spectator data

Implementation d634ec3e06.

Branch `codex/nemi-dec29-port`, starting revision `8be1c899c0`.
Last tracker 31.3% switched and 56.4% written.

Compared `examples/native/universal_ai_gather/native/CommunityPresentation.h`
and GatherModule.cpp viewSnapshot with the new
`game/gather_presentation.view_snapshot(state,viewer)`. The result is a
game_data.Node. Missing community state, any viewer except seat 1, an
invalid journal or an incomplete visible cast produces JSON null. The lab
retains immutable placement order from setup. Positions 1 through 6 must
be visible to the observer both on the vision grid and by unit visibility.
The depot must be alive and owned by the workers. Workers also require
current board membership and progress. The aggregate is built only after
these checks. No inspection data, evidence or LLM payload is copied.

The output includes exact decimal strings for packed entity IDs, workers
in packed order, current orders and offices, decayed affect, active trial
assignments, directed trust maxima, quest and scene progress, and aggregate
genome fitness with integer division. The two event histories each contribute
at most six candidates before merging with dialogue choices. Equal ticks keep
source and iteration order. Speech expires after tick 80 inclusive.

The interpreter passed 4/4 fixed and 4/4 float in
`tests/fledge/modules/gather_presentation_test.fdg` on the real project
files with CPATH set to the repo root. These include hidden cells, cargo
for each cast member, missing progress, malformed scenes, strongest valid
contacts, negative fitness, speech expiry, equal-tick ordering and unchanged
match checksum. The first check required predicate lookup for entity IDs.
One filtered fixed test each passed for the two synthetic Lab constructors
in gather_creativity_test and gather_reports_test. Both use an empty
placement list since they have no public map.

Next connect the project view callback alongside the separate local
inspector. No UI, native run or complete module suite in this stage.
