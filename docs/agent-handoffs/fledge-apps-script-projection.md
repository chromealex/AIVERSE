# Project-defined interpreter ticks

Plan 9f989ba0b0, code b26ce38a3b, generated game 6ced526748.
The project installer registers a script_projection.Projection in
g.core.native.projections[id]. Its inputs callback fills four words
and optionally up to 254 seats. Its apply callback consumes the result
and grant count. The runtime validates buffer lengths at the boundary.
Each loaded script reuses a private buffer. The compiled system still
owns field layout, tick ordering and saves. The CLI and parity now
select registered modules without knowing the Pulse and Income names.

On arm64 macOS with 7e23e18aa9:

- The independent script_projection_test found a buffer length type
  mismatch before integration. After correction, four tests passed
  under JIT and interpretation in fixed and float, repeated after tuning.
  Income follows the old script's stock capacity rule. The compiled
  Income example can exceed that cap, so compare those variants separately.
- tests/tools/fledge_project_interpreter.py with the built host library
  passed parity and fresh serialized restore for the renamed clockwork
  project. The shield test uses its own callbacks and verifies ABI bounds.
- fledge_headless_auto and the three Release Pulse and interpreter CTests
  passed. The two native reference pins remain unchanged. The installer
  pin tracks only the reviewed project source. Generated game C passed
  syntax with fixed and float. check_feature.py accepted fledge-apps.
- Initial JIT measurement showed Pulse slowing by 8%. Reuse argument
  storage, avoid resizing unchanged arrays and read the period once.
  After tuning, the fixed JIT medians for 4000 steps changed from 620
  to 599 microseconds for Pulse and 1643 to 1304 for Income. Float
  changed from 621 to 595 and 1683 to 1313. Final Q16 values agreed.
- Release wall time includes startup and saving. For seed 5 and 18000
  ticks, 31 paired medians in ms for C++ vs interpreted headless were
  48.79 vs 29.76 for Pulse v1 and 48.65 vs 29.50 for v2. Both counters
  matched at tick 18000. Against the previous Fledge build, the same
  workloads measured 29.73 vs 29.91 and 29.73 vs 29.80 ms. No end-to-end
  improvement over the previous Fledge build is established for Pulse.
  Income parity at 300 ticks measured 17.49 vs 9.49 ms for C++/Lua vs
  Fledge and 10.11 vs 9.86 ms for previous vs current Fledge.

Next cover command, script_command and filter_command and their default
handlers in NativeLua.cpp. The four-word tick interface does not cover
these yet. Progress 31.4% switched and 59.9% written.
