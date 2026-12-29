#define volume oldvolume
#define functional oldfunctional
#define VolumetricParticleMaterial OldVPM
#define VolumetricParticleShape OldVPS
#define validParticleVolumeTexturePath oldPath
#define lowerVolumetricParticleGraph oldLower
#define hasVolumetricParticles oldHasVP
#define validSdfResourcePath oldSdfPath
#include "engine/fx/SpectraVolumeGraph.h"
#include "engine/fx/SpectraFunctionalPresets.h"
#define N(x) old_##x
namespace f=nemi::spectra::functional;
static bool PRE(const std::string& n,f::SceneFunctionalAsset& a){if(n=="fire_fronts"||n=="fire_tongues"){a={};a.definition=n=="fire_fronts"?f::presets::fireIso():f::presets::fire();return true;}return f::presets::make(n,a);}
#include "doc_side.inc"
