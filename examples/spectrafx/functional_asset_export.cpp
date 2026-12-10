// Export native starting definitions using the same codec as client/Studio.
#include "engine/fx/SpectraFunctionalGraph.h"
#include "engine/fx/SpectraFunctionalPresets.h"
#include <fstream>
#include <iostream>
using namespace aiverse;
using namespace aiverse::spectra::functional;
int main(int argc,char** argv){
    if(argc!=4){std::cerr<<"usage: functional_asset_export <fire|smoke|explosion|fog|cloud|magic> <asset|graph> <output>\n";return 2;}
    SceneFunctionalAsset asset;Json doc;std::string error;
    if(!presets::make(argv[1],asset))return 3;
    const std::string mode=argv[2];
    if(mode!="asset"&&mode!="graph")return 2;
    if(!(mode=="asset"?writeFunctionalAsset(asset,doc,error):writeFunctionalGraph(asset,doc,error))){std::cerr<<error<<'\n';return 4;}
    std::ofstream out(argv[3],std::ios::binary);out<<doc.dump(2)<<'\n';return out?0:5;
}
