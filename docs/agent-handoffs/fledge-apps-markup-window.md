# The window of MARKUP in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/markup_paint.fdg` (marks, pictures of the buttons and the round button of a phone as plain pieces), `markup_window.fdg` (how near
  the picture is, where everything is, what is known of a frame, what the bridge knows of an edit), `markup_guide.fdg` (what an agent is told it may
  change), `trail` in `markup_story.fdg` (the way back from a change). C++ side: `engine/markup/MarkupWindow.h` and `fledge/MarkupWindow.cpp`;
  `apps/client/MarkupPaint.h` draws the pieces with ImGui.
- Checked, old code beside new on the same random input: 103,422 results, 0 differ. Tests linked by hand and run: markup_view, markup_causes,
  markup_drawing_input, markup_shortcut_input, all pass. Syntax of the clients with the agent bridge on.
- That check found a fault of the stage before: `EditHistory::MaxText` was gone, and only a client with the agent bridge uses it. It is back.
- Not run: a real frame of the window, CTest, whole build, other compilers, macOS, web, phones.
- Slower: a pen mark of 200 points 3.2 us, now 6.1 us; the way back of a change takes all nodes (at most 512) to Fledge each frame it is shown.
- Next in these files: pairing files, the steps of the acceptance driver, the state of a drawing gesture (`MarkupDrawingInput.h`; InputFlow stays).
