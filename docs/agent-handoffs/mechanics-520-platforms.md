# Mechanics Lab platform verification for 5.2.0

## Plan and delivery record · 2026-12-20

Start from `6693d65b73487f31e2851a8e62374f3304c92dd4` on `codex/aiv520_lab_platforms`.
This stage covers the platform checks in the [5.2 roadmap](../gameplay/mechanics-5.2.md)
for CHRONOS, NEXUS, POLARIS, PALIMPSEST, OATH, RESONANCE, PARALLAX, FORENSICS,
UMBRA, FOLD and GLYPH. The eleven existing manifests retain their open platform status.

The unmodified Fixed test in WebAssembly failed on its first CHRONOS run at
`tests/libraries/mechanics520_lab_tests.cpp:90`. The test expects access auditing on,
while `demos/mechanics520/Runtime.cpp` deliberately skips enabling it under Emscripten.
An external test copy confirmed the diagnosis. Enable auditing from the Emscripten
test after every simulation selection before its first command. Keep the desktop check
independent of test setup. Leave production code, command routing, saved data and exports unchanged.

Rebuild the Lab fixture with the revised source. Run Fixed and Float in WebAssembly,
on the isolated iOS simulator and on the desktop. Include both rollback snapshot modes
only in Fixed. Verify Windows, Linux and Android links separately from execution.
Keep device, rendering and GPU limitations explicit in the handoff.

## Integrated verification plan

Include this audited fixture in the Workshop branch. Execute the revised test on
both hosted runners, and compare the three existing GPU fixtures with their CPU
references through the GLES backend under software Mesa on Linux. Treat exit 77
as missing evidence. Keep real mobile hardware coverage separate.
