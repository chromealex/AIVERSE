# Stage 3D.8.3.11

Commit 68b2f07535afcb2ea0eb34f7c9c2f59b736c2cd6 adds 64-byte parameter ABI and shared GLSL/MSL heightfield interval shader. Output float2 lower/upper, negative sentinel outside coverage. Host must validate sample counts, buffer sizes, index overflow, finite nonnegative error, conservative slope and numeric bounds. No dispatch wrapper, shader compilation, interval quantization, planetary kernel or native TerraWeave call site yet. No tests or main merge.
