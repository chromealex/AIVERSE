# Stage 4.3

11311d99b620ea4143fdb35765a4de2fce987433 adds checked square-ish RGBA16F atlas planning, per-probe tile addressing with one-texel borders, shared MSL/GLSL octahedral direction encode/decode. Logical budget includes padded tiles but not RHI overhead. Square-ish layout is not optimal for all budgets. Borders reserved but not populated. No GPU allocation, irradiance integration, temporal blend or sampling dispatch yet. No builds/tests or main merge. Next: cosine-weighted irradiance integration kernel.
