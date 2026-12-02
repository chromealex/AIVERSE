# Stage 2E.17

Commit 870616b619efa65885528b77a6fd5af91c486e32 updates LumaWeavePostProcess.h with configureHybridView, shared surface G-buffer capture and hybrid execution before downstream resolve. The host supplies a preallocated per-view runtime, pipelines and camera uniforms; borrowed pointers are cleared after resolve. Existing downstream hooks remain forwarded. Default path unchanged when not configured.

This is opt-in execution wiring only: no native coordinator calls configureHybridView yet, no PBR composition, no automatic LENS ownership or global budget. Host must ensure matching view/device, texture formats, matrices, lifetime and submission fences. Native depth binding and GPU ordering require verification on Metal and Vulkan. No builds/tests or main merge. Next: coordinator ownership, explicit view lifecycle, material-aware composition and backend acceptance.
