# Player command deadlines in the shared script archive

Base 427493c334. Plan 5b518166f2. Code and regression tests a7692f39ac.
Last shared progress before integration was 31.4% switched and 59.2% written.

## Scope

GameCore.h delegates minimumSaveVersion and serializeState to Planets.cpp
and Save.cpp. Their Fledge counterparts use game/planets.grid_save_version,
game/internal.has_native_cooldowns and game/outside.archive_part. Native
commands without a user script require v19 once the first cooldown begins.
When a user script owns state the same rows belong to its own stream.
Versions 20 and 21 can also be pre-integration files with no timer block.

In engine/fledge/game/rule_scripts.fdg the common writer now rejects
a partial roster, a nonempty roster without commands and any row whose
width differs from the number of commands. It writes the zero padding
for slot zero and each permanent seat in order, even after elimination.
The reader stops immediately on invalid padding or incomplete rows.
Queries check the player roster, row width and tick rate as in
ScriptEngine.cpp. No command handler, per-tick system or ABI changed.

## Verification

A temporary C++20 probe included Internal.h and Archive.h, compiled
scriptCommands and scriptCommandCooldown from ScriptEngine.cpp and
ioCooldowns from Save.cpp verbatim, using the original World, PlayerRoster,
ScriptStore, ScriptCommandsConfig and ScriptCooldowns. Explicit typed
resource construction fixed the first probe's brace deduction failure.
Clang -O2 with NEMI_NUMERIC_FLOAT=0 and 1 gave identical results for two
players, two commands and deadlines [42,0] and [0,UINT32_MAX].

* Absent rows wrote a zero count. One row failed before the count.
  Valid rows wrote 28 bytes including two zero words after the count.
  Only the native-only record made hasNativeCooldowns true.
* Long or empty second rows failed after 20 bytes. Zero commands with
  rows failed before the count. At tick 2 and rate 20, remaining time
  was 131072 Q16 steps. Empty row, rate zero, missing player and expiry
  each returned zero.
* Before the fix the interpreter accepted the first overlong row,
  failing the new test while passing two controls. The first test draft
  also needed an explicit long type for nested arrays.
* Both modes of Fledge 7e23e18aa9 passed 4/4 in
  tests/fledge/modules/native_cooldowns_test.fdg and 4/4 in
  tests/fledge/modules/native_commands_test.fdg. These cover full match
  save/load into the same run, legacy absence, corruption and truncation,
  mixed modules, scripted and zone saves, deep and shared snapshots.

## Boundary

No header gained Ready status. GameCore.h also exposes GPU contexts,
host systems and native definitions beyond this focused comparison.
Internal.h's scriptPart uses a permanent seat or a resource in C++.
Standalone Fledge keeps timers and area membership on the match's
Scripts object. Independently validate the scheduling and shared-host
contracts before removing either header. Run the combined module suite
after integration. No full build or header removal was attempted.
