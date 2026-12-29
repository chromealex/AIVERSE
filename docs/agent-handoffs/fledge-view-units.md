# fledge-view, stages 24 and 25: how units look and move

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- Stage 24: `engine/fledge/unit_look.fdg`, `exports/view_units.fdg`, `engine/view/game/fledge/UnitLook.cpp` (out of `GameLook.cpp`).
- Stage 25: `engine/fledge/unit_motion.fdg`, `engine/view/game/fledge/UnitMotion.cpp` (out of `GameAnimate.cpp`); `engine/render/fledge/PlayRows.h` has the
  rows of an `Animator`, taken out of `Animation.cpp`. `ModelChoice` keeps the clips as Fledge gives them (`clips`, `clipNumbers`, `clipEvents`).
- Results and times: docs/fledge/view.md, "How units look and move".

Not run at this commit: Metal, a phone.

Next: conditions, events and texts of `GameOverlays.cpp`; terrain and planets of the view.
