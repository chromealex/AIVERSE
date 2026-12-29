// WorldScene opt-in configuration for TerraWeave Horizon HLOD.
// Keeps JSON parsing out of the reusable terrain/silhouette generator. The readers are engine/fledge/world_papers.fdg.
#pragma once
#include "engine/mechanics/world/WorldAssets.h"
#include "engine/render/TerraWeaveHorizonScene.h"
#include "engine/world/TerraWeaveForestScene.h"
#include "engine/world/fledge/WorldPapers.h"
#include <memory>
#include <cstdint>
#include <climits>

namespace nemi::world {

inline std::unique_ptr<terraweave::TerraWeaveHorizonScene>
horizonSceneFromManifest(
    const Json& manifest,
    const terraweave::TerraWeaveForestScene* forest = nullptr,
    AssetReader reader = {}) {
    if (!manifest.has("terraweaveHorizon")) return {};
    const Json& j=manifest["terraweaveHorizon"];
    const auto paper=papers::readHorizon(j,forest ? &forest->settings() : nullptr);
    terraweave::validateHorizonSettings(paper.settings);
    auto scene=std::make_unique<terraweave::TerraWeaveHorizonScene>(
        paper.terrain,paper.biomes,paper.settings);
    // "presentationQuality" is about how it is shown only and does not depend on "quality" of its meshes. "adaptiveQuality" changes that look by the
    // times of frames that the native host tells.
    const auto look=papers::readHorizonLook(j);
    scene->configureLumaForestCasters(look.lumaForestCasters);
    if(look.preset)scene->setPresentationQualityPreset(*look.preset);
    if(look.adaptive) {
        try {
            scene->setAdaptiveQualityConfig(*look.adaptive);
        } catch(const std::invalid_argument&) {
            throw JsonError("world.terraweaveHorizon.adaptiveQuality: invalid quality bounds or initial level");
        }
    }
    // Read-only prebaked assets are strictly opt-in. The game pack owns
    // access to the archive files; runtime never writes into content.
    if(const auto content=papers::readHorizonStore(j,bool(reader))){
        const std::string archivePrefix=j.getStr("archivePrefix");
        auto store=std::make_shared<terraweave::HorizonArchiveStore>();
        store->authoredContentHash=*content;
        store->read=[reader,prefix=archivePrefix](
                int32_t cx,int32_t cz,std::vector<uint8_t>& out)->bool {
            // The only variable filename components are bounded integer
            // region coordinates; caller cannot supply a traversal path.
            const std::string asset=prefix+"/"+std::to_string(cx)+
                                    "_"+std::to_string(cz)+".twh";
            std::string bytes;
            if(!reader(asset,bytes))return false;
            if(bytes.size()>20u*1024u*1024u)return false;
            out.assign(bytes.begin(),bytes.end());
            return true;
        };
        scene->setArchiveStore(std::move(store));
    }
    return scene;
}

} // namespace nemi::world
