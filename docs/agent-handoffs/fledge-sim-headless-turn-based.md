# Ninth RTS example in the native and Fledge headless comparison

Implementation 955434b5d2.

Based on `4b164a00dc` on `codex/nemi-dec29-port`. Last reported progress 31.3% moved and 57.5% written.

`examples/genres/rts/turn-based` uses the ordinary game module with the built-in turn rules. Movement lasts three seconds, each turn allows one attack and the time limit is eight seconds. No ninth GameRules.cpp or project registration is required. `tests/tools/fledge_headless_modules.py` now checks this case alongside the eight projects with native rules.

Compared the existing deterministic `$BUILD_ROOT/genres-native/nemi_headless` and `$BUILD_ROOT/headless-genres/nemi_headless` with seed 1 and a 120-second limit. Both produced identical checkpoint logs (346 bytes), simulation saves (6,746 bytes) and AI sidecars (4,508 bytes). The five-second save checksum was `773fd9775f77fe71`. Both cross-loads continued to tick 200 with `95c2b31647c844c5`. Player won at tick 301 with checksum `de455289fdc70fe3`, seven commands per seat, two deaths and eight attacks. The test stores the native log digest and the two checkpoint expectations. It also checks both seat summaries and the exact save and sidecar bytes when a second runner is supplied.

The AUTO selector requires the exact repository directory in deterministic mode, no native override and no local native directory. A newly added native project needs a fresh review. The CMake reconfiguration check also changes to a foreign module and back.

Rebuilt the deterministic AUTO configuration after excluding transient test sources. All 10 CTests passed. All nine projects passed the two-runner comparison with the native executable. Next verify float on the same architecture before extending the selection.
