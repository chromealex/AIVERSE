# fledge-view, stages 41 to 47: when effects start, who plays them, signals of a game

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

| Stage | Commit | What | Compared with the old C++ |
| --- | --- | --- | --- |
| 41 | a4486ccd6 | cue scheduler | see "Gas, volumes and particles on the graphics card" |
| 42 | 02cce7910 | `fx_arena.fdg` and the emitters of the graphics card | 2,400 scenarios, 1.09 of the time |
| 43 | 47bb45b74 | `fx_playback.fdg` | 3,300 scenarios, the same time |
| 44 | f6520a982 | `fx_entities.fdg` | 15,000 scenarios, 1.3 of the time |
| 45 | f9a7ef72e | `graph_play.fdg`, `graph_on_card.fdg` | 36,000 scenarios, 1.22 of the time, one difference in statistics |
| 46 | a4bbeda3e | `fx_signals.fdg`, `fx_signal_graphs.fdg` | 120,000 scenarios, no difference |
| 47 | 2091ef0e0 | `fx_inbox.fdg`, `fx_surroundings.fdg` | 50,000 scenarios, no difference, slower calls |

- The table of old and new names and every difference: docs/fledge/view.md, "Gas, volumes and particles on the graphics card".
- Slower places are listed there with "to do"; they are for the round of speed before 6.0.0.

Checked here: the comparison above, own tests of the modules, syntax of the C++ that uses them. Not run at this commit: the full build and its tests, Metal, a phone.

Next: pictures of volumes in a scene (fledge-view-scene-volumes.md).
