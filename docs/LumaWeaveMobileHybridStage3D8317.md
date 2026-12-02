# Stage 3D.8.3.17

Commit 0edd7d746c17992574b23add0933e529616283ed adds shared MSL/GLSL compensated regional planet kernel, 160-byte ABI, face-local height grid and checked RHI dispatch. Requires consistent orthonormal basis, radial anchor, certified complete coverage and conservative FP32 errors including UV precision. Out-of-grid samples remain unknown. Actual tile streaming, atlas pipeline owner integration, native TerraWeave producer and shader/hardware tests pending. No main merge.
