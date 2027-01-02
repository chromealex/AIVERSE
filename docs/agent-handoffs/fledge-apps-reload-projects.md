# Fledge project installers alongside the client loader

Base 0192b53aef. Plan 92b063d192. Implementation 3f5867a5d2. Target 6.0.0. Progress 31.4% switched, 59.8% written.

The desktop loader belongs to the client. The old headless entry never loads its dynamic libraries. Directory.cmake and Build.cmake look for local or exported CMake registries. A verified project with only Fledge installers or local interpreter modules can use standalone headless in this configuration. Keep the existing data check and watch both CMake registry paths even when timestamps are reused. Unknown factories, plugins and missing client loaders remain ineligible. Explicit directories still require a local installer or AI module.

## Checks

- Same two-module project and selector cache with client loader enabled changed from OFF to ON. fledge_project_twins.py passed including implicit and explicit local paths in fixed and float, invalid script bytes with preserved timestamps, adding and removing a CMake registry, both plugin flags and absent loader. fledge_headless_auto.cmake passed including previous reload and factory checks.
- Built nemi_headless from the full Mac arm64 desktop configuration in deterministic Release with native hot reload, portable paths and explicit local registry. Both build guards passed. The client link recipe retains nemi_native_hot and native game dependencies. The headless link uses the generated C program and libnemi_script without Lua or the native game. Client not rebuilt.
- Same 257968fad3 Pulse and Relay C++ fixture as fledge-apps-project-installers.md. Seed 5, one worker, 1200 ticks, 40 rotating measured launches after warm-up including save. C++ 17.53 ms, compiled 8.94 ms, interpreted 9.91 ms. Native and compiled saves matched byte for byte at 4170 bytes and 70c8bdb0db7def9d. Interpreted save retained both edits at 66ac49d0ce7b183c. Both counters checked on every run. --require-twins reported both modules and no divergence.

The Wizard slowdown in mixed GameCore is a separate issue. The session still serializes the whole match at native boundaries. Next remove repeated pool copies during match restore and compare with MatchCrossing.cpp takeRows. No mixed-session speedup claimed.
