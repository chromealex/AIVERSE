#define volume oldvolume
#define functional oldfunctional
#define fx oldfx
#include "engine/fx/SpectraFunctionalAssetTypes.h"
#include "/tmp/v.inc"
extern "C" void o_costs(const void* d){printf("old def %.0f\n",cost(*(const functional::Definition*)d));}
