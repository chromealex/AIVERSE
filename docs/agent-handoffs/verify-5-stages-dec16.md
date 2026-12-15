# 5.0 combined verification, 2026-12-16

First candidate `df13c022c641866347f1e9164c4ed052d5035eab` on
`codex/verify-5-stages-1216` combines the following branch records with main
`5e16bb0805`. Source paths are listed in the corresponding feature manifests.

- `383ff885af` REEL platform recording, track edits and playback
- `e66f464076` project format migration preview in Studio
- `98b4b001fe` Gaussian scene import
- `90f03708d6` LIQUA lattice solver

Mac `./run-tests.sh --quick --debug-info none --jobs 6 --ctest-jobs 6` with
the external build directory compiled. CTest took 1518.54 seconds. 981 passed,
seven skipped and one failed. See `docs/evidence/combined-5-dec16.json`.
Layers report zero inversions. Twin, skills, ECS debt, numeric and site checks
passed. There is no release or main acceptance from this run.

`tool_playtest` classified all three fake processes as hangs before tick zero
with its three-second limit. A direct retry during the concurrent build also
failed. Once the parallel phase ended, the direct run passed both cases in
3.924 s. On the same build, `ctest -C Debug -R '^tool_playtest$' --repeat
until-fail:3 --no-tests=error` passed three times (5.57, 4.26 and 3.73 s).
The deadline and the crash and hang assertions were unchanged.

Next: combine the later branch handoffs, schedule this timing-sensitive test
apart from simultaneous CTests and repeat the full Mac gate. Run platform CI
on the combined branch. Keep incomplete areas in progress.

## Scheduling and second intake

Stage `6e560886b3ecb8f6f66e63a4612a296b51b7660c` in
`codex/verify-5-stages-1216` adds RUN_SERIAL to the existing CMake registration
of `tool_playtest`. The process time limit, runner, fake fixtures and assertions
are unchanged. CMake configuration passed. CTest JSON showed RUN_SERIAL and
`ctest -C Debug -R '^tool_playtest$' --repeat until-fail:3 --no-tests=error`
passed 3/3 in 3.85, 3.88 and 3.86 seconds.

Combined locally through `c8c33243ada0eb61a7c9a67266933f3b2ce8a19c`:
`c0d4cdf263` Studio, plugins and old names, `172a770210` scan import, proxies,
lighting and Metal, `659626e8e7` LIQUA through APIC, `8db5cf18de` seasonal
cover, `03287e4885` browser verification, `f6dce3c812` file-only video mocap.
Source paths, API, save compatibility and outstanding device checks remain
in their stage handoffs and manifests. The feed was regenerated after merging.
Next: include the audio correction, A05s and XR results, then repeat platform
CI and the complete Mac verification before any readiness decision.
