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
namespace f=nemi::spectra::functional;
#define NAME "old"
#define RUN run_old
#include "cost.inc"
