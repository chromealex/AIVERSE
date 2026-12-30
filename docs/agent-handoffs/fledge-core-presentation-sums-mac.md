# Presentation adapter sums on macOS arm64

Base `12c3713755`, implementation `a163d2e14e`, plan `docs/fledge/core.md` and manifest `docs/features/fledge-engine.json`. Last shared progress reading was 31.3% switched and 58.3% written.

## Scope of the comparison

The seven failing invocations in [compiler integration](fledge-core-compiler-build-mac.md) inherited three checks of exact bits. The failures reproduced with `7e23e18aa9`. Each now compares against one exact sum from the native adapter for macOS arm64. Other targets keep their original values. No runtime, seed, random input, amount of data hashed, or number of cases changed.

The surviving C++ source files are the same as the following predecessors. They already call shared numerical kernels, linked here from the build. These checks cover what the adapters do with those kernels.

| Before | Scope | Native arm64 and Fledge | Native x86_64 on macOS |
| --- | --- | ---: | ---: |
| `895efa9cf4` | Baker.cpp, 12 scenes with light_bake | 9817177140396811421 | 9817177140396811421 |
| `4c99e9b998` | PoseSolver.h and FingerSolver.h, 42 rigs and clips with capture_pose | 14915220186235164867 | 432331922231798189 |
| `1196bb2b5e` | RoadView.cpp, 24 maps, uploads, props, decks, material counts and 4,800 height samples with the shared road kernels | 13682045470441107284 | 12284635922580710960 |

Compared the rolling native and Fledge checkpoints for all 12 scenes and all 24 road maps. The x86_64 road reference first differed on map 3. Capture differed between the two native architectures too. For the baker, nm showed the paired single-precision sine and cosine call. In an isolated arm64 control executable, replacing only that call with separate sinf and cosf calls compiled with -fno-builtin-sinf -fno-builtin-cosf gave **5108410135199155285**, exactly the original reference. The road sum did not change under that control. Do not extrapolate the arm64 sums to other targets.

## Reproduction and remaining numerical differences

With macOS arm64 libraries nemi_engine, nemi_apple and nemi_fledge available, run

```sh
python3 tests/fledge/compare/old_sums/presentation.py "$BUILD_DIR" --require-original
```

The script compiles the live adapters and retrieves the earlier numerical owners through Git. It uses C++20 with -O1 -ffp-contract=off -fno-fast-math. It needs the source history and a writable build directory. This stricter check **exits 1** because the earlier numerical kernels differ. Without the flag it checks the adapters, still printing the observed differences.

- Before `818bca24e8` the baker finished at 2461239767156945073. The first changed checkpoint was scene 5. Seven of the 384 probe coefficients there differed. In a separate Fledge experiment, starting with direct sunlight and accumulating each lamp in sequence, as in SceneRT::direct, restored all native checkpoints. The current light_bake adds the sum of the lamps to the sun.
- Before `0fe8bac7bb` the pose and finger solvers finished at 17530150615020732041. The first frame already differed in the finger rotations beginning at node 22. In a separate Fledge experiment, using model_draft.between for the direct division of interpolation weights, and forming the finger swing from once-normalized directions with the old small-cross-product fallback, restored this aggregate. The current capture_pose passes normalized vectors to pose.turn_between which normalizes again.

Neither numerical experiment changed production kernels. Next verify those changes across platforms, including the GPU twins and the earlier Linux references, before moving the shared arithmetic. No full kernel equivalence claimed here.

For roads, build `tests/fledge/compare/old_sums/road_view.cpp` with C++20 and the same floating flags. Link the libraries used by nemi_fledge_road_view_tests. The fixture includes RoadView.cpp and uses the recorder. Set V=1 for per-map checkpoints. The existing complete build was x86_64. For arm64 I rebuilt the missing native view, model and rendering dependencies on the build volume, using the existing arm64 roads and engine libraries. The first compile missed the stb_image include. Adding third_party/stb resolved it.

## Pinned module results

Ran `fledge test NAME.fdg` in engine/fledge, matching module_tests.py's discovered non-game invocation. All seven passed. Counts include repeated imported tests.

| Module | Passed |
| --- | ---: |
| bake | 22 |
| bake_gpu | 42 |
| bake_scene | 51 |
| bake_store | 23 |
| capture_rig | 28 |
| capture_gpu | 35 |
| road_view | 62 |

Total 263/263. No full module gate, Linux rerun, hardware GPU test or whole-engine rebuild in this stage.
