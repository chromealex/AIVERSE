# Studio native preview sessions — Stage 2b scheduler and delivery (partial)

Base: 2ce9d535, branch feature/studio-preview-sessions.

- StudioRenderThread: one coalesced auxiliary callback on the existing render owner, independent of the primary Scene frame. Flush includes pending maintenance; stop discards pending callbacks. Diagnostic inline mode remains supported.
- StudioHost: schedules maintenance from the UI tick even without a Scene drawable. GPU work uses sceneThreadScope. The atomic maintenance hint is updated on the owner after submission, close and service; no new work is scheduled during project loading. Owner-specific pollPreviewFrames(owner) replaces the unrestricted host-wide pull.
- StudioPreviewDelivery: owner-filtered bounded output queue; one unread result per session, up to eight results. New submissions for a session wait until its result is consumed or invalidated. Generation checks discard closed/updated-session results. At the existing per-frame pixel cap, retained RGBA payloads are bounded to 64 MiB (excluding in-flight frames and other allocations).
- Registry and render-thread tests expanded to cover output ownership, generation invalidation, duplicate delivery, capacity, independent owner-thread execution, coalescing, shutdown and exceptions.

Verification: test source added; no native build or GPU acceptance claimed in this commit. Full Studio compile, CTest, Metal/Vulkan, latency and resource retirement must be verified. The native API remains trusted-only; owner authentication and window bindings are not yet exposed to extensions.

Next: project-relative alternate map/rules loading including sidecars; rules-only invalidation and strict asset completeness; real two-context GPU acceptance and close during readback. The current scheduler uses explicit requests, not a continuous camera stream. Hospital pin and main unchanged.
