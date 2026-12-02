# LumaWeave: shared, fence-pinned software AO BVH

Base: b96073e1. This stage connects the existing SDF BVH upload to the software AO PBR path; it does not allocate another triangle/node buffer or claim automatic scene certification.

## Architecture and host API

- `SdfGpuBvhPacket` records the origin used by `SdfBvh::exportGpu`. Composing static/dynamic packets preserves the origin if both know and agree on it; known mismatch and invalid coordinate error reject the composition. Older/manual packets lacking origin remain usable by the original SDF path but cannot be borrowed by managed AO.
- `SdfBvhUpload::contentVersion()` identifies the current successful upload, including refits and recreation. Versions are monotonically increasing for the lifetime of the owner; shutdown does not reset them. A failed partial update invalidates the upload. The CPU mirror copy is prepared before GPU mutation.
- `borrowForSubmission(device, expectedVersion)` borrows the exact existing buffers on the owning device for an active submission. The original SDF upload must already have been published via its markSubmitted protocol, with no pending SDF use at the point of borrowing. AO pinning does not replace that protocol. Acquire AO first if also encoding SDF reads in the same submission.
- `HybridAoSoftwareCertificate` identifies upload version, view token, geometry revision, work limit, complete opaque two-sided coverage and numerical margins. No certificate is inferred from geometry alone. Origin must be representable as a float, within current shader limits. Both bounds padding and distance-error budget must cover packet coordinate error; the host remains responsible for all other error bounds and topology/material certification.
- `LumaHost::configureMobileSharedAoPbr(request, settings, upload, certificate)` forwards to `LumaWeavePostProcess::configureHybridSharedAoPbr`. Call after beginView(token), with a live submission fence. Set settings.softwareOnly to force compute; otherwise hardware remains preferred. Request and certificate must both certify complete coverage. Set certificate.uploadVersion from the exact published upload (do not reuse a certificate after refit), and certificate.geometryRevision from the host's monotonic scene geometry/semantics/frame-of-reference revision. Revision can stay stable over frames for the same geometry; change it whenever geometry, origin or occlusion semantics change.
- A managed scene is tagged with the submission fence at admission; configuration, backend selection, scratch owner and low-level trace dispatch reject stale fences. External raw scene API retains its existing caller-owned lifetime contract.

## Lifetime and failure behavior

The SDF upload owner retains all buffers. It refuses updates and ordinary shutdown while a managed AO fence exceeds both reported and actual completed work. Multiple views may read one immutable version; later borrows extend its pin. Failed/canceled views do not unpin early. An abandoned submission or device loss may require explicit recovery after real GPU idle, with no open view or future commands referencing the buffers. The caller must not call shutdownAfterGpuIdle without satisfying that precondition. Owner-thread only; no CPU waits introduced. No automatic refit ring or duplicate geometry allocation; callers that need simultaneous mutation may use distinct upload owners and account for their memory. Native and raw software paths remain available.

## Changed files

- engine/render/LumaWeaveHybridSdfBvh.h
- engine/render/LumaWeaveHybridSdfBvhCompose.h
- engine/render/LumaWeaveHybridSdfBvhUpload.h
- engine/render/LumaWeaveHybridAoSoftwareTrace.h
- engine/render/LumaWeaveHybridAoSoftwareOwner.h
- engine/render/LumaWeaveHybridAoSoftwarePublication.h
- engine/render/LumaWeavePostProcess.h
- engine/render/LumaHost.h

## Verification and next stage

Source-level review and branch diff only; not compiled in a repository checkout and no Metal/Vulkan GPU execution. Do not mark the feature ready or merge to main on this evidence. Add tests for version invalidation after refit/recreation, pending/unsignaled/wrong-device borrow, fence pressure and cancellation, shared static/dynamic origin mismatch, quantization margins, multi-view isolation, actual software AO evidence on Metal/Vulkan, and hardware/software parity. Continue with the real scene producer integration: publish certified complete opaque snapshots from renderer geometry (including deformed instances, exclusions for alpha/transmission), revision routing, and bounded multi-buffer publication for moving worlds. GLES and general material-aware software traversal remain open. No skill schema/catalog change in this stage.
