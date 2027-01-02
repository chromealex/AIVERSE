# Library demo weapons and objective startup

Base `cf3db29a52`, commits `0c071c2613` and `7739cdeaab`. The latest progress.py reading was 31.4% switched and 58.6% written.

Both `game/library_weapons` and `game/library_objectives` expose `initialize(x,document)?` for the shared native_fields projection and gameplay JSON. Their reference is `examples/native/libraries/ActionBotsConsumer.cpp`. The weapon example shares feed settings and initial ammo with library_action_bots through library_settings. It exercises feeds and shots against the original attachment, two layers, explosion target and aim point before emitting the three initial records. Objectives run the capture, payload and clock through objectives and award through match_rounds. The score event and hash are published together with all six records after validation.

## Reference and tests

A C++20 probe included the original translation unit and printed each native field and array after reading settings and calling the static examples. It used the existing headless flags and link dependencies. The float probe needed the original SpatialWorld.cpp built in float for the neighboring interaction consumer. Adding that unit resolved the initial link error.

* Weapons matched every byte of the three records for defaults, a seven-round magazine and a belt. Both implementations rejected an empty magazine and two coincident charge tiers.
* Objectives matched six full records, the hash and the event number in each numeric mode. One-tick capture failed during warmup as in C++. With zero warmup, one-tick capture and payload speed 500, one event was awarded. The native objective hashes were 3705737013927774699 fixed and 6405056825946610182 float. Two hills with zero rotation failed.
* Staged `tests/fledge/modules/library_weapons_test.fdg`, `library_objectives_test.fdg` and `library_action_bots_test.fdg` ran with JIT filters `library weapons`, `library objectives` and `library action` respectively. All three passed 2/2 each in fixed and 2/2 each with `--feature float`.

Next integrate these calls with the remaining library consumers. Full startup, application timings and switching remain with the host.
