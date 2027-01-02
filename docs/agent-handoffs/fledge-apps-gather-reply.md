# Gather reply delivery through the shared command phase

Plan `024cfbdf79`, implementation `16b43c752e`, following `298dacfda5` on release 6.0.0.

## Reproduction and compatibility

The historical C++ host at `257968fad3` recorded a strategy command with type 0x7ffe. It accepted a replay with only the final choice altered. The simulation dispatches LiveEdit before shared commands, and the relay rejects that reserved type. Preserve both guards. Gather now registers 0x7ffd in the example and Fledge, with the corresponding native source pin updated. The local reader validates the old reply shape and skips those historical no-ops before checking the original checkpoints. It refuses actual edits and mixed command types. This does not translate network history.

## Checks

- All 13 suites passed via `python3 tools/fledge/module_tests.py community_session community_replay community_host community_confirmed community_server project_modules native_registry gather_lab gather_headless gather_story ai_llm_bridge ai_llm_host ai_llm_spool`. Includes WAITING to READY through step, a relay factory admission probe and legacy rejection cases.
- Rebuilt Release arm64 native Gather. The linker warned about reducing common section alignment from 0x8000 to 0x4000. The independent Fledge build and native executable passed `tests/tools/fledge_community_host.py` with the original binary via `--legacy` in deterministic mode. The test publishes a local strategy reply atomically after the tick 162 request. Choice 2 records one command, both readers accept it, and changing only the choice to 1 breaks the tick 180 checkpoint. Both readers also accept the legacy recording with either choice.
- Skill and library catalogs passed validation. The arm64 float Fledge host also passed the file-based strategy and replay tests. No separate native float comparison.
- Median milliseconds including process startup and I/O over 30 arm64 deterministic runs per binary after three warmups in rotating order, repeated after the compiler jobs finished. For 180 ticks of replay with a recorded choice the original C++ host took 19.71, rebuilt mixed native host 55.22 and standalone Fledge 6.68. Live 150 ticks before provider wait took 19.53, 48.87 and 6.68 respectively. The historical host ignores the reply, so use the rebuilt native host as the behavioral comparison. The mixed host remains slower than the historical build.

No model or external provider was used. Full network play, Linux, Windows and the complete engine test suite remain unverified in this stage. Next check actual confirmed relay delivery and peer spoof rejection before relying on the server path. Native fallback and the remaining Lua dependencies still need work.

Measured with `python3 tools/fledge/progress.py` at 31.4% switched and 59.8% written. The compatibility checks add eight net native lines.
