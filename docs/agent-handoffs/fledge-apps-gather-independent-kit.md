# Independent Gather host selection

Base `cffecf95da`, plan `b193365b96`, implementation `298dacfda5`, release `6.0.0`.

The local Gather authority now registers the same factory as a normal match, retaining the native entry, command 40000, configuration, access declarations and ordering. The ordinary registry still honors project overrides. A verified distribution can supply the Fledge Gather executable even when native project factories keep the ordinary runner on C++. Explicit kit paths, protected builds and opt-outs retain their previous boundaries. Missing or invalid kits still need the native host.

## Checks

- Nine module suites passed via `python3 tools/fledge/module_tests.py community_session community_replay community_host community_confirmed community_server project_modules native_registry gather_lab gather_headless`. The session test compares metadata, systems and state and exercises malformed, duplicate and foreign modules.
- Created and verified four deterministic Darwin kits using the pinned compiler. The dedicated arm64 Gather C output grew from 194057833 to 194060986 bytes. No size saving.
- Original C++ from `257968fad3` and the rebuilt native host passed the existing local host checks. The independent arm64 distribution passed selection, compilation, paired replay, compatibility and corruption checks. Expected rejection diagnostics include manifest and content mismatch.
- On macOS arm64, 11 alternating timed pairs after a warmup, median elapsed milliseconds including launch and I/O. Original C++ versus Fledge for 180 ticks of replay was 20.47 vs 6.74 and for 150 live ticks 20.74 vs 7.00. These cover no inference and no waiting for a provider.
- Universal distribution compilation, paired selection, both ABI checks, replay, incremental validation and fallback passed. The same arm64 measurements with the universal executable were 20.51 vs 7.25 ms for replay and 20.43 vs 7.75 ms live. The AUTO and default CMake fixtures and all 27 headless kit tests passed.

## Open checks

The comparison covers deterministic Darwin. Float and Linux were not rerun here. Do not remove the fallback or widen automatic Linux selection from these measurements. In a separate local strategy probe, both native builds recorded one reply after the request at tick 162. Changing only choice 2 to choice 1 still replayed successfully through tick 180. Gather uses the reserved LiveEdit number. Move new replies to a distinct command, keep old recordings readable without executing old edits, then require a changed choice to invalidate the checkpoint.

Measured with `python3 tools/fledge/progress.py` at 31.4% switched and 59.8% written.
