#pragma once
#include "SpectraFunctionalVolume.h"
namespace aiverse::spectra::functional {
struct SceneFunctionalAsset {
    Definition definition;
    float priority=1,level=3;
    bool filtered=false;
    bool valid()const{return definition.valid()&&volume::between(priority,.01f,100)&&volume::between(level,0,3);}
};
}
