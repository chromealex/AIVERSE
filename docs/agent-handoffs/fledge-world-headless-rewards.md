# Headless progression and raid receipts

Implementation 570cff4bf8.

Started at 64d8f61b0e. The standalone generic headless runner and native headless were already built. No host code changed.

tests/tools/fledge_headless_rewards.py reads kProgRules from tests/tests_progression.inc and kRaidRules from tests/UnitTestsRaid.h. It reproduces the two-mob pickup and point-opening layouts with headless bots. The native unit harness makes its own command choices. Here the bot chooses a recruit as soon as the offer opens. A one-second raid checks provisional receipts, ordered seats and a change of match and operation ids with a second seed.

Run on the build volume with the template package directory used by CMake.

```sh
python3 tests/tools/fledge_headless_rewards.py "$BUILD_ROOT/mac/nemi_headless" "$BUILD_ROOT/headless-cli/workers" --templates "$NEMI_TEMPLATES_DIR"
```

Omit --templates to use only repository fixtures. The comparison includes every checksum checkpoint, complete receipt strings, progression lines, result, players and events. It excludes wall-clock timing. It checks final rewards and objectives against the assertions in tests/tests_raid.inc.

## Script boundary

Both original installed projects require project-specific rule bindings. The generic workers executable rejected them with "headless: the project needs compiled rule scripts". The test creates temporary copies of the templates and removes the script lists and two callback names for both runners. The initial attempt removed only simulation script lists, which left an unresolved view script and a native missing-function diagnostic. The regression requires clean stderr.

With the original Lua enabled, native Salvage gave one additional medkit in secured and reward, increasing value from 90 to 100. The on_robot_freed callback grants it in scripts/raid.lua. The match id, objective progress and extraction time stayed the same. The native checksum was 73efa13495e8ab1c. Native Perk Arena with Lua reported the same selections, recruits and kills with checksum d3bf3f4545db5b5f. Its script maintains a counter for burning hits and vetoes certain cards.

Next port these callbacks into project-specific rule bindings and compare the unmodified packages, including the medkit and script state. These checks cover gameplay and receipt formatting with no script bindings.

## Deterministic results

All six comparisons passed. The progression fixture produced level 1, one recruit, two kills and one remaining XP. Perk Arena produced level 5, 19 kills, three perks and two recruits.

| Scenario | Seed | Final checksum |
| --- | ---: | --- |
| Progression | 5 | fab0ed8e8bb2aa91 |
| Raid interim | 3 | 2bfac97d42df19c9 |
| Raid interim | 4 | 2deec7c1388f427a |
| Perk Arena | 5 | b83fdd496eb265b6 |
| Salvage | 3 | 051d5c1a7340201d |
| Crossfire | 2 | eaa88c2e630c80d0 |

Feature manifest validation and git diff --check passed. python3 tools/fledge/progress.py reported 31.3% migrated and 55.4% written before integration.
