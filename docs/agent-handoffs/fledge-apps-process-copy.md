# Ordinary world_processes copies in standalone headless

Base 7e61aefff2, implementation a863b79a50. Shared progress.py
measurement was 31.4% switched and 59.3% written.

## Scope and comparison

The README in examples/native/world_processes specifies CMakeLists.txt
and WorldProcessesModule.cpp. The declaration registers world_processes
version 1 via createWorldProcessesModule. Its default factory supplies no
planetary physics host. The same ID in game/project_modules.fdg calls
process_module.install with no host and rejects planetForestPhysics.
See [Skirmish checks](fledge-world-skirmish-processes.md) for the earlier
runtime comparisons with this C++ factory.

Default.cmake now shares the existing Skirmish pin with this exact pair
of files in a project native directory. Recomputed the pin independently
from sorted names and SHA-256 values after CRLF normalization. The
existing data check requires one matching registration across fragments.
The source guard rechecks the full directory at build time. Selection of
the original example, including its exclusion list, stays unchanged.
The planetary copy uses the same ID with different sources and remains
outside this selection. Merged CMake declarations are also out of scope.

## Checks

Ran python3 -B tests/tools/fledge_headless_installer_copies.py "$PIN"
on the designated volume. All three projects passed with automatic and
explicit native paths in deterministic and float modes, including the
generic binding key and the factory and data targets. Checked edits to
the CMake file, implementation and included module ID preserving mtimes,
missing or linked source, extra AI or C++, whole example and planet-demo
copies, hot reload and explicit OFF. The fixture warned about unused
hot reload options on OFF configurations. JSON validation and diff
checks passed.

No binaries or kits built. Next run the combined fledge_headless_copies.py
suite on integration and repeat the existing Skirmish runtime comparison
on a renamed project when storage permits.
