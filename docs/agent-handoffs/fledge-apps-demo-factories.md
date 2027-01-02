# Standalone demo factories
Apps, claude/project-thread-85kgdi.
Implementation 72bcdd6353.


AUTO selects deterministic campaign-encounter, fog-memory, order-upgrade,
selection-targeting and mechanics520 when the original native directory
matches and no replacement project_native.fdg or project_ai.fdg is present.
The existing project_modules registry installs the Fledge systems. No
additional engine registry was introduced.

For the comparison, compiled EncounterRules.cpp, FogTour.cpp,
CourtyardRules.cpp, SelectionRules.cpp and Workshop.cpp with the flags
from the macOS x86_64 native headless target. Linked a test registrar
with each ID, version and factory from its CMakeLists and the target's
original objects and libraries. This tests each project through the
combined registry, not five separate native build configurations.

tests/tools/fledge_headless_demos.py compares six maps including both fog
maps. With seed 7 the two runners reached matching digests after 4 and
30 seconds. The committed test uses 30 seconds. Saves and AI sidecars
at second 2 were byte-identical and each runner continued from the
other's files. A separate 30-second pass requested eight restore ticks
at second 10. The arm64 AUTO build for mechanics520 passed all 14
headless CTests including the demo test and cache switches.
Float, custom project replacements and graphical hosts remain separate.
