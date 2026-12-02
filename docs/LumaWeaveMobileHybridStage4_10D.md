# Stage 4.10D

d11722df7c6f8459011fa6a1f7b442d66a655d75 adds checked Metal/Vulkan sampling pipeline, query/output storage allocation, atlas/metadata capacity checks, grid slot/revision uniforms, finite parameter checks and eight-probe visit budget. Caller owns actual texture dimensions, matching grid identity, history revision and GPU fences. Budget counts probe visits, not individual texture fetches. No query producer, cascade composition, PBR integration or native call site yet. No builds/tests or main merge. Next: cascade composition and PBR resolve.
