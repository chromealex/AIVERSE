# Stage 3D.8.3.15

Commit 985b3f1e6c70c01cd43ce0d18551c9908fe3ee56 adds shared MSL/GLSL radial terrain interval kernel, 48-byte uniform ABI, six contiguous cube-face height grids and canonical dominant-axis projection. Host must validate positive radius/minimum radius/voxel, nonnegative slope/error, counts and 6*w*w index bounds, complete seam coverage and conservative FP32 error. Planet-relative FP32 loses precision at large radii; compensated regional coordinates not implemented. RHI dispatch, terrain pipeline integration and tests pending. No main merge.
