# GPU LOD and Hi-Z compaction regression

Base a6a406bb36ac041ed4d2fe6294efbda23f680717. On codex/strata-hiz, 8ada642d18a0f0cef7f5a910152ccb9cf890d81c updates tests/render/metal_hiz_scene.mm. Check every logical replay against the number of submitted owners and cap physical submissions by twice that replay count. Check the median per-frame API submission fraction over the actual queued window. Executing one ICB counts once, so a separate readback test is required to validate actual runs.

The old arm64 renderer failed this new check as intended with a fraction of 1.000000. Command was tools/strata/metal-hiz-scene.py $B --out $BUILD_VOLUME/AIVERSE-builds/strata-hiz/lod-negative --mode lod-hiz --segments 32 --rounds 1 --cycles 1 --instancing. The exact error was “LOD and Hi-Z used only sparse submissions” in $BUILD_VOLUME/AIVERSE-builds/strata-hiz/lod-negative.log. Next exercise compacted ranges and row payload on the GPU and rerun this gate on the integrated renderer.

## Profile before compaction

On Apple M3 Ultra, a four-cycle control / GPU / control run with the same settings and baseline benchmark used 17 / 6926 / 17 submissions (3463 logical retests) and zero pixel differences. Median CPU encode was 0.932 / 1.482 / 0.933 ms, isolated GPU 1.850 / 1.230 / 1.505 ms, and wall per frame 1.739 / 1.601 / 1.399 ms. The profile reports 597168 command upload bytes at median. The log is $BUILD_VOLUME/AIVERSE-builds/strata-hiz/lod-profile.log.

A separate ten-cycle run under macOS sample at 1 ms, saved to $BUILD_VOLUME/AIVERSE-builds/strata-hiz/lod-profile/allcpu.txt, attributed 335 early and 303 replay samples to submitGpuLodRun. Of these, 420 reached Metal drawIndirectSlots. A further 124 samples reached uploadSharedStorage during record preparation, including 70 allocating via newBufferWithBytes. Prioritize ordered ICB compression, then coalesce dirty ranges and reuse fence-protected staging pages. Sampling is separate from frame timing.

## GPU readback

Commit 96f42749bbfcd43f1eb520e4b46b852ef429ffbf extends tests/render/metal_two_pass_hiz.mm. Built with clang++ -std=c++20 -arch arm64 -I. -I$BUILD_VOLUME/aiverse-worktrees/strata-gpu-fades -fobjc-arc tests/render/metal_two_pass_hiz.mm engine/gfx/metal/GfxMetal.mm -framework Metal -framework QuartzCore -framework Foundation. The second include root supplies the matching draft GpuLodRuns.h and MetalOrderedRuns.h from the LOD worktree pending integration. The initial oracle mistakenly defaulted empty Args.instanceCount to one. Correcting it to zero made the MTL_DEBUG_LAYER=1 run pass on Apple M3 Ultra.

The GPU produced 33 visible instances in 22 nonempty early commands. It produced either zero visible late instances or 67 in 30 commands after disocclusion or failed depth refresh. Readback after idle matched the payload of every visible row and the exact base vertex, index ranges, instance counts, first instance and active slot order over two full workgroups and a ten-row tail. Unused sparse records and disabled owners are excluded. Next rerun on the integrated tree with the matching LOD header.

## Next performance stage

Reuse Metal staging memory across completed frames for ordered shared-storage uploads. Keep fixed memory bounds, a single-use overflow fallback and the existing checked upload budget. Validate independent writes with multiple frames in flight, including checked and unchecked upload callers.

## Frame-fenced Metal storage uploads

Code d9116e52a75c16941a7859d972815abc6a7461b2 in engine/gfx/metal/GfxMetal.mm and tests/render/metal_two_pass_hiz.mm. The fixture now builds entirely from this checkout, including the helper from 1cf44718d and optional interface from f78974bed. The clean-tree validation command and log are in docs/evidence/strata-metal-ordered-lod-readback.json and docs/evidence/strata-metal-ordered-lod-readback.log.txt. Metal API validation passed on Apple M3 Ultra. The test queued seven frames before waiting, wrote seven 192 KiB chunks per frame through both upload APIs, patched four bytes, copied the results, and compared all 9,633,792 bytes after completion. It covers frame wrapping, independent snapshots, page overflow, and the existing transfer-budget rejection. Every compacted row test passed again.

The page is 1280 KiB per in-flight slot and only activates on an in-frame upload of at least 16 KiB that fits. A slot cannot be reset before its prior submission fence completes. The page is append-only within a frame. Dedicated uploads handle larger transfers, overflow, out-of-frame commands, allocation fallback and busy slots. The resident RHI overhead is bounded at 3.75 MiB per Metal device, separate from renderer-known bytes. The transfer budget still applies to checked uploads.

An isolated comparison alternated the baseline and staging variant three times on the existing 32-segment LOD plus Hi-Z workload with instanced controls. The old benchmark object from a6a406bb3 and its original sparse renderer remained fixed. Only the GfxMetal.mm object was replaced for the staging variant. All 384-frame legs and sixteen captures per leg passed. The B legs reported 6,926 submissions throughout. The CPU p50 pairs in ms were 1.5668 / 1.5017, 1.6363 / 1.5151 and 1.6279 / 1.5455. Median CPU encode fell 6.9% from 1.6279 to 1.5151. CPU p95 medians were 2.3875 / 2.9125, isolated GPU 1.4470 / 1.4502 and wall 1.8069 / 1.8206. There is no demonstrated frame-time win from the page alone. In a separate ten-cycle sample, newBufferWithBytes dropped out of the sample stacks. Local evidence is $BUILD_VOLUME/AIVERSE-builds/strata-hiz/stage-run.log, stage-profile.py and lod-profile/stagedcpu.txt under the same root.

The common arm64 objects were read only. No mesh code was changed. Next exercise the new submission threshold with the integrated ordered ICB renderer, monitor retained memory, and run the merged Mac quick gate. The sparse baseline correctly fails this new threshold.
