# fledge-world — stage 14: rules, routes, diplomacy, files of people

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: the readers of rules (`rules_*.fdg`), routes of maps, diplomacy of campaigns, JSON of imported people, coarse faces and skeletons.
- Tools for the next readers: `rules_doc.fdg` with `engine/fledge/RulesDoc.h` (a document as `Json` answers for it, with the log of keys),
  `packet.fdg` with `Packet.h` (structs as one list of numbers), `json_out.fdg` with `JsonOut.h` (JSON on its way to C++).
- `EffectParser` is gone. `ProgressionData.cpp` takes the payloads of perks from `Rules::perkHits`.

Results (Linux container, x64, GCC): `nemi_tests` 280,952 checks, 0 failed; tests rules_files, routes_data and campaign_treaties pass, also after the merge with compiler 90dc4d3c.

- Old against new: rules 107,000 documents, routes 60,000, diplomacy and people as in docs/fledge/world.md; the same to the bit.

NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android, a real GPU, renderbench, `check_feature.py`, the float mode of these tests.

Next: progression, designs of units, dungeons, decisions of computer players, the other logic of `engine/game`.
