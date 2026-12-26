# deformable-matter

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** Fields of snow, mud, sand and clay that give way until they carry the load, sliding slopes, and soft bodies that spring back or keep a dent. Fields and walkers are components of the simulation; the moving slopes have a GPU twin, bit for bit.

**Files.** `engine/world/ground/SoftGround.h`, `engine/world/ground/SoftBody.h`, `engine/world/ground/GroundEcs.h`, `engine/world/ground/GpuGround.h`, `engine/render/GroundSurface.h`; document `docs/soft-ground.md`, skill `aiverse-soft-ground`, page `demos/soft-ground`.

**Checked.** Tests `ground*` and the operations over MCP: `docs/evidence/deformable-matter-520.json`, `docs/evidence/systems-520-studio.json`, `docs/evidence/systems-520-gpu.json`. Run on Linux x64 with gcc, the GPU twin on lavapipe Vulkan, the page in Chrome. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. 

**Limits.** Numbers of the grounds are tuned by hand; no planet maps; units do not slow down by themselves.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.
