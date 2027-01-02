# Combat and sensing at library demo startup

Base `75092f4714`. Commits `59cddea5a2` and `15edaad585`. Latest progress.py reading for the port was 31.4% switched and 58.6% written.

## Integration

Use `game/library_combat.initialize(state, document)?` and `game/library_senses.initialize(state, document)?` in the order of the original consumers in `examples/native/libraries/ActionBotsConsumer.cpp`. Both accept a native_fields projection and a gameplay settings JSON document.

The combat sample uses combat_states and combat from windup through the first active contact. It checks the hit list and lock, then stores the actor and swing records. The sensing sample calls game/senses.step_senses_open for the two guards, preserves the disguised intruder and stores the game/saved_parts campaign sensing body with record kind 48. The state hash covers the body alone. The configuration hash follows the three field groups in SensesPersistence.h.

## Checks

A C++20 probe included the unmodified consumer translation unit, parsed the JSON with readGameplaySettings and called both static functions. The builds used existing headless link inputs, with unused examples stripped, once in fixed and once with NEMI_NUMERIC_FLOAT. The first launch had a shell here-document terminator issue, fixed before running the probe.

* Combat returned hash 5330753808484029302 with defaults and 8957785057568420987 with poise 80000 and windup 3 in both modes. Both full stored arrays matched. Reducing lock range to 500 failed the fixture.
* With default senses the C++ state hashes were 2908051789233674603 fixed and 3409341276120015076 float. Changing sight near range, relay and gain settings changed the meters from 11 and 6 to 43 and 28 and hashes to 4851733235596086229 and 2698797798265023814. The test checks both configuration hashes, both state hashes and reads the saved record back. Equal suspicion and search thresholds failed.

In the staged module tree, `fledge test --filter "library combat" library_combat_test.fdg` and `fledge test --filter "library senses" library_senses_test.fdg` each passed 2/2. Repeating with `--feature float` passed 2/2 for each. The sources are in `tests/fledge/modules`.

Next integrate the remaining consumers before switching the aggregate library demo. No full application build, aggregate startup or throughput measurement was performed here.
