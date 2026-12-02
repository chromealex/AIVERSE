# Stage 2E.6 — compact atlas layout

Commit 02ecc0bc8c55e20413e14bb83dfcf64927b7db98 adds LumaWeaveHybridCompactAtlas.h. Base level occupies top, level 1 below left, remaining levels stacked to its right when width allows. Explicit rectangles preserve ceil-sized odd edges. Rejects extent or logical RG32F byte budget overflow. 1920x1080 uses 1920x1621 (approximately 24.9 MB), versus about 33.2 MB vertical packing. Separate level allocations remain additional cost.

This is a layout planner only. RHI copyColor has no region parameter; implement offset-aware compute packing (or direct ping-pong atlas construction), update trace shader to consume per-level offsets, and verify synchronization and bounds. Existing vertical atlas shader must not consume compact layout. No builds/tests or main merge.
