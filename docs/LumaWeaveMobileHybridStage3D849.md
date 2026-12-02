# Stage 3D.8.4.9

Commit 9ee3e6b821a60ea46560b5b79aacc7ad617360bb adds bounded ordered CPU FP64 to GPU FP32 volume packing, explicit opcode mapping, conservative parameter conversion error and upward float rounding. Host supplies matching regional frame, shader arithmetic and sample coordinate error. No spatial pruning yet: ordered CSG requires operation-aware conservative pruning. Incremental upload, signed quantization, native integration and tests pending. No builds or main merge.
