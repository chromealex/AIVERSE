# Unsigned HotReload revisions

Base `6d5948df1b`, implementation `bbe5fcf1f5`. Latest integrated progress.py reading was 31.4% switched and 58.6% written.

## Scope and consumers

`libraries/include/nemilib/runtime/HotReload.h` forwards to `engine/core/HotReload.h`. Both are now covered by `engine/fledge/staged_value.fdg`. The library wrapper is listed in docs/fledge/sim.md. Core was already listed in docs/fledge/core.md. No source was removed.

Revision and the observer argument now use u64. The last increment reaches UINT64_MAX, where publication fails without losing the candidate. A parser-taking stage_input discards the old candidate before parse. Both entry points replace a nested candidate on success and clear it after failure. Scalar live and waiting fields and a pending flag avoid allocating and pushing one-element arrays. Cancel restores the waiting slot to the live value to release an abandoned reference.

Audited Fledge callers in game/library_toolkit.fdg and tests/fledge/modules/library_toolkit_test.fdg. They use literal revisions and the original parsed-value stage API. Neither reads storage directly. External callers accessing the old arrays or passing a signed long must use current(), pending and u64 revisions. The C++ consumer ToolkitConsumer.cpp and runtime_tests.cpp use ordinary low revisions. LivePatchSettingsAdapter.h and livepatch_session.cpp use the original C++ owner. The adapter reserves two increments for publish and rollback. This change leaves that separate policy untouched.

## Differential tests

* Fledge 7e23e18aa9 via stage_sources ran tests/fledge/modules/staged_value_test.fdg and library_toolkit_test.fdg in deterministic and float modes. In each mode 9/9 passed plus the original inline staged_value test 1/1. The first parser test needed a named helper because an assertion inside the short lambda failed to parse.
* A temporary Clang C++20 probe included the unmodified library header. Only the probe used -fno-access-control to seed revision_ and observe pending_. It confirmed nested callback ordering and the test digest -8699237718458375298. Start at 0, 2^63 minus 2, 2^63, UINT64_MAX minus 2 and UINT64_MAX. Enumerate every five-step sequence of seven operations in base seven, least significant digit first. Operations stage -1 (parse failure), 10 (validation failure) or 2 plus step, cancel, commit unsafe, commit with revision XOR 1 or commit safely. Feed FNV-1a each result, current value, revision and pending value or zero, each as eight little-endian bytes. Both Fledge modes matched all 84,035 sequences by digest.

## Cost

Temporary isolated microbenchmarks on the designated volume used seven rounds of 200,000 updates with initial value 1, input j modulo 13, validation below 10, safe when j modulo 17 is nonzero and the observed revision. Add current, revision and commit result each iteration. Every run returned 14481118527. Medians in milliseconds were 2.173 to 1.324 under Fledge run and 0.396 to 0.246 under Fledge build --release versus the base. An early array version and a generic optional field were slower under run and were discarded. Standalone Clang -O3 took 0.214 ms. Combining C++ timing with the differential harness gave 0.356 ms and changed to 0.214 ms with extra callback probes. Prefer the isolated comparison and avoid extrapolating these timings to a match.

The toolkit revision-range follow-up is closed. Parent integration should run the shared suite and refresh progress. No integrated application or native livepatch suite was built here.
