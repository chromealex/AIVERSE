# fledge-engine — stage 42: large numbers from the package

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-noise.md.

- Package `bignum` of Fledge took the place of the code in `strategy/BigNumber.h`: exact numbers, numbers with 18 digits, their
  text for 13 languages. `engine/fledge/BigNumber.h` calls it; the header of the libraries only gives its names to
  `nemi::lib::strategy`.
- `NEMI::strategy`, `NEMI::lib_big_numbers` and what depends on it link `nemi_fledge` now.
- `tests/libraries` as a project of its own includes `platform/cmake/Fledge.cmake`. It did not link before: `mesh-fracture`
  already needed `nemi_fledge` there.
- `Archive` finds `io` by the namespace of a type, so the two functions for these numbers are in `nemi::fledge`.

Two differences: `dividedBy` takes a divisor up to 2147483647 (before 4294967295; the callers use 17), and `approx`, which is
for display, reads the digits exactly instead of multiplying by a power of 10.

Results (Linux container):

- The C++ before and the package on the same input, three runs of 25000 rounds: 1216433 results, none differs. `approx` was not
  compared. `tests/fledge/big_number.cpp` records three digests; the C++ before (GCC and Clang), the package on x64 and in
  WebAssembly give the same.
- Nanoseconds before and now: sum 20 and 182, product 18 and 171, quotient 137 and 182, square root 3643 and 2732, text for
  players 307 and 784, product of 2000 digits 116899 and 108890. About 160 of each call are the bridge from C++.
- CTest in the engine: `fledge_big_number`, `fledge_noise`, `strategy_libraries`, `prestige_layers`, `idle_numbers_mcp` pass.
- `tests/libraries` as a project of its own, 86 tests: with GCC 13, 78 pass and 8 did not build or run. Seven of those stop at
  warnings of GCC 13 in headers that this stage did not change, and pass with Clang. The eighth, `library_glyph`, did not link
  since the stage of the texts, because `Localization.cpp` needs `nemi_fledge`; that is corrected here and it passes.

NOT RUN: the whole suite, `strategy_native.py`, Studio, MSVC, macOS, iOS, Android.

Next: `graphs` for `engine/core/Graphs.h`, `GraphFlow.h`, `GraphAnalysis.h`.
