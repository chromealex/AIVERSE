// Forests and ground many kilometres away, drawn in Fledge: horizon.fdg. bakeHorizon of engine/world/TerraWeaveHorizon.h checks the settings and
// prepares the bake.
#pragma once
#include <span>

namespace nemi::terraweave {
struct TerrainSettings;
struct BiomeSettings;
struct HorizonSettings;
struct HorizonBake;
struct HorizonSurfaceSources;
struct RectCm;
} // namespace nemi::terraweave

namespace nemi::fledge {
// Draws the cards into the picture of `bake` and lists them. With `previous` the picture is that one and only the places of `edited` are drawn again.
void bakeHorizonCards(terraweave::HorizonBake& bake, const terraweave::TerrainSettings& terrain, const terraweave::BiomeSettings& air,
    const terraweave::HorizonSettings& settings, const terraweave::HorizonSurfaceSources* source, const terraweave::HorizonBake* previous,
    std::span<const terraweave::RectCm> edited);
// Fills terrainVertices, and nearOwnedQuads if the source knows them; with `again` only near `edited`.
void bakeHorizonGround(terraweave::HorizonBake& bake, const terraweave::TerrainSettings& terrain, const terraweave::BiomeSettings& air,
    const terraweave::HorizonSettings& settings, const terraweave::HorizonSurfaceSources* source, bool again, std::span<const terraweave::RectCm> edited);
} // namespace nemi::fledge
