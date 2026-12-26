---
name: aiverse-mechanic-composer
description: Build a unit mechanic from a sentence out of ECS systems AIVERSE already has, see the change of rules.json and prove it in a match with and without. Use when asked "make the archer slow enemies", "the mage summons wolves", "explodes on death", auras, lifesteal, stuns, shields, before writing scripts or native code.
---

# Mechanics from a description

Reference: `docs/mechanic-composer.md`. Code: `engine/playtest/MechanicComposer.h`, `engine/game/MechanicTrial.h`.

1. `mechanic_compose {"text": "..."}` with the words of the person, Russian or English. Nothing is saved.
2. Read `parts` first: is every `effect`, `trigger`, `target` and number what was meant? `notes` name what was assumed. If a part is wrong, do not reword the text
   again and again: pass `parts` yourself, with ids from `mechanic_blocks`.
3. `notUnderstood` holds clauses no block answers to. Tell the person about them. Look for an engine system in `docs/game-format.md` (`rules_schema`), then a Lua script;
   never drop them silently.
4. A part with `pass: false` does nothing in this game. Look at `with` and `without`: a type without a weapon, a target the weapon cannot reach, an immune type.
5. Show `changes` (before and after) to the person, then `mechanic_apply` with the same input. Keep the `changes` it returns: they are the `undo`.
6. The trial is one unit on an empty field without the scripts of the game. Afterwards check balance and real maps: `scenario_run`, `balance_duel`, `playtest_run`.
7. A new block: one row in `effects()` and its branch in `effectJson()`; the test `mechanic_composer` plays every effect with every trigger and checks the named systems.

Not this skill: abilities with levels, charges and cast times (`aiverse-abilities`), a mechanic the engine has no system for (`aiverse-new-mechanic`).
