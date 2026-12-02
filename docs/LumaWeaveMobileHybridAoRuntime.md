# Native AO runtime

ab07f6554f6c6c4c25c19d47f22b06101748d11c owns native batch and AO extraction/generation/conversion/reduction resources, bounded allocation and fence-gated execution. Logical bytes = 96 per receiver + 256 per ray. Caller supplies G-buffer, certified scene, ordering and fence; finish even after failed encoding. Temporal filtering, HDR composition and automatic renderer activation pending. No builds/tests or main merge.
