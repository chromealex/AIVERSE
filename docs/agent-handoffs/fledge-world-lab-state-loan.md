# Lab state during native match callbacks

Registration e1ded89d2d, implementation 298e329aa5. Follows the project change
f40f6a8252 on 6.0.0. The native host owns canonical bytes. Keep them through
callbacks until a handler asks for rules.state(g). On refresh discard edits
from the previous loan. Hash and archive use the same bytes as host.save.
Only the Lab token selects deferred decoding. No native extension ABI change.

## Mac arm64 deterministic Release

- Regression in host_rules_test.fdg covers pass-through, flush, mutation and
  reattach. host_rules, headless_lab, project_tables, twin_command_tables,
  twin_fields, project_attrition and project_programs passed. Regenerated the
  fixed and float game library. Built both headless hosts and nemi_tests.
  lua_lab_prototypes passed 14 checks. Both AUTO tests passed with the external
  historical fixture, including stale data rejection. Float execution untested.
- Original Lua project and direct Lab with the same mixed executable, 11 pairs.
  Before optimization the 1300-step median regressed 1637.130 to 1675.356 ms.
  Now 1652.400 to 1559.373 ms, repeated 1661.528 to 1555.887 ms. Wall time
  1917.305 to 1830.493 and 1931.545 to 1825.446 ms. At 200 steps the loop
  improved in both samples (258.797 to 253.545 and 262.305 to 256.015 ms).
  Short wall time was noisy, 360.137 to 392.924 then 322.220 to 316.714 ms.
- Original native 257968fad3 against rebuilt standalone Fledge, 11 pairs.
  Lab 1300 ticks 251.855 to 44.270 ms, n100_data 200 ticks 23.040 to 4.152 ms.
  Restore, replay and load passed. All 21 bench maps matched logs and replays,
  all 108 deterministic checksum rows matched. At 120 seconds of Lab simulation
  the median of seven pairs was 612 to 115 ms, checksum 5f5331f70130c008.

Progress 31.4% switched, 59.8% written. Next consolidate the remaining native
map generation CLI with the standalone implementation and keep native setup
for user modules. No claim of full Lua removal or speedup across every mode.
