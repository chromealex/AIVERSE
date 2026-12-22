# fxBisect did not compile when called (2026-12-22)

Branch `feature/fix_fxbisect`, base `773b14710f`, code commit `a2167a07dc`.

**Problem.** `fxBisect` in `engine/core/FixedNumerical.h` passed the `std::optional<Real>` of the callback to `q16`,
which takes a `Real`. It is a template, so the error appeared only for a caller, and there was none.

**Change.** Three places read the value inside the optional; each is reached only after the check for an empty one.
The other functions of the header had no such error. API and formats are unchanged.

**Tests.** `tests/numeric_mode_test.cpp` now calls every function of the header. With the old header it does not compile.
On an arm64 Mac, Release, `ctest -R '^numeric_mode'`: `numeric_mode`, `numeric_mode_float` and `numeric_mode_debt`
passed, 3 of 3.

**Integration.** The owner chose `main` (22 December). The squash is made on `41ca957b78`; Mac quick runs on that exact
tree before the merge, and the result is recorded below.

**NOT RUN.** Windows and Linux.
