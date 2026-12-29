#pragma once
#include "engine/fx/SpectraFunctionalAssetTypes.h"
#include <stdexcept>
namespace nemi::spectra::functional::examples {
inline Definition preset(const std::string& name){
    SceneFunctionalAsset asset;
    if(!makeFunctionalPreset(name,asset))throw std::runtime_error("No functional preset "+name);
    return asset.definition;
}
inline Definition fire(){return preset("fire_tongues");}
inline Definition fireIso(){return preset("fire_fronts");}
inline Definition fireNetwork(){return preset("fire");}
}
