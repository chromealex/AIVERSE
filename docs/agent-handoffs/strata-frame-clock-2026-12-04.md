# STRATA view diagnostics, 2026-12-04

Revision e6bfa31490de4859b70ac6964ba7486b200b4ec5 on codex/strata-web-qa-dec04.

docs/agent-handoffs/strata-frame-diagnostics-initial.md
docs/devlog/systems.json
docs/features/strata-frame-diagnostics.json
engine/render/StrataFrameStats.h
engine/view/game/GameView.cpp
engine/view/game/GameView.h
tests/render/strata_debug_view.cpp

Release macOS x86_64 aiverse_game_view and aiverse_strata_debug_view_tests
built. CTest strata_debug_view passed in 0.96 s. The new fixture verifies
two interleaved clocks, 299 intervals in the first 300 samples and 300 in
the next window, and a fresh clock after reset. Existing log field names,
scene format, selector and defaults are unchanged. A rejected scene load
does not discard the current counters. No new GPU submission.

Pre-fix setup. The first desktop wrapper collided with an Emscripten name
and timed out. An isolated callback fixed it. Chrome on Mac then showed
the castle with and without STRATA. Galaxy A05s static measurements started
on base 66e9ad6f9. First interval excluded for both variants. Next exercise
the rebuilt diagnostic in a separate WebGL flight and run the Mac quick gate.
