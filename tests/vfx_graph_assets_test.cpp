// Files of distances that a graph of effects names. Loading, variants and changes of graph files: engine/fledge/fx_signal_graphs.fdg.
#include "engine/fx/SpectraFX.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace nemi;
static void check(bool ok,const char* reason) {
    if(!ok) throw std::runtime_error(reason);
}
int main() {
    const Json file=Json::parse(R"JSON({"version":2,"nodes":[{"id":"spawn","type":"Spawn","properties":{"burst":1}},
      {"id":"init","type":"Initialize","properties":{"life":1,"speed":0}},
      {"id":"collision","type":"CollisionModule","properties":{"ground":false,"staticSdf":"content/test.sdfbin"}},
      {"id":"out","type":"SpriteOutput","properties":{"texture":"builtin:soft"}}],
      "links":[{"from":"spawn","to":"init"},{"from":"init","to":"collision"},{"from":"collision","to":"out"}],"outputs":["out"]})JSON");
    std::string binary;
    const auto read=[&](const std::string& path,std::string& bytes) {
        bytes=binary;
        return path=="content/test.sdfbin"&&!binary.empty();
    };
    fx::EffectDef effect;
    std::vector<std::string> errors;
    const auto compile=[&]{return spectra::compileGraph(file,Json::object(),effect,errors,read);};
    fx::StaticSdfVolume sdf;sdf.dimension=3;
    for(const float value:{-.25f,.5f}) {
        sdf.samples.assign(27,value);
        check(fx::encodeSdfBinary(sdf,binary),"external SDF fixture");
        check(compile()&&effect.emitters[0].collision.staticSdf.samples[0]==value,"external SDF resolved");
    }
    binary[40]^=1;
    check(!compile()&&!errors.empty(),"bad external SDF refused");
    binary.clear();
    check(!compile(),"missing external SDF refused");
    check(!fx::validSdfResourcePath("content/../test.sdfbin"),"unsafe SDF path");
    check(!spectra::compileGraph(file,effect,errors),"explicit reader required");
    std::cout<<"PASS vfx_graph_assets_test (external files of distances)\n";
}
