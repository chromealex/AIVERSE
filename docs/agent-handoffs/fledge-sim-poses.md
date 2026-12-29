# Handoff: figures that play clips, rigs and graphs of poses in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, lands in `claude/project-thread-85kgdi`. The calculations and the readers of settings were Fledge before; these are the objects that
the hosts keep.

## Done

- `skeleton.fdg`: the model as animation sees it, its clips ready to play, clips as a table for the graphics card and its texture, joints of a skin.
- `anim_wishes.fdg`: what a host tells by name, and the world around the model.
- `anim_play.fdg`: `Animator`; what a clip does to the root and tells on its way (`AnimationPlayback.h`).
- `anim_rig.fdg`: rigs, bodies that reach and stand, walking, with what they keep.
- `anim_search.fdg`: motion matching. `anim_control.fdg`: controllers with layers of states.
- `anim_graph.fdg`: graphs of poses with all kinds of nodes, operations and traits of the host, clocks that go over to a graph that was read anew, the times of the nodes.
- `clip_sidecar.fdg`: `<model>.clips.json`.
- `anim_trial.fdg`: a graph with everything, for the tests.
- No new functions for C++. The files of `engine/render` wait for their callers (docs/fledge/render.md).

A graph is told apart by its `id`, which the host counts, not by its address. A clock for the times is a function of the host.

## Checked

Against the old C++, 2,500 runs by chance of each kind, all with the same bits: graphs (24 to 30 steps with states, subgraphs, rigs with contacts, searches, controllers, operations and
traits that fail, copies, kept clocks, questions about feet), rigs on a floor that moves, searches, controllers, animators with the table of the clips, roots and marks, and
sidecars with files of other models. Half of the settings have faults: then the text of the fault is the same. About a third of all graphs, rigs and controllers is refused, 14 % of the searches.

Only in one thing they differ: a channel of another file whose node does not exist is left out; the old code read past the end of its list.

`anim_trial.fdg` keeps sums that are rounded, because sines differ between platforms. They were made by the modules after the comparison, not by the old code.

## Not run

A real GPU (the texture of the table was only type checked), `nemi_tests`, the times of `anim_graph.measure` against the old ones, speed, wasm, macOS and Windows.

## Next

The systems of `engine/animation` on `ecs_world.fdg`: players, montages, faces, changes, the scheduler, sources of games, the director.
