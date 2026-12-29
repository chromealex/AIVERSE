#include "engine/fx/SpectraFunctionalAssetTypes.h"
#include "/tmp/v.inc"
extern "C" void o_costs(const void* d);
int main(){functional::SceneFunctionalAsset a;functional::makeFunctionalPreset("fire",a);for(int i=0;i<2;++i){o_costs(&a.definition);printf("new def %.0f box %.0f look %.0f source %.0f\n",cost(a.definition),cost(volume::Config{}),cost(volume::Material{}),cost(volume::Source{}));}}
