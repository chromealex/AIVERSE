# Keys of the scene and MARKUP of Studio, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-studio-hands.md`.

- `apps/editor/fledge/scene_keys.fdg`: shortcuts of the scene and its edits with the mouse.
- `markup_captures.fdg`: one picture at a time from a device, the pixels read back for a frame, the picture of a scene with its camera and
  with who stands behind each pixel.
- `markup_reviews.fdg`: a draft as the page sends it (all its checks and refusals), what the inspector may show, which frame a page has got, a draft
  that a person looked at, a question to an agent that is asked once, a second look after the agent is done.
- `markup_object_change.fdg`: a change of one object from the pause to the next picture and back, on `live_session.fdg`.
- No new functions for C++: the old headers stay until their callers are Fledge (`docs/fledge/apps.md`, "Ready, waits for its callers").

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of the four modules | passed |
| Old headers beside Fledge in one program, the same random calls: keys and edits of the scene | 1,800,000 steps, 0 differ |
| The same: the three modules of MARKUP | 1,400,000 steps, 1,750,608 answers, 0 differ |
| `StudioCaptureSlot` beside the old one | not compared, a test of the module only |
| CTest, a real window or frame, speed, other compilers, macOS, web | not run |

Still C++: `StudioMarkupDrawable` (Metal), `StudioMarkupHistory.h` and `StudioMarkupAgentJournal.h` (order of writes on disk, needs `fs.sync`; their
rules are in `markup_records.fdg` and `agent_runs.fdg`), `StudioMarkupNativeIdentity.h`.

Next: the small headers of `apps/studio-native` that need no renderer.
