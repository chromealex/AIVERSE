# Shared softlock requests and host adjacency

Base `46793075e0`, implementation `99dc7f6151`. Last shared reading was 31.3% switched and 58.4% written.

## Scope

Compared `engine/playtest/SoftlockCheck.cpp` and `game/headless_softlock.fdg`. The proof itself already belonged to `softlock.fdg`. Both callers now use its verdict names and request validation, including the native error priority for invalid dimensions, zero budget and missing starts. The Fledge owner bounds both unsigned native options to the previous signed 32-bit maximum. The standalone host now rejects a zero proof budget explicitly.

The host keeps the arbitrary SoftlockMap callback and the C++ model and result conversions. Each callback supplies its complete row of target and corner triples. Both proof passes consume that row before the next callback. This preserves order, removes the 64-step page copy and allows the C++ vector and the standalone grid scratch to be reused. C++ copies the verdict names once so previously returned const char pointers remain valid. No change to traversal rules, reduction, the displayed JSON or CLI flags.

## Checks and integration

Pinned Fledge `7e23e18aa9` checked `exports/apps.fdg`. A staged interpreter entry ran `softlock_boundary_test.fdg` and `headless_softlock_test.fdg` in fixed and float, each 4/4. This covers the 65-neighbour star, complete result row, unsigned option limits, names and invalid requests, plus the four existing native report hashes, a PNG and stable match state. Initial checks caught a reserved function name and unsupported vector comparison in the test. The final checks passed after renaming the function and comparing elements. The updated `tests/softlock_check_test.cpp` passed clang++ C++20 syntax checking.

The export signature changed and `nemi_fdg_softlock_statuses` is new. Regenerate `nemi_fdg` in the integration tree before compiling the native adapter. Build `nemi_softlock_check_test`, `nemi_softlock_map_test` and `nemi_softlock_demo_test` where available, then run CTest for `softlock_check_test`, `softlock_map_test` and `softlock_demo`. This stage did not generate the shared libraries, link or run the updated C++ adapter or measure native performance.
