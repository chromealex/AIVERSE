# Optional editor tests on 5.2.0

## Internal build plan and scope

Base `3c3272df409baab18add0cabddad1b748dc05a0f`. The Workshop QA run stopped in `tests/tests_editor.cpp` when the test target had no editor core. Apple Clang reproduced six undeclared references in `editor_sim_event_names_cover_boss_events`. Its three functions belong to `apps/editor/core/SimTools.cpp`.

In progress. Use the same `AIVERSE_TESTS_EDITOR_CORE` guard as the header and the link dependency. Keep the event assertions unchanged and all unrelated tests registered. Compile the translation unit with and without editor core. Check symbols in both objects. Record the stage SHA and results here.

This fixes the existing test dependency only. The build manifest and roadmap track this correction separately from the mechanics. No engine, runtime or configuration changes.
