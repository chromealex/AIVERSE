# heat-phase-change

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** Conduction with latent heat in integers, melt that runs and sets, boiling, sources, walls of matter that stop walkers. HeatVolume and HeatSource are components; the system heat.step is the only writer. Conduction has a GPU twin, bit for bit.

**Files.** `engine/world/heat/HeatField.h`, `engine/world/heat/HeatEcs.h`, `engine/world/heat/GpuHeat.h`, `engine/render/HeatSurface.h`; document `docs/heat.md`, skill `aiverse-heat`, page `demos/melting`.

**Checked.** Tests `heat*` and the operations over MCP: `docs/evidence/heat-phase-change-520.json`, `docs/evidence/systems-520-studio.json`, `docs/evidence/systems-520-gpu.json`. Run on Linux x64 with gcc, the GPU twin on lavapipe Vulkan, the page in Chrome. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. 

**Limits.** No burning wood, no waves or splashes, no planet maps.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.
