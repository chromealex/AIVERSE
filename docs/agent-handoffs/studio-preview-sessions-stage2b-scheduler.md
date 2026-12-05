# Studio native preview sessions — Stage 2b scheduler and delivery (partial)

Base: 2ce9d535, branch feature/studio-preview-sessions.

- StudioRenderThread: one coalesced auxiliary callback on the existing render owner, independent of the primary Scene frame. Flush includes pending maintenance; stop discards pending callbacks. Diagnostic inline mode remains supported.
- StudioHost: schedules maintenance from the UI tick even without a Scene drawable. GPU work uses sceneThreadScope. The atomic maintenance hint is updated on the owner after submission, close and service; no new work is scheduled during project loading. Owner-specific pollPreviewFrames(owner) replaces the unrestricted host-wide pull.
- StudioPreviewDelivery: owner-filtered bounded output queue; one unread result per session, up to eight results. New submissions for a session wait until its result is consumed or invalidated. Generation checks discard closed/updated-session results. At the existing per-frame pixel cap, retained RGBA payloads are bounded to 64 MiB (excluding in-flight frames and other allocations).
- Registry and render-thread tests expanded to cover output ownership, generation invalidation, duplicate delivery, capacity, independent owner-thread execution, coalescing, shutdown and exceptions.

Implementation: [464e16c7](https://github.com/chromealex/AIVERSE/commit/464e16c733971d66c6a99f87a5c7475c55255a25).

Verification: reconstructed the exact committed portable sources on Linux and checked all seven Git blob hashes. Both GCC and Clang passed both standalone test executables in Release with C++20, -O2 -DNDEBUG -Wall -Wextra -Werror (and -pthread for render-thread test). Output: `Studio preview session ownership and frame retirement PASS`; `studio render thread PASS`. Four successful executions. No native build or GPU acceptance claimed. Full Studio compile, CTest, Metal/Vulkan, latency and resource retirement must be verified. The native API remains trusted-only; owner authentication and window bindings are not yet exposed to extensions.

Next: project-relative alternate map/rules loading including sidecars; rules-only invalidation and strict asset completeness; real two-context GPU acceptance and close during readback. The current scheduler uses explicit requests, not a continuous camera stream. Hospital pin and main unchanged.
