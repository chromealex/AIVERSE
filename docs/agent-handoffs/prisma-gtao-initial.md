# PRISMA GTAO

Base fc8e3ad4c7, codex/prisma-gtao-genesis. PRISMA owns depth and the ambientOcclusion gather and resolve.
Replace the cosine sample average in PrismaShadersExtra.h. Preserve the existing resolve, slots and quality limits.
The Fledge port is separate. Keep the shader math available for its prisma_rays program.
Tests pending. Check grazing surfaces and mobile shader cost before integration.
