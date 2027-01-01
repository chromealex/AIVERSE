# Lab and bench projects on Fledge

Base 10adc1132b, registration 5304a6153f, implementation f40f6a8252 on the 6.0.0 line.
The stable project paths now select lab and bench via fledgeRules. Removed the nine
replaced Lua sources and the Lab policy exemption. Native modules remain available.

## Compatibility

The direct project checks run without Git. Historical comparisons use git archive of
the base project or NEMI_LEGACY_LAB pointing at that checkout, including bench.
Provide it when running module_tests.py from a shallow clone. Clang and Mac CI
use a sparse checkout for the historical CTests. YAML parsed locally, hosted CI unrun.

Mac arm64 Release, deterministic unless noted.

- headless_lab, project_attrition, project_programs and twin_fields modules passed.
  Policy checks passed for both projects. AUTO selection passed in both numeric
  modes and the generic deterministic kit passed without a compiler.
- Four Lab and bench CTests passed. All 21 bench maps matched the original logs
  and replay checks. All 108 checksum rows matched the original, 32 openings passed.
- The recording renderer initially failed to link nemi_tests in Release because
  FlatDraw referenced three window functions. Applying the existing Apple dead
  stripping option for all configurations fixed it. lua_lab_prototypes passed
  14 checks including no simulation VM.
- Against native 257968fad3 over 11 alternating pairs, Lab 1300 ticks went from
  249.719 to 43.179 ms, checksum 3a0786557a6b55c0. Restore, load and replay passed.
  Bench n100_data 200 ticks went from 22.493 to 4.073 ms. The 120 second
  script_queries comparison went from 603 to 111 ms over seven pairs, checksum
  5f5331f70130c008. The binding audit counted 113 queries.
- Mixed host only, same executable with original Lua and direct rules, 1300 ticks
  regressed from 1637.130 to 1675.356 ms. Resolve before landing by avoiding
  repeated decoding of untouched rewind snapshots. No new default host selection.

Progress remains 31.4% switched and 59.8% written. Test projects do not count
towards engine source removal. Next see the mixed host state transfer checks.
