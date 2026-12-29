# engine/markup in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/markup_shapes.fdg` (marks, bounds, owners of pixels, masks, boxes of the interface), `markup_report.fdg` (texts for an agent),
  `markup_picture.fdg` (the picture with marks, small pictures of the last seconds), `markup_changes.fdg` (edits, their history, the pause),
  `markup_story.fdg` (causes of a change, replay of a frame). Calls: `exports/markup.fdg`; C++ sides: `engine/markup/fledge/Markup.cpp` and
  `MarkupStories.cpp`. The headers of `engine/markup` keep types and declarations; about 1,070 lines of C++ are gone.
- `outcomeName`, `carryName`, `logicName`, `CauseReport::state` and `name` now return `std::string`.
- Stays C++ for now: class `Session`, words taken out of texts, reading back from the card, `reproPoint`, `reproReplay`, `reproReaches`.
- Checked, old code beside new in one program on the same random input: 4,263,008 results of 44
  functions and rules (marks, reports, pictures, history, pause, causes, replays), 0 differ. Found and fixed on the way: points of a mark are
  scaled in 32-bit numbers, and large exposures round halves to even.
- Tests of MARKUP linked by hand and run: perf, clip, redact, post_execution, alpha_stats, reactive_stats, refresh,
  ui_coverage, scene_capture, view, agent_review, frame_delivery, reviewed_draft, object_authority, object_outcome, fresh_recheck,
  studio_capture, edits, agent_journal: all pass. session, history, native_identity, object_transaction, causes and repro only compile so far.
- Not run: CTest, whole build, other compilers, macOS, web, the tests that need Metal or Vulkan.
- Slower than before: small pictures of the last seconds, see `docs/fledge/apps.md`.
