# PRISMA GTAO

Base 967a681013, codex/prisma-gtao-600. PRISMA owns depth and the ambientOcclusion gather and resolve.
Replace the cosine sample average in PrismaShadersExtra.h. Preserve the existing resolve, slots and quality limits.
The Fledge port is separate. Keep the shader math available for its prisma_rays program.
Tests pending. Check grazing surfaces and mobile shader cost before integration.
