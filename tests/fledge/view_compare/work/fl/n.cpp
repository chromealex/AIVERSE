#define N(x) n_##x
#include "engine/fx/SpectraFunctionalBatch.h"
#include "side.inc"
extern "C" int n_preset(const char* s,Definition* d){SceneFunctionalAsset a;if(!makeFunctionalPreset(s,a))return 0;*d=a.definition;return 1;}
