# Stage 3D.8.4.18

Commits 1fa900f90055eca1e245e12e14582312152613c5 and 21d0b8612b32c3e5b91710e71b3ff051a2c0fa94 add optional signed reservation flag and shared GLSL/MSL decode, trilinear interpolation and safe-step helpers. Caller validates page identity, bounds, all eight samples, interpolation error and Lipschitz certificate. Helpers not yet wired into actual tracer or retention path. No builds/tests or main merge.
