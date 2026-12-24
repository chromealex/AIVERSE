# 5.2.0 on the Mac

Tested commit: `38d0c0e76`, Apple M3 Ultra, Release arm64, only the two targets below.

- `aiverse_compute_gpu_metal`: PASS, nothing skipped. Heat: 4 fields at 2 speeds, 3 steps each, bit-identical. Soft ground: 21 fields, 7 moves each, bit-identical.
- `aiverse_neural_materials_demo_native`: no pipeline errors; frame times are in `docs/neural-materials.md`. The frames showed black seams, fixed after this commit
  (`docs/agent-handoffs/neural-materials.md`).

- The fixed neural material on `edcdfd152`: times and fidelity in `docs/neural-materials.md`; seams of the detail tier match the source, those of the small tier stay darker.

**Next.** With the next Mac build of 5.2.0 (no separate full build): the choice of the discrete GPU, `b20c3df0f`, whose Metal code was not compiled in the cloud.

- `engine/gfx/metal/GfxMetal.mm`, `engine/platform/macos/PlatformMac.mm` and the native Studio compile.
- CTest `gpu_preference` passes; the game window starts normally.
- The Build window of Studio has the "Graphics card" card and keeps a changed value.
