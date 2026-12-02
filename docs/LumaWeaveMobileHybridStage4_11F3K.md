# Stage 4.11F.3K

aaef99a4961061b0da24c4410ae2ed2ee17c9bde adds 80-byte GPU light ABI, GI-eligible registry packing, castsShadows preservation and shared Metal/GLSL candidate helper with range/cone attenuation, closest-axis tube approximation, normal bias and per-ray shadow range. No standalone kernel, dispatch, spatial light culling, directional light packing, shadow tracing or reduction yet. CPU tube model differs (three samples); parity requires alignment. Caller supplies rigid transforms. No builds/tests or main merge.
