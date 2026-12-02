# Stage 3D.6.8

Commit 472637401f4b41453e183fa63b86304bc5b7060c adds Metal/Vulkan automatic quantization consuming GPU reduction metadata, invalid-count and sample-count checks, per-word packing and invalid sentinel. Checked dispatch validates declared extents and nonaliasing. No CPU readback needed for scale selection. Caller must order passes, retain buffers, account arithmetic error and reject invalid sentinels. Direct page publication and automatic orchestration remain pending. No builds/tests or main merge.
