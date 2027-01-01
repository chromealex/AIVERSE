# Isolated end-state comparison

Implementation a1d63ce6a3.

Base 9442630456. Measured 31.3% switched, 56.0% written.
tests/fledge/rules/catalog_check.fdg now accepts a repo root, game name
and seed to compare one run with the existing check.sh baseline. The
opening run again matched all 32 native hashes after the change.

The initial attempt to execute all 96 in one Fledge run was stopped
at about 33 GB RSS without a final report. Running a game per process
isolates the runs but does not bound memory within a long match. In
fixed mode lua_lab seed 1 reached fb4eba5b78b09493 in memory at peak
2832672 KiB. Seeds 2 and 3 stopped at the 3500000 KiB test guard.
Seed 2 exceeded a retry guard of 6000000 KiB. They did not return a
checksum. No conclusion on the other 93 matches. Next compare memory
on the compiled runner and isolate retained allocations inside a tick
before running the long suite. No release binary built during the hold.
