# Headless projects with nested view sources

Implementation 2e9e38d29e.

Compared Script.cpp scriptFiles and requiredFiles to battle_project.fdg
embed_scripts and _required. Simulation and presentation entries have
separate roles. AUTO can use the existing Fledge headless program when
the only Lua is embedded view text. Walk the same literal require names
under scripts/view, deduplicate cycles and track every local dependency.
Reject missing, unrelated and linked files, additional simulation hooks
and custom native factories. The usual installer and AI checks apply.
No view code executes in this runner.

The new view_inputs case failed before the change. The external project
AUTO suite passed with 7e23e18aa9, including the build-time binding check
with the Pulse installer. Copied voce-speech and added two nested Lua
sources with cyclic dotted and explicit requires. Compared Release arm64
with 257968fad3 via fledge_headless_examples.check. At 15 seconds seed 7
fixed edd0daa6ab829bcc and float 69a7165d589fffa1. Saves and AI files
matched byte for byte and loaded both ways.

Initial 2400 tick sample gave loop 3 to 2.5 ms, p95 1 to 2 us with an
older float runner. Rebuilt float with the current pin. headless_speed.py
12000 ticks, seed 1, one worker, twelve alternating pairs per mode gave
16 to 8 ms median loop and 1 us p95 for both binaries in both modes.
Fixed 880bb87551fe257e, float e8653e9573e6fb43. Individual step times
on this small scene approach timer resolution. No rendering measured.

31.3% switched, 58.3% written. Next cover project simulation Lua that
still needs a compiled binding, separately from these view dependencies.
