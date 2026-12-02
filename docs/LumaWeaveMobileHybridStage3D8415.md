# Stage 3D.8.4.15

Commit 6d6989eb09a3b64cb13d3e90780e126c59131bc6 adds CPU signed interval reference quantization, automatic upward-rounded FP32 scale, midpoint INT16 encoding in [-32760,32760], reserved 0x8000 unknown, per-brick maximum endpoint reconstruction error and byte budget. Caller supplies conservative arithmetic/interpolation error. Signed codec is distinct from unsigned atlas. GPU Metal/Vulkan reduction/packing, signed page publication and tracing integration pending. No builds/tests or main merge.
