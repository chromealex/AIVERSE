# Fledge, apps: stage 74, edits from the inspector of a project

- `apps/editor/fledge/inspector_edits.fdg` finds the control that Studio names, checks its value, reads what the script answers and makes the
  edits in the values of an object: all of them or none.
- `apps/studio-native/StudioLuaInspector.h` (529 lines, now 348) keeps the sandbox of the script and looks at files. An edit is JSON now.

Compared outside of the tree with the C++ from before: 360,000 random requests with random controls, values and answers of the script give
the same results and errors.

A click took 7 us without the start of its script and takes 24 us now, with the start 35 and 56 us. It happens once for a click of a person.

A preset of an effect with a number such as 1e999 gives its own error again (`replay_presets.fdg`).

Not run: the full build with this stage, Windows, macOS. The scripts themselves are still Lua.
