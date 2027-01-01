# Local headless source kit

Base `fc333c8797`. Implementation `70b6afb6ba`. Last reading before integration was 31.3% switched and 58.3% written.

## Local workflow

Use a fresh destination on the build volume and the pinned release compiler in its Fledge checkout. The generic runner has no project-specific installer, AI override or script binding.

```sh
python3 -B tools/fledge/headless_kit.py create "$KIT" --arch arm64 --mode deterministic
python3 -B tools/fledge/headless_kit.py verify "$KIT" --arch arm64 --mode deterministic
```

The two architectures are arm64 and x86_64. The numeric modes are deterministic and float. Creation delegates version checks, locked fetch, replay identity and release C emission to build_battle.py. It copies the four standard codec sources, libdeflate and stb trees and notices from the same checkout. The generated program uses the repository's engine/fledge/gpu.c as in Standalone.cmake. A local path scan and second source comparison precede writing manifest.json. If generation fails, use another fresh destination.

Verification needs Python and the engine checkout. It reconstructs the staged input list, engine version, compiler pin, architecture, mode and sys.platform, then checks the kit file list and SHA-256 digests. Source links within the engine checkout hash their targets. Payload links are rejected. Only use kits produced by a trusted local build. The manifest provides no authentication. No kit or local path is stored in this commit.

## Checks and boundaries

- `python3 -B tests/tools/fledge_headless_kit.py` passed 3/3 on the build volume. The fixture runs the real build_battle.py with a tiny compiler double, checks locked fetch, release and float flags, target architecture and replay identity, then moves the compiler checkout away. Verification rejects stale inputs, changed mode or platform, altered C and codec files, licence edits, missing or linked files. Reusing an existing destination is refused.
- The current checkout supplied 2,146 headless inputs. The pinned checkout supplied 54 files including licences, all accepted by release_assets.py scan-paths.
- No full compiler build or real C emission ran in this worktree. The integration owner will create a native kit and verify it after clearing the compiler environment.
