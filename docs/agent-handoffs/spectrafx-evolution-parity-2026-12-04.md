
## Vulkan billboard evolution • 2026-12-04

Head 2214b6b2826486d1764a627c3e9f6dcec30552f9

- docs/agent-handoffs/spectrafx-evolution-parity-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/features/spectrafx-evolution-parity.json
- docs/spectrafx.md
- engine/fx/SpectraFxComputeShaders.h
- engine/fx/SpectraFxExecutionPolicy.h
- engine/fx/SpectraFxGpuEvolution.h

Opt-in Vulkan uses checked storage transfers, storage image slot 0 and checked dispatch. Auto and Metal feature selection stay unchanged. Unsupported feedback or sorted alpha still respects the fallback flag. Next extend shared emission shapes, then compare identical seeds on CPU, Metal and Vulkan.

Tests not run. Combined verification follows the implementation batch at the user's request.

## Shared emission volumes • 2026-12-04

Head 86cc2698fd4e8878b63c1cbf53be1096bfd67190

- docs/features/spectrafx-evolution-parity.json
- docs/spectrafx.md
- engine/fx/FxInternal.h
- engine/fx/FxSpawnBasis.h
- engine/fx/SpectraFxGpuEmitterAsset.h
- engine/fx/SpectraFxGpuSpawnScheduler.h

The hybrid and shared-pool schedulers use the existing FxShape and play-direction basis. Default point emitters consume the original random sequence. Ring, disc and sphere require a positive radius. Next compare positions, movement births, resets and invalid assets, including non-multiple-of-64 dispatch and ground bounce on Vulkan and Metal.

Tests not run. Combined verification follows the implementation batch at the user's request.
