# Universal macOS headless and the flat World Processes factory

Implementation 23aff43633.

Base 69119fccd8. The progress script counts 31.4% switched and 58.7% written.
There is no C++ line reduction in this stage. Previously a two-CPU build
selected apps/headless/main.cpp or failed with HEADLESS_ONLY.

## Selection

AUTO accepts exactly arm64 and x86_64 in either order on Apple platforms.
The shared generator keeps rules, extensions and numeric settings on both
calls. Each C file carries its own Fledge replay identity. CMake builds one
executable with the platform codecs, selecting the matching source in each
compiler invocation. Packaging requests two independent generic kits.
For compiler-free selection both pins and the common runtime must verify.
The compiler-double fixture now goes through nemi_headless_kit and Program,
builds the executable and checks the slices with lipo. See the separate
universal-kit and community-universal reports for trust and Gather checks.

The flat Skirmish factory uses the v1 project_modules registration verified in
fledge-world-skirmish-processes. Pin the declaration and implementation and
reject new inputs outside the unrelated demo and authoring files. Recheck
before building even if timestamps are unchanged. Protected content, custom
native factories and live reload still require the native host. Network AUTO
retains its own selection. No C++ file was removed.

## Results

- Pinned 7e23e18aa9, Release HEADLESS_ONLY, portable paths. Actual universal
  binaries in deterministic and float with reversed CPU order. lipo confirmed
  both CPUs and the CLI exercised their replay identities, cross-playback in
  deterministic and cross-build rejection in float. The deterministic binary
  links only libSystem on both CPUs.
- Default script and the CMake AUTO matrix passed. CTest 6 through 24 passed
  in deterministic and 6 through 14 in float. The remaining setup fixtures
  were not part of those CTest ranges. No full desktop build here.
- Reconfigured the deterministic build with explicit world_processes.
  The factory guard ran. Native main with the original C++ factory and
  standalone agreed on ten schemas, saves, rollback and both replay
  directions, 300 ticks, 22 commands, 15 checkpoints, 0c7581cd5b0e33cc.
  Float checked on standalone only for that module.
- Skirmish seed 3, zero workers, arm64, one warmup then 11 alternating
  samples per executable. All checksums matched pre-switch C++ 257968fad3.
  Median simulation and process times in milliseconds follow.

| Mode | Game seconds | C++ sim | Fledge sim | C++ elapsed | Fledge elapsed |
|---|---:|---:|---:|---:|---:|
| deterministic | 12 | 16 | 8 | 36.69 | 18.21 |
| deterministic | 240 | 613 | 227 | 635.32 | 238.54 |
| float | 12 | 16 | 8 | 37.82 | 18.30 |
| float | 240 | 623 | 228 | 643.97 | 240.93 |

The separate flat World Processes fixture at seed 7 measured 6824 vs 236 ms
simulation at 240 seconds against the current mixed native runner. This
comparison includes the cost of the old host calling Fledge. No Intel
performance claim. Next check the remaining explicit native project factories.
