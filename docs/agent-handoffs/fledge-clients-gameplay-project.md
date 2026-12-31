# Gameplay settings for a project and its actors

Base 572bd3fa9e. Registration 6d14e5b48a, ce834c72cb and d855379ea6.
Implementation and regression tests ee8aada369. Last shared progress
before integration was 31.4% switched and 59.2% written.

## Scope

Configuration.h is generated from libraries/spec/gameplay.json together
with gameplay_spec.fdg. Keep that schema as the source of truth. The C++
template visits fields in declaration order, invokes the existing Fledge
validator and only publishes a value when the error list is empty.

engine/fledge/gameplay_settings.fdg now exposes defaults, each_setting,
load and named. Sections share a document's row and metadata. The visitor
receives the two names, switch flag and current value. It returns a
replacement, with native boolean conversion for a switch. load accepts
an existing game_data.Node, preserves all errors and suppresses partial
results. The original C ABI still fills the caller's row, including valid
parts of an invalid document. An unknown field lookup returns -1.

Library startup and the demo use the parsed configuration directly.
Empty configurations retain the LibraryDemo.cpp defaults. Library spawn
and game/actor_modes.fdg share locomotion_states.of_section, which
converts the settings to simulation units and orders switches and timers.
Previously actor startup parsed the entire schema again for each field.
The startup integration test caught the former library_spawn use of a
raw row after the loader changed. The new path uses the loaded section.
An early import alias shadowing a function parameter was also corrected.

## Comparison

* Built tests/libraries/gameplay_tests.cpp on its own with Mechanics.cpp,
  Json.cpp, Fixed.cpp, FixedMath.cpp and the existing nemi_fledge library,
  Clang C++20 -O2 and -ffp-contract=off, NEMI_NUMERIC_FLOAT=0 then 1.
  Gameplay configuration, commands and subsystem scenarios passed twice.
* A temporary C++20 probe included Configuration.h and LocomotionModes.h.
  With the documents from tests/fledge/modules/gameplay_project_test.fdg,
  the default and tuned values mixed to 2796780867 and 775051608.
  eachSetting visited 484 fields including 46 switches. Its type sequence
  mixed to 450121751. The 38 sections and ordered field names taken from
  each f(s.section.field) in the generated header mixed to 3707975167
  over ASCII section, dot, field and LF. Each mix starts at 7 and XORs
  a 32-bit value then multiplies by 16777619 modulo 2^32.
  All ten errors matched in order for the invalid document.
* Native locomotionConfigHash for default and tuned settings was
  9081448796468792098 and 4259510808736847460 fixed, 4412594177803264658
  and 4406926124012455199 float. Both actual actor settings and conversion
  from the ABI row matched.
* In each mode Fledge 7e23e18aa9 interpreter filters passed for gameplay
  project (3/3), library startup (2/2) and library demo (3/3).
  tools/libraries/generate_gameplay.py --check passed.
* Measured actor_modes._settings with coyoteTicks 7 and glideForwardSpeedMilli
  9200 using time.monotonic in Fledge --interpret on the base and new
  sources. After one warmup, median of nine calls went from 39.128 to
  0.574 ms fixed and 39.622 to 0.576 ms float. This measurement excludes
  tool launch and measures only the actor settings conversion. No full
  application performance claim follows from it.

Configuration.h is ready for its callers. Keep the generated header
while native consumers still use typed settings. At integration regenerate
the clients export with the pinned compiler and run the merged suite.
No common generated library or full application was built here.
