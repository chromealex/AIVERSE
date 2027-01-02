# Gather reports and intelligence

Implementation c854709a66.

Base `8a2c9a2416`. Latest `python3 tools/fledge/progress.py` figures
from the integration run were 31.3% switched and 55.5% written.

Compared the source of `CommunityReports.h`, `Community.h` and
`GatherModule.cpp` in `examples/native/universal_ai_gather/native`
with `BehaviorIntelligenceEcs.h` and `engine/fledge/Minds.cpp`.
`engine/fledge/game/gather_reports.fdg` records confirmed yields via
`rumours.hear`. It snapshots all three senders before relay, attenuates
credibility and orders by root, decreasing strength and sender index.
Forgotten reports still advance the watermark. The current assessment
consumes 65 Intelligence credits, with actual work of one plus retained
reports. Utility reads the previous knowledge sample and current scope.

Native v1 `ai.intelligence.evidence` uses 34 bytes of header, 46 per
report and 43 of assessment. `demo.ai.community.report-cursor` uses
three uint64 roots. The load validator checks source, claim, observation
tick and observer watermarks together.

Pinned `fledge check` passed on `tests/fledge/modules/gather_reports_test.fdg`.
Its five cases cover delayed propagation, duplicate paths, budget and
disclosure, eviction across restore, record sizes and invalid provenance.
Execution remains pending during the build pause. Run
`python3 tools/fledge/module_tests.py gather_reports`, then compare a
community-enabled native save and checksums with the integrated host.
No dispatcher, native bridge or CMake changes.
