# Block C3

Commit 7b0070e252c803db16fcb0f000e548f6aa7040dd adds shared Metal/Vulkan GGX ray generation and checked RHI dispatch. Receiver ABI 64 bytes, ray 32 bytes, direction/PDF 16 bytes. Invalid samples emit zero PDF and invalid ray. Host supplies regional receivers, random samples, conservative bias and synchronization. BRDF resolve, nearest-hit geometry attribution and native renderer integration pending. No builds/tests or main merge.
