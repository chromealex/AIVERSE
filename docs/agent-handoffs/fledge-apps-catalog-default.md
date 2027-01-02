# Default Fledge headless for tested catalog packages

Implementation 949dcb92db.

Base 29afaf7d30. Measured 31.3% switched and 56.0% written.
Default.cmake now selects a deterministic standalone runner for the
30 official template names with native tick-20 matches. Kept the
skirmish-only choice for float and existing compiler, native module,
architecture and project restrictions. Cached choices remain unchanged.

cmake -P tests/tools/fledge_headless_default.cmake passed the expanded
selection matrix for GNU, Clang and AppleClang. Unknown and nested paths,
external copies and both test fixtures retained the native default.
The underlying opening comparison is in fledge-apps-catalog-opening.md.
No new CMake binary or end-state run yet. Next build the selected target
and check all seeds against tests/checksums/baseline.txt.
