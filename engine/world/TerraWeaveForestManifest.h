// Optional "terraweaveForest" WorldScene manifest adapter.
// Keeps game-specific JSON outside reusable TerraWeave generation/render code. The readers are engine/fledge/world_papers.fdg.
#pragma once

#include "engine/mechanics/world/WorldAssets.h"
#include "engine/world/TerraWeaveForestSpeciesManifest.h"
#include "engine/world/TerraWeaveForestScene.h"
#include "engine/world/fledge/WorldPapers.h"
#include "engine/render/TerraWeaveBotanicalForest.h"
#include <cstdint>
#include <memory>
#include <string>

namespace nemi::world {

// reader: content files for optional botanical textures ("botanicalTextures").
inline std::unique_ptr<terraweave::TerraWeaveForestScene>
forestSceneFromManifest(const Json& manifest, AssetReader reader = {}) {
    if (!manifest.has("terraweaveForest")) return {};
    const Json& j = manifest["terraweaveForest"];
    auto [settings, finiteCells] = papers::readForest(manifest);
    auto scene = std::make_unique<terraweave::TerraWeaveForestScene>(settings);
    // "botanicalTextures": content folder with <stem>_basecolor/normal/orm.png
    // for species declared with "preset" (oak, birch, spruce, ...).
    const auto pictured = papers::readPicturedTrees(j, bool(reader));
    if (!pictured.empty()) {
        terraweave::BotanicalMaterialTable botanical;
        botanical.dir = j.getStr("botanicalTextures", "");
        botanical.read = reader;
        for (const auto& [id, preset] : pictured) botanical.add(id, *preset);
        if (!botanical.stems.empty()) scene->setPrototypeDecorator(botanical.decorator());
    }
    for (const auto& def : j["species"].items()) {
        const auto tree = parsePlantedForestSpecies(def);
        const auto recipe = forestSpeciesRecipe(tree.kind);
        terraweave::FoliageSpecies placement;
        placement.id = recipe.profile.speciesId;
        placement.weight = tree.weight;
        placement.biomeMask = tree.biomeMask;
        placement.maxSlopePermille = tree.maxSlopePermille;
        scene->addSpecies(recipe.profile, placement, recipe.seed, recipe.mesh);
    }
    if (j.has("exclusions")) scene->setExclusions(papers::readClearings(j["exclusions"]));
    if(!finiteCells.empty()&&!scene->configureSunVsmFiniteDomain(finiteCells))
        throw JsonError("world.terraweaveForest.sunVsmFinite: duplicate, out-of-range or over-budget authored domain");
    return scene;
}

} // namespace nemi::world
