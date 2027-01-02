# Gather Lab native and standalone compatibility

Implementation 955434b5d2.

Compared the original GatherModule.cpp with the deterministic Fledge
runner. Linked createAiGatherLab as ai_gather_lab version 1 against
the existing native headless object files and libraries. The client
views and server extension are outside this comparison.

All five tests/tools/fledge_headless_gather.py scenarios passed in
two-runner mode. Compared full checksum logs and reports, read the
other program's save from tick 80 and played the other program's
replay in both directions. The original C++ results at seed 29 were

| Scenario | Tick | Checksum | Ore |
| --- | ---: | --- | ---: |
| Contention | 3000 | ca480c20a3c2ab02 | 90 |
| Community | 6001 | b8c50de2da83eae9 | 360 |
| Dialogue | 3000 | 0e6b3378b943d1ae | 360 |
| Strategy | 3000 | 19bec0392c665929 | 360 |
| Both | 3000 | 24e4adb47d29bfa2 | 360 |

The standalone test keeps those final ticks and checksums. The two
optional advice channels run without a provider to exercise timeouts.
AUTO requires deterministic mode and the original project and module
directories. Float and live native reload still use the original host.

All five single-runner cases passed, including save continuation
and replay. The static selection matrix passed. Progress before
integration was 31.3% switched and 57.5% written.

Reconfigured the same generic binary from turn-based to Gather Lab.
All three selected CTests passed, covering AUTO transitions, static
defaults and the new standalone Gather Lab runs. Next compare a live
advice provider separately from deterministic simulation checks.
