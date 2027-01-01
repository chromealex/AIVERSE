# fledge-render — stage 7: graphs of poses

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-animation-3.md.

- `engine/fledge/graph_settings.fdg` reads a graph with its subgraphs, `graph.fdg` has the clocks of clips, what they tell and the transitions,
  `pose.fdg` the mixes. `engine/render/AnimationGraph.cpp` goes through the nodes.
- `AnimationGraph::Condition` has the place of its parameter in `State::parameters`; the times of what clips tell are in `noteTimes()`.
- `tests/fledge/pose_graph.cpp`: random graphs with and without faults, subgraphs, operations and traits of the host that fail, clocks that a host keeps.
  Old against new: 18 800 graphs with five seeds, the same messages, states, times, notifies and bits of the poses.
- The tests of poses, searches, rigs, controllers and graphs made other cases with Clang than with GCC, because `+` and the arguments of a call are
  worked out in an order that each compiler chooses. Now both make the same ones; the recorded numbers are new, made with the C++ before.

Checked on Linux, GCC, Release: `ctest -R "fledge_|animation|motion|unity_anim|retarget|graph"`: all of what can be built here passes. Not built here: what
needs EGL or GLES headers or a GPU, and five tests that start the `nemimcp` binary.

Found, and left as it was: `restorePreviewClocks` sets the time in a clip but not the time with all rounds, so the next update goes on from the old one.

NOT RUN: a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: the rest of MACRO and STRATA.
