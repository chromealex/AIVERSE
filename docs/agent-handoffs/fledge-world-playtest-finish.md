# Completing observed runs and classifying replay failures

Implementation 9fc7903634.

Base `ba0ad7807e`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

In `apps/headless/main.cpp`, play launches a single simulation and prints
setup and generated map details before calling runSoftlock. The Fledge
CLI used to launch a second match when a generated map needed reporting.
The playtest and softlock paths now share the launch helper. The latter
passes that run to check_started and keeps those messages even if the
analysis or report directory fails. The zero-second path still performs
softlock analysis.

In runPlaytest a failed frame or replay write does not stop publication
of the run JSON. Fledge now attempts all optional files and adds the
replay field only after successful storage. The replayCommand remains
available and cleanup of an existing partial file is best effort. A
failed mandatory JSON write remains an explicit error in Fledge.

In replay the loader, data hash and build checks precede replaySimulation.
Their failures keep the replay prefix. A simulation setup failure now
uses the outer exception diagnostic as in main.

## Checks

Before the fix, the new generated-map check counted two reads of rules
instead of one. A valid replay with a missing module also produced the
wrong error prefix. The test uses an existing regular file as the parent
of an unavailable softlock destination and in-memory callbacks for
generation, replay and optional writes.

The pinned Fledge interpreter passed the playtest finish filter in
`tests/fledge/modules/headless_playtest_finish_test.fdg` in fixed and
float, 3/3 each. Existing fixed filters passed for playtest admission
(3/3), headless save and verify (1/1) and headless vault (2/2).
Manifest JSON and diff whitespace checks passed.

No compiled driver run or forced filesystem cleanup failure here. Next
check optional output failures in a compiled run with a writable runs
directory and unavailable media destinations.
