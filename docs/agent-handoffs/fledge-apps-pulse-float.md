# Pulse v1 and v2 float AUTO
Apps, claude/project-thread-85kgdi.
Implementation 7aa204a9af.


Compared each tests/livepatch/generated PulseModule.cpp registration with
the standalone installer on x86_64 via tests/tools/fledge_headless_pulse.py
--float. Switched v1 to v2 in the same standalone build directory. Seed 7
matched C++ for 300 ticks, efd84cfa247a8d6e and 55f9dd18605570d7 respectively,
including save continuation and replay compatibility checks. AUTO and Pulse
CTest passed 2/2 on v2. Native hot reload still selects C++. Next cover
standalone installers outside the fixture.
