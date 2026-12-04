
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
