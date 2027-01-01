# Use an explicit port of project rules in headless AUTO
Apps, claude/project-thread-85kgdi.
Implementation afaf6a1768.


Compared the script entry sequence in Script.cpp and battle_project
with the staging code and the standalone binding verifier. Only use
the explicitly supplied Fledge rules module for a data project with
direct rule entries, all present under scripts, and no new entries in
included documents or maps. Additional inputs remain explicit. This
selection assumes the supplied registration matches the Lua sources.
It cannot prove the port correct by inspecting file names.

The data selection CTest passed including missing sources, unbound
scripts, additional map entries and reconfiguration. Built the actual
lua_lab project in AUTO mode with tests/fledge/rules/lab_rules.fdg.
Native C++ with Lua and standalone Fledge produced the same log at
200 ticks with 26 commands, ten checkpoints and d26e09df573458e6.
Cross playback, resume, modified library rejection and reordered entry
rejection passed. CTest fledge_headless_binding also passed 1/1.

The earlier AI-only AUTO project completed, replayed and resumed all
four Twin Valleys profiles including Bishop, with upgrades and abilities.
This compares against the BwAITests criteria. No native BW executable
was built. Next verify multi-match network clients.
