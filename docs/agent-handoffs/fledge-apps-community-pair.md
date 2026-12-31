# Compiler-free universal Gather host

Base 4758bf115a, producer 3a0ecf7abf, selection and tests 8d0a7e66f2.
Last shared progress.py reading was 31.4% switched and 58.9% written.

## Scope

Compared `apps/headless/CommunityLlmHost.cpp` to the standalone
`apps/headless/fledge/community.fdg` entry and its game/community_host,
community_session, community_replay and ai_llm_spool owners. Live and
replay already run on the Fledge path. A compiler-free Darwin universal
distribution fell back to the C++ host even with two valid Gather kits
because Community.cmake rejected any architecture list longer than one.

The explicit `nemi_community_distribution` target uses the existing
headless_kit.py create/verify path with --app community. It produces
`headless-distribution/darwin-<arch>-<mode>-community` per selected CPU.
It is independent of the selected game's installers. Existing directories
are verified without overwriting them.

The distribution path in `apps/headless/fledge/Community.cmake` now
accepts the separate pinned Gather pair alongside an AUTO-selected game
pair. UniversalKit.cmake verifies each manifest for its own application,
CPU, inputs and number mode at configuration and build time. The codec
inventories must match within each pair. Runtime.cmake dispatches to each
program separately for the respective compiler architecture. Explicit
single kits cannot authorize an inferred pair. The OFF, hot reload and
protected content guards and C++ fallback remain. No package or generated
application sources were added to Git.

## Checks

* Configured the headless target fixture with the release compiler
  7e23e18aa9 and both Darwin CPUs. Built the independent distribution
  target twice. The second pass reported verify for both kits.
* `python3 -B tests/tools/fledge_headless_kit.py Kit.test_universal_distribution`
  passed for the existing generic runner, including negative architecture
  and runtime identity cases using the compiler double.
* Ran the provider-free fledge_community_host.py on the original arm64
  deterministic C++ host. It passed.
* Ran tests/tools/fledge_community_pair.py on real deterministic
  game and Gather kits for arm64 and x86_64 with --compile --native.
  The host built independently at parallelism two in a staged source
  fixture without a Fledge checkout. The ABI checks and provider-free
  live and replay suites passed on both slices and against C++ on arm64.
  These include dialogue, strategy, concurrent requests, tick 162,
  expiration, a damaged checkpoint and a damaged final checksum. Replay
  payloads agree across hosts with distinct producer identifiers.
* Median process times for 180-tick replays were 6.81 ms for Fledge
  and 20.28 ms for C++ on arm64. Ten launches per binary in alternating
  order, excluding the first each. Includes startup and replay reads,
  excludes live spool waits. This local comparison does not isolate
  simulation cost.
* OFF, an explicit single kit, missing pins, same-timestamp pin and
  program replacements and substitution of a generic runner under
  the Gather name all took the expected rejection paths. The original
  codec mutation case still had the substituted arm64 pin. f9c6488e2d
  restores that pin and requires successful selection before mutating
  the other runtime. A separate rerun passed with the expected
  different-runtimes refusal for the isolated codec case.

No C++ sources were removed. Float universal kits and provider-backed
inference were not exercised in this stage. Next verify actual float
distribution pairs under the same test before publishing.
