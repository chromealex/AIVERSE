# Keep negative ECS audit scenarios in CTest
Apps, claude/project-thread-85kgdi.
Implementation d128d583ac.


Compared the existing native access checks and the three deliberate
violations in match_audit_test.fdg. The derived suite now requires nine
cases, six for derived state and three for diagnostic behavior.
Root deterministic CTest fledge_shared_match and fledge_ecs_derived
passed 2/2 in 49.64 seconds. See fledge-sim-match-audit.md for both
numeric modes. Keep the native audit until same-value writes and
changes reverted before return can be observed.
