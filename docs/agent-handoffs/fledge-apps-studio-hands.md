# Hands on the windows of Studio, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `c181ea593` (InputFlow with names).

- `apps/editor/fledge/studio_binds.fdg`: keys, buttons and gates, short to write; other controls that a person chose (`apply`).
- `camera_devices.fdg`: swapped mouse buttons, sticks and triggers of the saved profile, gamepads as browsers tell them, fingers.
- `preview_hands.fdg`: the camera of a window with one thing in it, and the small one of effects. `scene_hands.fdg`: the camera of the scene.
- `panel_hands.fdg`: flat panels, the keys a person chose, sentences that are said. `panel_seats.fdg`: all open panels, their JSON, who has the
  microphone (`Ears` is what the system does with it, `apps/editor/EditorSpeech.h`), and the one page that draws marks on a picture.
- They use the modules `input_names`, `input_hands`, `voice_command` and others of the engine through links. No new functions for C++: the old headers
  stay until their callers are Fledge (`docs/fledge/apps.md`, "Ready, waits for its callers").
- `docs/fledge/apps.md` had two lists with that name and `tools/fledge/progress.py` read only the first: one list now, and the tool reads all of them.

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of the six modules | passed |
| Old headers beside Fledge in one program, the same random calls: previews | 720,000 steps, 0 differ |
| The same: the scene | 960,000 steps, 0 differ |
| The same: panels as JSON, voice, marks on a picture | 720,000 steps, 0 differ |
| `StudioPanelInputTests.cpp` and CTest, a real window, gamepad or microphone, speed, other compilers, macOS, web | not run |

Known difference: a key code with a zero in front (`F01`), which no browser sends, was F1 and is no key now.

Next: `StudioSceneShortcutInput.h`, `StudioSceneEditInput.h`, then the small headers of `apps/studio-native` that need no renderer.
