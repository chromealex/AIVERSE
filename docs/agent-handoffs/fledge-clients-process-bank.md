# Planetary NEREID bank plans

Implementation bc9ffd4b9b.

Base `834a7d166b` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.8% written.

Compared `NereidPlanetBankErosion.h`, `PlanetTerrainFootprint.h` and
`GranularPlanetSoilGeometry.h` under `libraries/include/nemilib/world`
with `engine/fledge/game/process_bank.fdg`. Register the v1
`nereid.planet_bank_soil` pool once via `install(r)`. A soil payload
for body ID terra is 66 bytes. It retains the full water entity,
material, erosion policy, signed bedrock and ceiling, root binding,
suspended cubic centimetres, two fractional carries, pending demand
and last completed bank tick. Both reading and writing check bounds.

`body` resolves the owner, cell and live NEREID shell with its original
generation and center. `footprint` returns the four records and affected
cells from `planet_tiles.touched`. `heights` returns min and max corners.
`plan` takes the caller's revision, the completed tick, duration in ms,
time in seconds and wave, slope and shield inputs. The existing
`process_water.shore` query and `shore.erode` produce demand.
`planet_steps` bounds that demand. `planet_tiles.dig` computes the
actual discrete volume on a fresh corner copy per trial. Successful
plans carry the next soil, optional geometry and input revision.
No world or sea mutation occurs during planning. The host must check
the revision and reconcile terrain, water volumes, units and roots
before publishing the result.

Pinned `fledge check` passed. Interpreter filter `process bank` on
`tests/fledge/modules/process_bank_test.fdg` passed 4/4 fixed and
4/4 with `--feature float` (163 filtered per run). Reproduced
`tests/world_processes_gamecore_native_test.cpp::checkPlanetBankErosion`
on the 8 by 8 cube face. The cut released exactly the suspended volume
and filling returned every corner to its original height. One cubic
centimetre was insufficient. A second budget case rejected three and
two quanta before accepting one. Other cases checked stale water, dry
contact, rock, duplicate ticks, archive order and invalid carries.

Native source comparison only. No native build or combined pipeline
run. Next connect the completed-tick transaction and sediment owner,
then compare the native and Fledge receipts, saves and replay.
