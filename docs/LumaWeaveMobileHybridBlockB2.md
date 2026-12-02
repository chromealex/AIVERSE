# Block B2

0838be1ea7fbb2413d1b41baa02b7570608be1be adds six-lobe directional probe ABI (192 bytes), 48-byte update ABI and shared GLSL/MSL per-probe accumulation kernel using host-binned ranges, capped weights and revision/frame validation. No float atomics. Host initializes storage, validates ranges and settings. Directional sampling, RHI dispatch, visibility-aware interpolation, cascades and native GI integration pending. Not a complete irradiance estimator. No builds/tests or main merge.
