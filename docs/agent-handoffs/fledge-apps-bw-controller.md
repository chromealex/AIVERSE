# Register the BW controller for the project host

Implementation 0847ac2ba9.

Compared the update order, once-per-tick guard, delays, reset, pending reservation expiry, script execution and serialization against BwAI.cpp and BwAIModule.cpp. The project binding installs the point statistics policy through the same rules and map loader as the other standalone matches. No registration in generic builds. The host now calls the AI6, Ashley and Bishop decision code directly. Bishop reservations are mutable and copied at an in-memory snapshot. Archive reads rebuild derived scans as the native loader does.

The staged project binding passed pinned check in both modes. The two bw controller interpreter tests passed in fixed and float. One exercised a delayed opening, command execution, a shared snapshot, bot reload and continuation to the same checksum and both seat byte strings. The other contrasted an active Bishop seat with and without a shared snapshot. Also staged the actual binding on the installed Twin Valleys fixture prepared by fledge_headless_bw.py, hard/bishop seed 3. Three ticks and a byte-exact save/load/save on both seats passed in both modes.

No full native match comparison yet. Next build the native and standalone runners separately and run tests/tools/fledge_headless_bw.py. Keep legacy registration for native clients and the comparison. Before integration 31.3% switched, 56.0% written.
