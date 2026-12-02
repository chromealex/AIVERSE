# Stage 4.2B

e43c626058352eca228c825ee42a7c99e0bd2b73 adds Metal/GLSL DDGI ray generation kernels, 48-byte uniform ABI, checked dispatch and 32-byte SDF ray output ABI. Uses grid-local float origin and spacing; caller must bound grid extents for precision and match SDF grid. Probe offsets currently zero. No SDF trace invocation, atlas, radiance shading or native activation yet. No builds/tests or main merge. Next: connect SDF trace and irradiance atlas.
