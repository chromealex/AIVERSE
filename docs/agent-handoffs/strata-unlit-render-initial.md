# Unlit model shading cost, 2026-12-04

Base c41e5edaf5125831990c687ba04991cab0b1b31e. Existing model shader owner.
Keep the original Loarre input, camera, resolution, texture, shadows and STRATA selection.
After graph evaluation and auxiliary surface outputs, bypass discarded lighting for Unlit.
Keep fixed light, emission, team glow, fog, tone and alpha common. No API or asset changes.
Check GLSL and MSL, run a real device comparison, and retain the open 30 fps target.
A temporary WebGL probe averaged 612.47 vs 220.06 ms over 30 frames per variant.
This is exploratory evidence only. No production shader or pixel parity tests yet.
