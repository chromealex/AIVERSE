# Stage 4c — main Scene InputFlow cancellation

Implementation bcef2cd5f56e47fb89259ff0d05214918ade93cd; branch feature/studio-preview-sessions; native route d84fbfcdb94178d4e59140673c68b47aad48c7a9; HTML route 322b280a9bc10944188033ca7a171e4252586941.

Composite-only keyboard ownership, physical modifier snapshots, focus/visibility cleanup of pending mouse deltas and held keys, bounded wheel zoom. Programmatic camera commands and authored tool paths unchanged. Main Scene defaults not yet integrated with preview user profile; touch/gamepad main Scene and authored actions remain separate work. Hospital unchanged.

Verification: git ls-remote in build container failed DNS (exit 128). Native C++/TS/WebView/GPU tests NOT RUN. Added regression source for modifier gating and wheel bounds. Next run studio_scene_navigation_input and studio_preview_input, native Studio compile and Web build; extend profiles and migrate authored tools only after parity. No main merge or release.
