// Export native starting definitions using the same codec as client/Studio.
#include "engine/fx/fledge/EffectGraph.h"
#include "engine/fx/SpectraFunctionalAssetTypes.h"
#include <fstream>
#include <iostream>
using namespace nemi;
using namespace nemi::spectra::functional;
int main(int argc,char** argv){
    if(argc!=4){std::cerr<<"usage: functional_asset_export <fire|smoke|explosion|fog|cloud|magic> <asset|graph> <output>\n";return 2;}
    SceneFunctionalAsset asset;Json doc;std::string error;
    if(!makeFunctionalPreset(argv[1],asset))return 3;
    const std::string mode=argv[2];
    if(mode!="asset"&&mode!="graph")return 2;
    Json args=Json::object();args.set("preset",Json::string(argv[1]));
    if(!(mode=="asset"?writeFunctionalAsset(asset,doc,error):fledge::editGraph(doc,"newFunctional",args,error))){std::cerr<<error<<'\n';return 4;}
    std::ofstream out(argv[3],std::ios::binary);out<<doc.dump(2)<<'\n';return out?0:5;
}
