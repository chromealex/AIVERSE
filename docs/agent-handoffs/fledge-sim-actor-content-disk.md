# ActorRunner disk packs

Implementation b8a84c6f1c.

Baseline `9f171e50a1`. Last reported migration 31.3% moved and 57.5% written.

`tests/tools/fledge_headless_actor_content.py` reproduces the actor content module test on disk. It stages the same 20 Hz arena with seed 1 three times. The control reads a loose cell. A stored v1 RPAK and a v2 RPAK with a local RPKC each take precedence over a damaged loose cell. The fixture follows the headers, stored entry, FNV-1a hashes, build identity and split table in `engine/pack/Pack.h` and `pack_file.fdg`. The collision manifest uses SHA-256 of the actual cell.

Each run requests the ActorRunner verification at tick one with two continuation ticks, writes a first-tick save and resumes it in a separate process. All runs must finish without a winner at tick 20 with the same checksum. Pass two executables to exchange saves in both directions. Use `--float` for two matching float builds to compare to the loose run in that build.

```sh
python3 tests/tools/fledge_headless_actor_content.py "$RUNNER"
python3 tests/tools/fledge_headless_actor_content.py "$RUNNER" --native "$NATIVE"
```

With temporary files on the build volume, the original fixed C++ CLI from the Strategy reference passed the single-runner command for all six processes. Each checksum was `16446338482562249221`. The rebuilt AUTO Strategy standalone also passed the two-runner check. Both binaries loaded each other’s first-tick saves for loose, stored and split inputs and reached the same tick-20 checksum. Compressed entries and damaged chunks have separate coverage in `tests/fledge/modules/actor_content_test.fdg`.

Registered fledge_headless_actor_content with CTest. The deterministic
arm64 AUTO Strategy fixture passed all six selected tests including this
one, CLI, project staging, default selection, Strategy and Income.
