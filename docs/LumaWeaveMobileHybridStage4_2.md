# Stage 4.2

9439ca410c3dec2f5c20346ad78c9890bd9453f5 adds bounded round-robin probe update batches and shared MSL/GLSL Fibonacci sphere direction and probe position helpers. Frame/probe hash rotates azimuth only, not full SO(3). Cursor advances on scheduling, not successful GPU completion; retry/commit policy pending. No GPU dispatch, SDF trace connection, atlas or lighting yet. No builds/tests or main merge. Next: GPU ray generation dispatch and irradiance atlas.
