# December PR integration on macOS

Tested commit `94bd3e0d919ac0d7216eb117b889d17ff75b0c48` contains the separate squashes for #278, #279, #280, #281, #282, #283, #286, #259 and the CI and packaging work from #260 and #262. The source branch histories remain available. Release 3.2.0 is outside this integration.

The merged-tree command `./run-tests.sh --quick --jobs 6 --ctest-jobs 2` compiled the default Mac targets and finished with 586 passed, 6 skipped, 0 failures (592 CTest entries). The receipt is [dec02-main-delivery-mac.json](../evidence/dec02-main-delivery-mac.json). An earlier run at higher CTest concurrency exceeded the physis_mcp wall-clock deadline. The isolated test and this combined run completed.

For #259, Apple Clang compiled all 35 relocated headers independently and all 76 public World headers. Seven focused CTests, the voxel dependency lock, native export and external consumer passed. The owner approved checking the include-path change in WorldProcessesNativeModule.h through migration, consumers and the Mac gate. Historical World Processes GPU and forest measurements were outside this acceptance.

The native viewer event probe exercised Q, M, V, P, T, repeat suppression and walk mode. The voxel CLI rejected grid-only benchmarks, and the standalone library suite passed 30/30. The Chrome IDBFS exercise restored the final write after reload. [GitHub Web CI](https://github.com/chromealex/AIVERSE/actions/runs/46936304354/job/143658805427) passed with 2622 sampled colours and mean luminance 139. Windows session behavior has source-author coverage as recorded in its individual handoffs. The Mac run supplies no Windows GUI or Linux arm64 driver result.

Skipped CTest entries on this Mac:

- 93 - museum_range_assets (Skipped)
- 366 - material_technique_frame (Skipped)
- 367 - model_triplanar_frame (Skipped)
- 368 - prisma_compositor_metal (Skipped)
- 369 - quake3_bsp_frame (Skipped)
- 370 - lens_metal_frame (Skipped)
