# Stage 2E — atlas planning

Implementation a824ce5e78446187e8b4e9a9a7061ad9dbb73541 adds LumaWeaveHybridAtlas.h. planAtlas computes ceil-sized level rectangles, 8x8 dispatch groups, RG32F allocation bytes and rejects device extent or budget overflow. ViewResourceKey distinguishes world, camera, device generation, extent and depth convention.

Reuse LumaWeavePostProcess and PRISMA shared surface resources where available. This stage does not allocate textures or submit commands. Existing reduction shaders produce separate textures; atlas packing/copy or offset-aware reduction remains required. Vertical packing wastes memory (1920x1080 requires about 33 MB), so compact packing or native mip layout is a later optimization requiring shader changes. Budget covers atlas only, not temporary textures or history. Next: inspect actual RHI texture copy/compute interfaces, implement dispatch and retirement, connect per-view owner and validate. No builds/tests or main merge.
