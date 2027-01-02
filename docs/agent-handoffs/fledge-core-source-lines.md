# Fledge whole build, checkout of source and recorded data

2026-12-29, base `a69bfb15fc`, compiler `daf7494932`. `python3 tools/fledge/progress.py` gives 31.2% moved and 55.4% written.

A checkout with `core.autocrlf=true` changed the contents of multiline tables and the inputs read by the C++ comparison fixtures. Git stores LF for all 2,972 regular Fledge sources and all three module recordings at this base. Keep those bytes in the working tree via `.gitattributes`. No recorded answer or algorithm changed.

- Built the pinned compiler with `cargo build --release`, then `fledge fetch --locked` in `engine/fledge` (13 packages). The original `python3 tools/fledge/module_tests.py` run exposed failures with CRLF. It continued while worktree line endings changed, so it is not a clean run of either checkout.
- With LF, `fledge test gameplay_settings.fdg`, `volume_records.fdg` and `game/actor_modes.fdg` passed 9, 9 and 175 tests respectively. The previous actor run had two failures. The same C++ recordings that failed in the first run passed with `python3 tools/fledge/module_tests.py actor_keeper actor_match`.
- `python3 tests/fledge/source_lines.py` checks the checkout and attributes. A full desktop build with physics and cloth and the remaining module checks are in progress. Follow up on native prompt and battle callers of removed functions. No release or main integration.
