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
