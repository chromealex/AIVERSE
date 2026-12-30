# Install parity sources through live data

Implementation 8b614b3701.

Compared engine/livepatch/LuaTwinParity.h with Simulation::applyLiveData
and the owner in Native.cpp. The CLI now submits the actual source to the
registered lua target. An accepted static reset belongs in twinned even
though no diagnostic hook is active. Failed reads of discovered files
match the empty stream seen in the original loader.

With the native Income binary, static matched for 42 ticks. An empty
payload was refused before stepping and a source above 256 KiB reported
payload size. The focused Fledge headless_twins run passed 10/10 fixed
and 10/10 float, including these cases and hook runtime failures.
Progress 31.3% switched and 57.5% written.
