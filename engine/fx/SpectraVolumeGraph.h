// What a graph of an effect with gas, a field of fire or particles means (engine/fledge/effect_branches.fdg).
#pragma once
#include "SpectraVolumeAsset.h"
#include "SpectraFunctionalAssetTypes.h"
#include "SpectraVolumetricParticleGraph.h"
#include "VfxGraph.h"
#include <string_view>

namespace nemi::spectra::volume {
// Whether a graph has more than plain particles.
bool hasBranches(const Json& graph);
struct ParticleVolumeCoupling {
    float drag=0;
    float3 deposit{};
    bool active()const{return drag>0||deposit.x>0||deposit.y>0||deposit.z>0;}
    bool valid()const;
};
struct PresentationGraph {
    bool particles=false,volume=false,functionalVolume=false;
    functional::SceneFunctionalAsset functionalAsset;
    Json particleGraph;
    fx::EffectDef particleEffect;
    Asset volumeAsset;
    ParticleVolumeCoupling coupling;
    VolumetricParticleMaterial particleMaterial;
};
// `overrides` are for the parameters of the particles. A graph that is not right changes only `errors`.
bool compilePresentationGraph(const Json& graph,const Json& overrides,PresentationGraph& output,
        std::vector<std::string>& errors,const fx::SdfResourceReader& reader={});
}
