# Block B9

98dedb384832e79879f7834c4a6ebac3c4334ca8 adds shared GLSL/MSL radiance feedback and checked four-buffer RHI dispatch. Converts independently resolved surface or known-visible environment radiance into 48-byte probe updates; rejects unknown/conflicting visibility and cache-only fallback. Host supplies matching per-ray revision/frame identities, contiguous probe ranges, synchronization and actual surface radiance. Multi-bounce transport, GPU ray generation and native frame integration pending. No builds/tests or main merge.
