# Restore model viewer shortcuts

PR 281, issue 270. The material, variant, pause and team keys are evaluated outside the Space loop.

Implementation paths: apps/modelview/main.cpp.

Combined native and platform verification is pending.

Source verification for https://github.com/chromealex/AIVERSE/pull/281 at f2a00c184. The author built modelview under GCC with warnings as errors. Interactive key presses were not verified in that run.

Mac native event probe passed Q, M, V, P and T, ignored repeated P, and preserved the walk-mode Q binding. The fixture created the normal ImGui context and called Viewer::event on a real Viewer linked to the built modelview objects.
