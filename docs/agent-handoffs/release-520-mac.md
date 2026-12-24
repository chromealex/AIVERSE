# 5.2.0 on the Mac

Tested commit: `38d0c0e76`, Apple M3 Ultra, Release arm64, only the two targets below.

- `aiverse_compute_gpu_metal`: PASS, nothing skipped. Heat: 4 fields at 2 speeds, 3 steps each, bit-identical. Soft ground: 21 fields, 7 moves each, bit-identical.
- `aiverse_neural_materials_demo_native`: no pipeline errors; frame times are in `docs/neural-materials.md`. The frames showed black seams, fixed after this commit
  (`docs/agent-handoffs/neural-materials.md`).

**Next.** Frame time and close frames of the fixed neural material on the Mac.
