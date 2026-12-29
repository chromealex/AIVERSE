# Forest updates in planetary matches

Implementation 330ba54ef5.

Base b9a93bbf4e. Progress 31.3% switched, 55.9% written before commit.
Compared WorldProcessesNativeModule.h, WorldProcessesPlanetForestPipeline.h
and checkScheduledPlanetForest. process_module installs process_forest
after banks and shares delivery, authority and region owners. The optional
map override replaces the entire forest document. The scheduler stages
climate, growth, decay, falls, nutrients and cumulative counters before
publishing state. Single-authority physics and capsule recipes still
require separate integration.

process_forest_test passed 3/3 fixed and 3/3 float in the interpreter.
The tree and grass cases use the original planet-demo and native intervals
2/3/4. Checked success ticks 0, 2, 3 and 4, lineage, habit, replay hash,
roundtrip and continued save bytes. Overflow after processing rejects the
whole batch, rejects a second attempt that tick and leaves the original
save intact after clearing the counters. No fresh native comparison.
Next integrate the capsule owner and exercise the native fall fixture.
