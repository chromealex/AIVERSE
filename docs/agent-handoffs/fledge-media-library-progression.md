# Progression library demo

Implementation 0cd189d29a follows c3a7fe9e29 and uses its native test driver. Last project measurement was 31.4% switched and 58.6% written.

- `engine/fledge/game/library_progression.fdg` follows `examples/native/libraries/ProgressionConsumer.cpp` and the constraints of `PerksConfigured.h`. It reads the authored definitions and deck, seeds the original perk stream, adds the hero and summoner, steps pickup lifetime and collection, grants XP and selects the bot offer using the real revision. The selection tick stays 2 even when landing was delayed, as in C++.
- `game/progression_loading` supplies both definition and settings hashes. The state checksum uses the three serialized payloads before adding them to the projection. Failed startup leaves earlier demo keys untouched.
- `tests/fledge/modules/library_progression_test.fdg` passed 2/2 on both fixed and float, including reopening all records and rejecting a drop that expired before collection.
- `python3 -B tests/tools/fledge_library_progression.py "$BUILD"` compiled the original consumer against existing macOS arm64 libraries. Nine documents in each numeric mode matched on all 21 rows, covering three successful configurations and six refusals. The first run from a staging directory used an incorrect relative path and was repeated from the repository root. Check caught an ambiguous empty callback, replaced by a named function.

Next integrate `initialize` in the library installer and check the whole demo. No full build or project suite ran here.
