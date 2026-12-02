# Stage 3D.8.4.41

Commit 2b89edbb66a4fe136b1a34dab48d78deb4e3b9a6 adds shared GLSL/MSL lighting evidence resolve from completed refined hit buffers. 32-byte evidence ABI; certified bracket supports binary occlusion, miss supports visibility under the global distance contract, unknown requires fallback. Normal requires refined bracket and normal flag. Bracket does not certify nearest-hit radiance/material lookup. RHI dispatch and actual GI/reflection/AO/contact shadow consumers pending. No builds/tests or main merge.
