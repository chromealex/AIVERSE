# Studio Windows • 2026-12-04

Branch codex/studio-windows-views-dec04 from f56f39fbaa690203a5ebec455f0968274f04c92f.
Make Vulkan optional in the Windows Studio target. Reuse the GL33 renderer in child windows with independent WGL ownership and swaps. Leave externally managed GL contexts unchanged.
Verify after the implementation batch.
