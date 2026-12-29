// the same calls to the old and the new files
#include <string>
#include <vector>
using namespace nemi; using namespace nemi::spectra;
extern "C" {
static std::string res;
const char* N(field)(const char* t){Json j;try{j=Json::parse(t);}catch(...){return "!parse";}functional::SceneFunctionalAsset a;std::string e;if(!functional::readFunctionalAsset(j,a,e))return "!";Json o;if(!functional::writeFunctionalAsset(a,o,e))return "!w";res=o.dump(-1);return res.c_str();}
const char* N(gas)(const char* t){Json j;try{j=Json::parse(t);}catch(...){return "!parse";}volume::Asset a;std::string e;if(!volume::readAsset(j,a,e))return "!";res=volume::writeAsset(a).dump(-1);return res.c_str();}
const char* N(graph)(const char* t){Json j;try{j=Json::parse(t);}catch(...){return "!parse";}
 volume::PresentationGraph g;std::vector<std::string> es;try{if(!volume::compilePresentationGraph(j,Json::object(),g,es))return "!";}catch(...){return "!";}
 res=std::string()+(g.particles?"P":"-")+(g.volume?"V":"-")+(g.functionalVolume?"F":"-")+(g.particleMaterial.enabled?"C":"-");
 if(g.functionalVolume){Json o;std::string e;functional::writeFunctionalAsset(g.functionalAsset,o,e);res+=o.dump(-1);}
 if(g.volume)res+=volume::writeAsset(g.volumeAsset).dump(-1);
 char b[600];auto&m=g.particleMaterial;snprintf(b,600,"|%g %g %g %g|%g %g %u %d %g %g %g %g %g %u %d %u %g %g %d %d %u %g %g %g %g %d",g.coupling.drag,g.coupling.deposit.x,g.coupling.deposit.y,g.coupling.deposit.z,m.density,m.emission,m.steps,int(m.shape),m.axes.x,m.axes.y,m.axes.z,m.noiseFrequency,m.noiseStrength,m.noiseOctaves,int(m.adaptiveLod),m.minimumSteps,m.lodSmallPixels,m.lodFullPixels,int(m.sortBackToFront),int(m.depthAware),m.shadowSteps,m.shadowStrength,m.anisotropy,m.ambient,m.directIntensity,int(m.sparseTexture));res+=b;
 if(g.particles)res+=g.particleGraph.dump(-1)+std::to_string(g.particleEffect.emitters.size());return res.c_str();}
const char* N(preset)(const char* n){functional::SceneFunctionalAsset a;Json o;std::string e;if(!PRE(n,a)||!functional::writeFunctionalAsset(a,o,e))return "!";res=o.dump(-1);return res.c_str();}
}
