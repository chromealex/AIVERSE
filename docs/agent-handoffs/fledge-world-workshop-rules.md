# Workshop rule actions

Implementation 3a50673e3c.

Started at 42d997d0e0. The last direct tests ran with workshop_fields and the working tree of the Workshop integration. Current migration figures are 31.3% switched and 55.6% written.

## Scope

Compared libraries/include/nemilib/mechanics/project/RulesBindings.h and RulesActions.h with engine/fledge/game/workshop_rules.fdg. The project dispatcher supplies normalized bindings and performs seat and replay admission. Rules install ordered ECS components for live entities and accept only cards owned by project_mechanics.

- Nexus links require exactly two distinct members per channel. The persisted event cursor orders original hits. The match damage owner receives each terminal part.
- Oath expiry and a one-time equipment offer reuse oaths and bag_rules. The offer commits only when the forbidden tag breaks the oath.
- Forensics reuses gather_society archive functions and society.advance. An interview opens one directed contact for a single tick. The private file stays on its owner.
- Glyph checks the saved vocabulary, learns one sign per event and sends the resolved phrase to the game gate lock command.

The standalone registry does not expose typed handles to existing schemas. A conflicting installed rules or society owner is rejected during setup. Combining the Workshop and a separately installed society suite needs a shared typed owner. The Workshop checks game inventory and item bags. An unrelated native InventoryComponent has no corresponding registered owner in this match.

## Checks

The first compiler checks rejected a block lambda, inferred long arrays and an unavailable finite predicate. The revised module passed fledge check. The initial three filtered tests passed. After adding private file and glyph coverage, fledge test --filter "Workshop rules" passed 4/4 in fixed and 4/4 with --feature float, using tests/fledge/modules/workshop_rules_test.fdg linked temporarily at the package root.

The fixture uses the original examples/native/mechanics520 rules and map. The oracle in tests/libraries/mechanics520_actions_tests.cpp expects 85 and 95 HP after the pulse, 75 HP after equipment, knowledge 6 after the interview and a closed gate after the phrase. All matched. The test restores the archive between interview admission and knowledge propagation, repeats the gate actions and compares checksums. Further cases cover the passive map, a third channel member, wrong ownership, rejected events, oath expiry and invalid saved records.

No new C++ build or full runner comparison was made in this stage. Next run the complete Workshop with the dispatcher, all mechanics and the original command replay against the native binary.

## Native save comparison

The final test uses tests/fledge/modules/workshop_chunks.fdg from the Workshop fixtures stage. It performs the five initial actions on separate ticks and compares all twelve rule schemas produced by the match at ticks 8, 13 and 31 with tests/libraries/fixtures/mechanics520 from native revision 3c3272df40. All six byte comparisons matched, including ordered headers and payloads. Loading the selected records and writing them again preserved every byte. This covers the rule schemas only.

During integration the setup callback gained a map argument. After updating the fixture to use the supplied map, the final filtered tests passed 5/5 fixed and 5/5 float, using temporary package-root test files and a local alias for the shared helper to avoid another agent's symlink. Both temporary files were removed.
