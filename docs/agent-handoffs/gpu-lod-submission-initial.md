# GPU LOD submission optimization

Base 4607f8812. Reuse uniform state across compatible rigid LOD submissions. Keep separate indirect masks, Hi-Z fallback, Metal and Vulkan chain selection, and compare actual film pixels and wall time on the existing four-level scene. Measurements pending.
