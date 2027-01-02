# Headless actor world content

Implementation e76741cb9e.

Compared `apps/headless/ActorRunner.h`, `engine/platform/ContentReader.cpp`, `engine/pack/Pack.cpp` and the Fledge streaming owners at `f8f4a67fa0`. Last reported migration 31.3% moved and 57.5% written.

The FPS runner gave world jobs the ordinary project reader. Maps and scripts should keep that reader. The original C++ host installs a separate content reader on both the simulation and its continuation check. The existing Fledge world parser already validates paths and the collision loader checks SHA-256. Neither resolves pack entries.

- `game/actor_content.fdg` uses `world_papers.safe_path`, `pack_file`, `hashes` and standard Zstd. It checks the table hash, validates chunk identity, and verifies decoded size and FNV-1a hash. Stored and compressed entries in the main file and in split chunks are supported. Missing names and failure to open an ordinary pack permit loose assets. An existing entry with missing or corrupt bytes fails without a loose retry.
- `apps/headless/fledge/main.fdg` supplies file sizes and range reads. `game/headless_cli.fdg` passes them to the actor branch. The existing callback API wraps in-memory blobs. `game/headless_actor.fdg` shares a reader across the streamed simulation and its verification match. Explicit map overrides, rules, project manifests, scripts, saves and other runner modes keep their previous file routing.
- The standalone reader caps decoded assets and tables at 32 MiB and stored reads at 33 MiB, allowing compression overhead. C++ applies the 32 MiB cap to decoded assets only. The in-memory callback must already have the bytes. This is the ordinary standalone build. Protected packs requiring a key are unsupported and refused. Protected build selection, activation and the full C++ platform reader remain separate.

## Evidence

A temporary project on the build volume contained the exact 20 Hz arena from `tests/fledge/modules/actor_content_test.fdg`, a stored v1 pack with the two bytes `{}` as `cell.json` and a damaged loose cell. The native headless reference from the Strategy stage ran with `--max-seconds 1 --verify-restore-at 0 --verify-restore-ticks 2 --seed 1`. Its winner was 0 and checksum was `16446338482562249221` at tick 20. The fixed Fledge CLI test pins that value and compares the packed run to a clean loose world. The float test compares its own two runs.

Initial Fledge checks caught a closure syntax error and an import alias collision. The staged standalone main then passed `fledge check`.

In the isolated headless stage on the build volume, `fledge test --filter "actor content" actor_content_test.fdg` passed 4/4 fixed and 4/4 with `--feature float`. The previous `fledge test --filter actor headless_actor_test.fdg` passed 10/10 fixed. No Fledge application executable was rebuilt in this stage. Next exercise the real range reader through the rebuilt standalone runner with an on-disk split pack.
