# Headless AUTO for four view-only demos

Implementation 03fbd39d26. Progress 31.3% switched, 57.8% written.

## Scope

Compared `engine/game/Script.cpp::scriptFiles` and `embedScripts` with the standalone project loader. Both sides require the listed files to exist. The simulation dispatches the scripts list, while viewScripts belongs to the view host. None of the four demos has a simulation script.

`apps/headless/fledge/Default.cmake` asks the existing data checker to consider the special case under the repository demos directory when no custom rules are requested. `tools/fledge/headless_data.py` accepts exactly the four checked-in directories and their single named scripts/view/*.fdg file. This check also requires the game module, ordinary rules.json view entry, no native directory, no additional script files, and valid inputs across all maps. The guard follows the existing configure dependencies and the build-time nemi_headless_data_check. External projects with the same basename do not get this exception.

## Native comparison

Ran the existing macOS x86_64 native and Fledge headless pairs with seed 7. The deterministic check used 30 seconds, save at 2, verification and loading the other program's save. Game and AI save bytes matched. Float compared periodic checksums and the final row through tick 300, the replay before the build ID, save and AI bytes, per-build playback, foreign-build rejection and both cross-load continuations. The checks use `fledge_headless_examples.check` and `fledge_headless_float_catalog.compare` via the same inputs now listed in `tests/tools/fledge_headless_demos.py`.

| Demo | View file | Fixed checksum | Float checksum |
| --- | --- | --- | --- |
| client-command-controls | controls.fdg | 48f9a7453d00f0c3 | 2bade27303b541de |
| material-techniques | distance.fdg | 81ce1cf95f14254d | c1c2916e507dac41 |
| model-triplanar | gallery.fdg | 246eb082e553135f | 356a20bfcc7034eb |
| voce-speech | speech.fdg | 26d4d6054192410d | 69a7165d589fffa1 |

The float checksums are same-machine observations only. The added fixed cases keep the native references. Single-runner float tests compare continuation on the running machine.

## Selection checks

The initial CMake fixture selected OFF for controls. A first change inspected the lazy rule fragments before reading them, still selecting OFF. After consuming the iterator, the checker reported the manifest, rules, map and one view script for each demo. The isolated view_inputs test passed, including denial of an external copy, a simulation script in the second map, a substituted view and an extra Lua file.

The reused CMake fixture selected standalone controls in deterministic and float modes. The full AUTO matrix was still running when this stage was handed over. No full-matrix pass is claimed here.
