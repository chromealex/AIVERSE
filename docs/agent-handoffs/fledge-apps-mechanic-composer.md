# MechanicComposer JSON and ordered patches

Base a02abb8cbf. Registration b9ad959766. Implementation 7f36fe0d1c.
Last integrated progress 31.4% switched, 59.3% written.

## Scope

Compared engine/playtest/MechanicComposer.cpp and .h, including the
contracts used by apps/editor/core/MechanicOps.cpp. The new
engine/fledge/mechanic_composer.fdg provides authoring types and entry
points using mechanic_blocks, mechanic_words and mechanic_plan. Those
owners continue to supply the effects and triggers, systems, components,
expected sign, word matching, validation, defaults and object diff.
Typed plans copy the input and notes before filling defaults and keep
full numeric precision until the public three-place JSON conversion.

The public reader ignores supplied notes, validates every duplicate key
in order and accepts counts 0..1000 before the stricter effect check.
The changes reader takes path rather than the human-readable at. Apply
checks exact member order and numeric spelling at every step and writes
the completed copy back only after success. Undo also uses forward change
order. Reinserted keys append and emptied parent objects remain, as in C++.

## Verification

- Compiled the original tests/fledge/mechanics.cpp with MechanicComposer.cpp,
  Json.cpp, Fixed.cpp and the existing engine archive in fixed and float.
  Each native run reported 35 parts and 4c7e77da18e0291a. The Fledge test
  repeats that matrix of six Russian and English texts, four subject
  choices and every effect with six triggers, four targets and three
  types. It includes failed plans in the hash and checks undo for each
  successful combination.
- The additional native tests/fledge/compare/old_sums/mechanic_composer.cpp
  supplied validation and conflict results for both modes. The count from
  1.999999 is 2 in fixed and 1 in float. A second change expecting 1 at
  a property containing 1.0 fails without publishing the first edit.
- After fixing mixed numeric literals and the repeated struct fixture,
  tests/fledge/modules/mechanic_composer_test.fdg passed 21/21 under the
  pinned interpreter in each mode. The module runner's waiting_tests
  also passed all five discovered mechanic modules including mechanic_gpu.

MechanicComposer.cpp and .h are Ready for their callers. The native
editor, arena demo and C++ trials still call that API. Switch them with
their respective owners before retiring the originals. No generated
refresh, CMake changes, full build or land in this branch.
