# Library demo action bots

Base `198fb1a974`, implementation and regression test `af9fe8d383`. The current progress.py reading for the port is 31.4% switched and 58.6% written.

## Scope

`engine/fledge/game/library_action_bots.fdg` implements `actionBotConsumerExample` in `examples/native/libraries/ActionBotsConsumer.cpp`. Call `initialize(state, document)?` with the shared native_fields projection and gameplay settings JSON. The startup fixture uses the existing duels, feeds and squads policies with one random stream, then writes two scalar fields and three stored byte arrays. It hashes the three typed memories before adding the storage envelope. The configuration and perception follow `libraries/include/nemilib/bots/ActionBotConfig.h` and the example. No combat state advances.

## Verification

A small C++20 probe included the original consumer translation unit, parsed each test document with `readGameplaySettings`, called the static example on an empty NativeState and dumped all values and array entries. It used the existing headless compiler and link settings, dead stripping unrelated consumers, in fixed and NEMI_NUMERIC_FLOAT modes.

| Input | Objective | Fixed hash | Float hash |
| --- | --- | --- | --- |
| Schema version 1 defaults | 1 | 7699291259247965620 | 7018862289254700800 |
| Distance weight 200, no aim error, shape 3, attacker weight 0 | 2 | 3133978192672680720 | 8218578937786884724 |

`tests/fledge/modules/library_action_bots_test.fdg` compares all three arrays byte for byte and both fields. Both native variants rejected speed 1, gravity with zero speed and all-zero offense weights. The test checks that rejection preserves existing state. An initial run rejected backticks in the JSON fixtures. With quoted strings, `fledge test --filter "library action" library_action_bots_test.fdg` passed 2/2 and the same command with `--feature float` passed 2/2 in the staged module tree.

## Next step

Connect this call in the library demo startup sequence once the other consumers are available. The aggregate startup and a full application build were outside this check. Keep the C++ entry point and the other examples in place.
