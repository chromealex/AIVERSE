# Stage 3D.8.3.13

Commits 7e1f2e9813af174a5f2e370bad9683e0c50b5724 and 47946270453f3541c5be37539cfbaf11d8cd9b39 add shared MSL/GLSL interval reduction and checked RHI dispatch. Converts upper endpoints to scalar values and charges maximum interval width plus caller error to existing 16-byte metadata ABI. Invalid intervals become negative sentinel. Caller must include interpolation and conservative FP32 rounding allowance, order passes and validate publication. Existing quantizer/publisher not yet wired to terrain pipeline. No compilation/tests or main merge.
