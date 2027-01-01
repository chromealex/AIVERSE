# fledge-apps, stage 30: names, versions and misspelt keys

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-replays.md, target `6.0.0`.

`apps/editor/fledge/names.fdg` (`Names.h`) has the rules for names of plugins, their windows, operations and pages, of screens and
material files, ranges of versions, the title from the id of a plugin, the key that a misspelt one probably meant and the keys that
docs/game-format.md does not have. The schema operation asks for all of those keys at once now.

Old and new code on random names, versions and texts, 3 seeds, 1800000 checks: 0 differences.

Before and now (Linux container, GCC, -O3, while the machine was building):

| Part | C++ before | Fledge |
|---|---|---|
| 748 keys in the 297 KB of docs/game-format.md | 73 ms | 2.4 ms |
| The meant key among 60 | 25 us | 9.4 us |
| A version in a range | 71 ns | 59 ns |
| Name of a plugin | 14 ns | 24 ns |
| Title of a plugin | 47 ns | 98 ns |
| File of a material | 56 ns | 73 ns |

The last three are slower by the way over the border between C++ and Fledge; they run when a list of plugins is read or a material is
saved.

Checks: tests/fledge/editor_names.cpp (also for `Replays.h`, built by hand) and `fledge test` pass; the changed files of
apps/editor/core compile. See the merge commit after this for the build of all.

Next step: other operations of the editor and tools/nemibuild.
