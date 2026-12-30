# Installer change after the AI-only configuration

Implementation 91e096f325.

After merging the AUTO selector changes, the external-project fixture once
reported four GLOB mismatches and correctly rejected a stale binding instead
of automatically rerunning CMake. The AI-only check had just completed on
the same coarse timestamp filesystem. The first run of this suite passed.

Space the new project_native.fdg write from that configuration by 2.1 s,
as for the existing native directory creation and C++ factory change.
Keep the direct --ai, --installer and unbound rejection checks and still
require an automatic rebuild without an intervening explicit configure.
This changes only the test. The actual build still rejects stale bindings
when a same-time change is missed and asks for a reconfigure.

Two isolated full runs of tests/tools/fledge_headless_data.py passed on
7e23e18aa9. Next verify automatic discovery on other generators.
31.3% switched, 58.3% written.
