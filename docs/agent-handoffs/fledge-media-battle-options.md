# Battle load configuration in Fledge

2026-12-29. Base `d23a082ca8`, compiler `daf7494932`. The branch measurement from `python3 tools/fledge/progress.py` was 31.2% moved and 55.4% written. The old command line still exists.

`engine/fledge/battle_options.fdg` owns the load runner's `Config`. `usual()` uses the defaults from `apps/battle/BattleLoad.h` (four matches of twenty seconds). `load(args)` takes the arguments after the subcommand. It applies the CLI defaults of eight matches of thirty seconds, reads the first value for each flag and uses `net_air.link` for the named profile. An unknown profile returns the original error. The decimal prefix reader comes from `battle_control`. The returned project, map and rules patch are inputs to the project loader. Without a project the latter two stay empty.

## Checks

- Extracted the value and flag lookups and configuration assignments from `apps/battle/main.cpp`, stopping before any file access or battle startup. Used the pre-port `linkPreset` from `f3c840ea60^:engine/net/SimNet.cpp` in the same standalone C++ test. For 4,096 argument lists the digest was `10056895175539244032`. The cases cover all profiles, three invalid names, numeric prefixes, signs, empty arguments, duplicate flags, RTT rounding, project selection and suspend/rebind flags.
- `tests/fledge/modules/battle_options_test.fdg` reproduces that digest and checks the defaults, individual fields and error text. Ran `fledge test battle_options_test.fdg` and `fledge test --feature float battle_options_test.fdg` with the imported modules beside it. Both passed 15/15 including imports. `fledge check battle_options.fdg` and formatting checks passed.
- The parser retains the original low 32 bits for counts. The load runner uses signed array indices, so a count above the signed limit is unsuitable for execution. The comparison only parses such inputs. No network, match or project was started. No full build or full module suite in this stage.

## Next

Land this before the virtual-clock runner that imports `battle_options.Config`. When the executable switches, pass its project-scoped reader, map name, empty inline map and rules patch to `game/battle_project.load`, or choose the duel when the project is empty. The other subcommands in `apps/battle/main.cpp` still belong to their callers.
