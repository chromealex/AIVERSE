# Income tick verification for offline kits

Base ad5e3064e2, registration 3f161bd070, implementation 8003c11d57.
The previous producer rejected a valid edited Income tick with
"include only the catalog project installers". The same --catalog-project
option now recognizes an unmodified Income v1 factory with its own edited
tick, without --native-dir. Follow the source kit commands in
docs/fledge/apps.md. A trusted producer uses the existing CMake factory
checks and the pinned tools/income_catalog.fdg checker. The consumer
compares the raw Lua digest and verifies the entire kit, checker sources,
project files, map and rules eligibility without running the interpreter.
The digest detects changes and does not authenticate a producer.
Other custom C++ factories and combinations with scripted catalogs remain
outside this binding. No system dynamic loader was moved.

## Verification

The 19 headless kit tests and 4 separate catalog tests passed. The
arm64/x86_64 pair tests use compiler doubles with real CMake configuration.
Changing one slice, a checker, the rules, the native implementation or the
Lua file while preserving timestamps rejected the affected build or
configuration. On macOS arm64, created a real deterministic Release kit
with the prior edited Income project from fledge-apps-income-auto-twin.md.
Removed FLEDGE, FLEDGE_HOME and NEMI_FLEDGE_SOURCE from the consumer
environment and configured NEMI_HEADLESS_ONLY with the explicit kit.
21/21 CTests passed. The kit then correctly failed the source inventory
check after integrating the other engine changes. Recreated it from the
merged sources, built the runner again and repeated 21/21 successfully.

The full desktop Release build passed 32/32 selected CTests and matched
108/108 official match rows from 257968fad3. The four targeted modules
native_code, native_hot, twin_hook_choice and nav_volume_scene passed
module_tests.py. All 70 twin modules together passed 653/653 in each
numeric mode. Compared the 23 hook-choice sources in the new module
test against the native Income executable from fledge-apps-income-copy.md
and both merged Fledge executables. Exit status, decoded JSON and stderr
matched for seed 37 and two ticks, including intentional rejections.

For the 11,000 tick twin check from the previous handoff, median whole
process times over eight alternating pairs were 68.367 ms native and
41.748 ms offline. The first-tick mismatch took 16.183 and 5.254 ms.
For normal simulation headless_speed.py --seconds 550 --repeats 8
reported 17 ms C++ and 8 ms on each Fledge runner, matching checkpoint
logs and checksum e76bcf28977906a9.

Progress 31.4% switched, 59.2% written. VolumeNavigation.h and
StaticMeshScene.h added 181 ready lines. No files in engine/nav remain
on the --left list, but existing C++ callers still include those headers.
Next extend the shared Income checker to supported helper declarations
and compare the remaining NativeLua load-time cases.
