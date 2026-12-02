# Stage 2E.7

Packing: e6e4d39f79f328dc2575886033ae75a4d72ef1bb. Traversal offsets: 994fdc3efa750942bc66b17578789643cc35b248.

LumaWeaveHybridAtlasPack.h adds Metal/Vulkan compute pipelines and per-level rectangle dispatch into a caller-owned RG32F storage atlas. Traversal helpers now accept explicit level rectangles rather than vertical offsets. Caller must supply planner-generated layout, matching source dimensions, atlas allocation and correct GPU visibility between dispatches. Partial failure invalidates the atlas. No standalone ray dispatch, atlas ownership or renderer wiring yet. No shader compilation or tests executed. Next: standalone trace dispatch, atlas resource lifecycle and host integration. No main merge.
