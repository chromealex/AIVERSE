# Project-local scattering · Studio and player

Implementation `cbcc005095481338f322a72fedeb11311b9daddb` on feature/studio-plugin-dependencies. Exact paths in [the manifest](../features/prisma-local-fog-project.json).

Prisma::configure reads postfx.localFog after resetting runtime regions. readLocalFog validates the whole block, composes box rotation in editor Euler order and delegates bounds to LocalFogScene::upsert. Runtime reveals and the existing HDR pass are unchanged. See [schema](../local-volumetric-fog.md).

The first local test compile hit a duplicate variable name. Renamed the fixture and reran successfully. The [native test](../evidence/prisma-local-fog-project.json) covers parsing, disabled override, malformed settings, duplicate IDs, rotation, sphere, region and GPU lifetime behaviour. Built aiverse_client and aiverse_studio for macOS arm64. On Metal the same synthetic map loaded in Scene and AiverseGame. Removing only localFog changed the two window regions in each. The initial player frame reported no traced geometry yet. Reflection passes were compared together, hardware RT alone was not isolated. Native frames are maintained with the Hospital SDK example.

Before integration run the merged-tree Mac quick gate and platform checks. No Windows, Linux graphics, mobile or web rendering evidence for this change. No release.
