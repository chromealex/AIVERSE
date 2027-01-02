# Standard progression and raid scripts

Implementation f25e46739b.

Baseline 92d699c257 plus the companion game/template_rules.fdg and headless_rules.fdg changes. The first comparison is recorded in [headless rewards](fledge-world-headless-rewards.md).

The new --standard switch of tests/tools/fledge_headless_rewards.py runs both executables against the same installed packages with the original simulation scripts and view script files. A temporary directory holds project links, checkpoint logs and saves. The normal script-free comparison remains available without the switch.

```sh
python3 tests/tools/fledge_headless_rewards.py "$BUILD_ROOT/mac/nemi_headless" "$BUILD_ROOT/headless-cli/standard" --templates "$NEMI_TEMPLATES_DIR" --standard
```

All six deterministic comparisons passed. The two native test fixtures still agreed, including the second raid seed. The three installed maps produced identical result, player and event lines, receipts, progression and checkpoint logs. Each native save at second 32 matched the Fledge save byte for byte, including the separate .ai file.

| Original project and map | Seed | Final checksum |
| --- | ---: | --- |
| Perk Arena | 5 | d3bf3f4545db5b5f |
| Extraction Salvage | 3 | 73efa13495e8ab1c |
| Extraction Crossfire | 2 | b84d51c021a9f723 |

Salvage secured and rewarded the robot's medkit, taking value to 100. Perk Arena selected burning_hits. Separate Fledge loads of the native Salvage and Perk Arena saves reached their original final checksums. No changes to the game scripts or command-line implementation were needed in this stage.

python3 tools/fledge/progress.py reported 31.3% migrated and 55.4% written before integration. Next check the other standard bindings against their installed sample games.
