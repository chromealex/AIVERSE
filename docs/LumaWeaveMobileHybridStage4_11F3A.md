# Stage 4.11F.3A

a268f96611382fd0ce593208863d34a755ec98c8 adds Metal/GLSL receiver material extraction from supplied linear baseColor/metallic, diffuse energy fraction and exact existing indirect textures. Validates spatial query and finite inputs; clears invalid output; checked RHI dispatch. Caller must produce matching textures and certify exact baseline. This is receiver extraction, not off-screen hit material/lighting provider; no native GBuffer producer or renderer call site yet. No builds/tests or main merge.
