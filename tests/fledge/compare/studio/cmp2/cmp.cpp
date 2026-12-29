#include "engine/data/Json.h"
#include "engine/render/MacroMaterialAuthoring.h"
#include "engine/render/MaterialBlend.h"
#include "engine/render/SunShadowCascadeSettings.h"
#include "apps/editor/core/LightOps.h"
#include "apps/editor/core/DocumentLightIdentity.h"
#include "engine/render/Subsurface.h"
#define studio studio_old
#include "$NEMI_COMPARE/old/studio-native/StudioFacialRigDocument.h"
#include "$NEMI_COMPARE/old/studio-native/StudioActorLightingDocument.h"
#include "$NEMI_COMPARE/old/studio-native/StudioMaterialValidation.h"
#include "$NEMI_COMPARE/old/studio-native/StudioMacroMaterialPatch.h"
#undef studio
#include "apps/studio-native/StudioFacialRigDocument.h"
#include "apps/studio-native/StudioActorLightingDocument.h"
#include "apps/studio-native/StudioMaterialValidation.h"
#include "apps/studio-native/StudioMacroMaterialPatch.h"
#include <random>
#include <iostream>
#include <map>
#include "apps/editor/fledge/EditorOps.h"
using namespace nemi;
namespace O=nemi::studio_old; namespace N=nemi::studio;
std::mt19937 rng(7);
int R(int n){return int(rng()%unsigned(n));}
template<class T,size_t n> T pick(const T(&a)[n]){return a[R(int(n))];}
const char* nums[]={"0","1","0.5","2","-1","5","30","170","0.01","1e-5","0.00001","10000","4","-0","1.001","32","32.5","1000001","1e400","0.00002","0.123456789012345","0.065","16","3","512","1025","100","-90","-10"};
const char* texts[]={"","none","tint","mask","alpha","vertex","blend","steady","pulse","point","spot","mixed","baked","auto","vsm","off","on","combined","split","desert","snow","cave","1,0.5,0"," 1 , 0.2,1","1,2","1,2,3","0.5,0.25","1e-5,1e4","0,1","1,,2","1,2 ","1,2x","inf,1","0x1,1","+1,2",".5,1.","1,1,1,","normal","normalHeight","granular","override","additive","additive-unweighted","copy","aim","limit","guid1","seed","matte","glass","a\nb","18446744073709551615","-1,-2","1025,1","1 2","--1,1","1e,1","5e-1,5E0,1e+0"};
Json num(){return Json::parse(std::string("[")+pick(nums)+"]")[size_t(0)];}
Json any(int d=0){switch(R(d>1?4:7)){case 0:return Json::string(pick(texts));case 1:return Json::fromBool(R(2));case 2:case 3:return num();case 4:{auto a=Json::array();for(int i=R(5);i-->0;)a.push(any(d+1));return a;}case 5:{auto a=Json::array();for(int i=0;i<3;++i)a.push(num());return a;}default:return R(2)?Json():Json::object();}}
template<class F> std::string run(F f){try{return "="+f();}catch(const std::exception& e){return std::string("!")+e.what();}}
std::map<std::string,int> diffs; long total=0,okc=0,bad=0;
void same(const char* what,const std::string& in,const std::string& a,const std::string& b){++total;if(a[0]=='=')++okc;if(a!=b&&!(a[0]==33&&b[0]==33&&std::string(what)=="macro")){++bad;if(diffs[what]++<4)std::cout<<what<<" "<<in<<"\n  old "<<a<<"\n  new "<<b<<"\n";}}
const char* keys[]={"time","clouds","storm","nightLevel","dayLength","sunVsmPageJobs","x","z","height","radius","halo","flicker","rate","angle","pitch","yaw","sweep","sweepSpeed","intensity","pattern","name","type","bake","shadowMode","nightOnly","electric","metallic","roughness","cutoff","emissiveStrength","normalScale","doubleSided","unlit","sssColor","alpha","team","description","preset","color","weather","sunVsmMode","remove","","time clouds","x z","teamStrength","occlusionStrength","castShadow"};
const char* macro[]={"mode","mode","tileMetres","maxDetail","maxDisplacementMetres","density","heightTexture","heightTexture","grain.seed","grain.cellMetres","grain.minDiameter","grain.maxDiameter","grain.maxHeight","grain.layoutVersion","appearance.strength","appearance.pattern","appearance.maxOctaves","transmission.ior","coating.kind","coating.coverage","version","grain","grain.x"};
std::string texPath(const Json& v){if(!v.isString())throw std::runtime_error("GUID");if(v.str()=="guid1")return "content/a.png";if(v.str().empty())return "";throw std::runtime_error("bad guid");}
Json oldPatch(const Json& library,const std::string& name,const Json& params){using namespace nemi::studio_old;auto texturePath=[](const Json& v){return Json::string(texPath(v));};
                const Json& patch=params["patch"];
                if (!patch.isObject() || patch.size()==0 || patch.size()>64)
                    throw std::runtime_error("Material patch requires 1..64 safe fields");
                if (!library[name].isObject())
                    throw std::runtime_error("Only existing library materials can be edited");
                Json validatedPatch = Json::object();
                Json subsurfacePatch = Json::object();
                Json macroPatch=Json::object();
                // Runtime materials.json stores project-relative texture paths.
                // The HTML5 picker sends immutable GUIDs; resolve/validate them
                // at the native trust boundary, never accept an arbitrary path.
                for(const auto& [key,value]:patch.members()) {
                    if(key.rfind("aiverseMacro.",0)==0){
                        const auto field=key.substr(13);
                        if(!studioMacroField(field))throw std::runtime_error("Unsupported MACRO field: "+key);
                        macroPatch.set(field,value);
                        continue;
                    }
                    if (key.rfind("subsurface.",0)==0) {
                        // Universal subsurface block (engine/render/Subsurface.h): one field per Studio key,
                        // validated by the engine parser; textures are not editable from Studio.
                        if (!studioSubsurfaceKey(key)) throw std::runtime_error("Unsupported subsurface field: "+key);
                        const std::string field=key.substr(11);
                        if (field=="preset" && value.isString() && value.str().empty()) {
                            subsurfacePatch.set(field,Json()); // clear the preset reference
                            continue;
                        }
                        Json fieldValue=value;
                        if ((field=="color"||field=="transmissionTint"||field=="mfp") && value.isString()) {
                            const auto rgb=parseStudioRgb(value.str(),field=="mfp"?10.0:4.0);
                            if(!rgb)throw std::runtime_error("Subsurface "+field+" requires three values r,g,b");
                            fieldValue=Json::array();
                            for(double channel:*rgb)fieldValue.push(Json::number(channel,6));
                        }
                        Json probe=Json::object();
                        probe.set(field,fieldValue);
                        std::string problem;
                        render::Subsurface block;
                        render::applySubsurfaceJson(block,probe,[&](const std::string& m){if(problem.empty())problem=m;});
                        if(!problem.empty())throw std::runtime_error(problem);
                        subsurfacePatch.set(field,fieldValue);
                        continue;
                    }
                    if (key=="sssColor") {
                        if(!value.isString())throw std::runtime_error("SSS color must be linear RGB");
                        const auto rgb=parseStudioSssColor(value.str());
                        if(!rgb)throw std::runtime_error("SSS color requires three values from 0 to 1");
                        Json color=Json::array();
                        for(double channel:*rgb)color.push(Json::number(channel));
                        validatedPatch.set(key,std::move(color));
                        continue;
                    }
                    if (key=="uvScale"||key=="uvOffset"){
                        if(!value.isString())
                            throw std::runtime_error("UV transform requires 'u,v' values");
                        const auto pair=parseStudioUvPair(value.str());
                        if(!pair)
                            throw std::runtime_error("UV transform requires two bounded finite numbers");
                        Json uv=Json::array();
                        for(double component:*pair)
                            uv.push(Json::number(component,6));
                        validatedPatch.set(key,std::move(uv));
                        continue;
                    }
                    if (studioMaterialTextureKey(key)) {
                        validatedPatch.set(key,texturePath(value));
                        continue;
                    }
                    validatedPatch.set(key, value);
                    if (value.isNumber()) {
                        if (!validStudioMaterialNumber(key,value.toDouble()))
                            throw std::runtime_error("Unsupported material number: "+key);
                    } else if (value.isString()) {
                        if (!validStudioMaterialText(key,value.str()))
                            throw std::runtime_error("Unsupported material text: "+key);
                    } else if (value.type()==Json::Type::Bool) {
                        if (!validStudioMaterialBoolean(key))
                            throw std::runtime_error("Unsupported material boolean: "+key);
                    } else throw std::runtime_error("Unsupported material value type: "+key);
                }
                if (subsurfacePatch.size()) {
                    const Json& current=library[name]["subsurface"];
                    Json merged=current.isObject() ? current : Json::object();
                    if (current.isString() && current.str()!="none") merged.set("preset",current);
                    for(const auto& [field,fieldValue]:subsurfacePatch.members()) {
                        if(fieldValue.isNull())merged.erase(field);
                        else merged.set(field,fieldValue);
                    }
                    validatedPatch.set("subsurface",std::move(merged));
                }

 Json out=Json::object();out.set("fields",validatedPatch);out.set("macro",macroPatch);return out;}
Json newPatch(const Json& library,const std::string& name,const Json& params){using namespace nemi::studio;
 Json sent=Json::object();sent.set("patch",params["patch"]);sent.set("skin",library[name]["subsurface"]);
 const Json checked=fledge::editorStep("studio_forms","material",sent)["result"];Json f=checked["fields"];
 for(const Json& key:checked["textures"].items())f.set(key.str(),Json::string(texPath(f[key.str()])));
 if(f.has("alpha")&&!validStudioMaterialText("alpha",f.getStr("alpha")))throw std::runtime_error("Unsupported material text: alpha");
 for(const auto& [field,value]:checked["tried"].members()){Json probe=Json::object();probe.set(field,value);std::string problem;render::Subsurface block;render::applySubsurfaceJson(block,probe,[&](const std::string& m){if(problem.empty())problem=m;});if(!problem.empty())throw std::runtime_error(problem);}
 Json out=Json::object();out.set("fields",f);out.set("macro",checked["macro"]);return out;}
std::string sorted(const Json& o){std::map<std::string,std::string> m;for(auto&[k,v]:o["fields"].members())m[k]=v.dump(-1);std::string r;for(auto&[k,v]:m)r+=k+v+";";return r+o["macro"].dump(-1);}
int main(){
 {const char* pk[]={"metallic","roughness","sssColor","uvScale","uvOffset","texture","normalMap","alpha","team","description","doubleSided","unlit","subsurface.preset","subsurface.color","subsurface.mfp","subsurface.transmissionTint","subsurface.thicknessMap","subsurface.strength","subsurface.thinTransmission","subsurface.scale","subsurface.x","aiverseMacro.mode","aiverseMacro.grain.seed","aiverseMacro.x","base","preset","emissiveStrength"};
 const char* skins[]={"null","\"none\"","\"skin\"","{}","{\"preset\":\"skin\",\"strength\":0.5}","{\"mfp\":[1,2,3]}","3"};
 for(int i=0;i<300000;++i){Json p=Json::object();for(int j=1+R(4);j-->0;){std::string k=pick(pk);Json v=any();
   if(R(4)){if(k=="metallic"||k=="roughness"||k=="emissiveStrength"||k=="subsurface.strength"||k=="subsurface.thinTransmission")v=Json::number(R(10)/8.0);else if(k=="uvScale"||k=="uvOffset")v=Json::string(R(2)?"1,2":"-0.1234567,1024");else if(k=="sssColor"||k.find("olor")!=k.npos||k.find("Tint")!=k.npos||k.find("mfp")!=k.npos)v=Json::string(R(2)?"1,0.5,0":"0.1234567 ,1, 3");else if(k=="texture"||k=="normalMap")v=Json::string("guid1");else if(k=="alpha")v=Json::string("blend");else if(k=="team")v=Json::string("tint");else if(k=="doubleSided"||k=="unlit")v=Json::fromBool(true);else if(k=="subsurface.preset")v=Json::string(R(2)?"":"skin");}
   p.set(k,v);}
  Json par=Json::object();par.set("patch",R(200)?p:any());Json lib=Json::object();Json m=Json::object();const char* sk=pick(skins);if(std::string(sk)!="null"||R(2))m.set("subsurface",Json::parse(std::string("[")+sk+"]")[size_t(0)]);lib.set("m",m);
  auto a=run([&]{return sorted(oldPatch(lib,"m",par));}),b=run([&]{return sorted(newPatch(lib,"m",par));});
  if(a[0]=='!'&&b[0]=='!'){a=b="!";}
  same("material",m.dump(-1)+" + "+par.dump(-1),a,b);}
 std::cout<<"material accepted "<<okc<<"\n";}

 for(int i=0;i<300000;++i){
  std::string k=pick(keys);std::string t=pick(texts);double v=R(40)==0?NAN:std::strtod(pick(nums),nullptr);
  auto b=[](bool x){return std::string(x?"=1":"=0");};
  same("lighting",k+" "+std::to_string(v),b(O::validLightingScalar(k,v)),b(N::validLightingScalar(k,v)));
  same("light",k+" "+std::to_string(v),b(O::validLightScalar(k,v)),b(N::validLightScalar(k,v)));
  same("lighttext",k+" "+t,b(O::validLightText(k,t)),b(N::validLightText(k,t)));
  same("lightflag",k,b(O::validLightBoolean(k)),b(N::validLightBoolean(k)));
  same("mat",k+" "+std::to_string(v),b(O::validStudioMaterialNumber(k,v)),b(N::validStudioMaterialNumber(k,v)));
  same("mattext",k+" "+t,b(O::validStudioMaterialText(k,t)),b(N::validStudioMaterialText(k,t)));
  same("matflag",k,b(O::validStudioMaterialBoolean(k)),b(N::validStudioMaterialBoolean(k)));
  same("preset",t,b(O::validStudioMaterialPreset(t)),b(N::validStudioMaterialPreset(t)));
  std::string nm;for(int j=R(70);j-->0;)nm+=R(30)?char("abzAZ09_-"[R(9)]):char(R(256));
  same("name",nm,b(O::validStudioFacialRigName(nm)),b(N::validStudioFacialRigName(nm)));
 }
 for(int i=0;i<60000;++i){
  Json p=Json::object();p.set("key",Json::string(pick(keys)));
  if(p.getStr("key")=="weather"&&R(4)){auto w=Json::object();for(auto f:{"time","clouds","storm"})w.set(f,R(8)?Json::number(R(100)/100.0):any());if(!R(8))w.set("x",num());p.set("value",w);}else if(R(20))p.set("value",any());
  same("mapLighting",p.dump(-1),run([&]{return O::studioMapLightingPatch(p).dump(-1);}),run([&]{return N::studioMapLightingPatch(p).dump(-1);}));
  Json v=p["value"];std::string k=p.getStr("key");
  same("lightProperty",p.dump(-1),run([&]{return std::to_string(O::validStudioLightProperty(k,v));}),run([&]{return std::to_string(N::validStudioLightProperty(k,v));}));
 }
 auto tex=[](const Json& g){if(g.str()=="guid1")return Json::string("content/textures/s_h.png");if(g.str()=="seed")return Json::string("../x");throw std::runtime_error("no guid");};
 for(int i=0;i<60000;++i){
  Json now;int steps=1+R(4);
  for(int s=0;s<steps;++s){
   Json patch=Json::object();for(int j=1+R(4)*(R(3)==0);j-->0;){std::string k=pick(macro);Json v=k=="mode"&&R(8)?Json::string(pick((const char*const[]){"off","normal","normalHeight","granular"})):k=="heightTexture"&&R(4)?Json::string(pick((const char*const[]){"guid1","guid1","","seed"})):k=="tileMetres"&&R(4)?Json::string(pick((const char*const[]){"1,2","0.125,0.0001","0.5 , 3","1,2 ","1e-3,1"})):R(4)?num():any();patch.set(k,v);}
   auto a=run([&]{return O::mergeStudioMacroPatch(now,patch,tex).dump(-1);}),b=run([&]{return N::mergeStudioMacroPatch(now,patch,tex).dump(-1);});
   same("macro",now.dump(-1)+" + "+patch.dump(-1),a,b);
   if(a[0]=='=')now=Json::parse(a.substr(1));
  }
  if(!R(20)){Json odd=any();Json patch=Json::parse(R"({"mode":"normal"})");same("macro",odd.dump(-1),run([&]{return O::mergeStudioMacroPatch(odd,patch,tex).dump(-1);}),run([&]{return N::mergeStudioMacroPatch(odd,patch,tex).dump(-1);}));}
  Json lib=Json::object();for(int j=R(3);j-->0;){Json g=Json::object();g.set("seed",any());Json m=Json::object();m.set("grain",R(5)?g:any());Json mm=Json::object();mm.set("aiverseMacro",R(5)?m:any());lib.set("m"+std::to_string(j),R(5)?mm:any());}
  same("shown",lib.dump(-1),O::studioMacroLibraryForBrowser(lib).dump(-1),N::studioMacroLibraryForBrowser(lib).dump(-1));
 }
 const char* mk[]={"parameter","node","target","blend","gain","bias","halfLife"};const char* uk[]={"bone","op","target","knee","end","pole","source","weight","weightParameter","axis","min","max"};
 const char* ops[]={"aim","copy","twoBoneIK","limit","fullBodyIK","x"};
 for(int i=0;i<100000;++i){
  Json d=Json::object();d.set("version",R(30)?Json::number(int64_t(1)):any());
  Json ms=Json::array();for(int j=R(4);j-->0;){Json m=Json::object();for(auto k:mk){int c=&k-mk;if(c<3)m.set(k,R(40)?Json::string("n"+std::to_string(R(9))):any());else if(!R(4))m.set(k,R(8)?(c==3?Json::string(R(2)?"override":"additive"):Json::number(R(9)/8.0)):any());}ms.push(R(40)?m:any());}
  Json us=Json::array();for(int j=R(4);j-->0;){Json u=Json::object();for(auto k:uk){int c=&k-uk;if(c==0)u.set(k,R(40)?Json::string("b"):any());else if(c==1)u.set(k,Json::string(pick(ops)));else if(R(3)){if(R(20)==0)u.set(k,any());else if(c<7||c==8)u.set(k,Json::string("t"));else if(c==7)u.set(k,Json::number(R(9)/8.0));else{auto a=Json::array();for(int z=0;z<3;++z)a.push(num());u.set(k,a);}}}us.push(R(40)?u:any());}
  d.set("morphs",R(40)?ms:any());if(R(5))d.set("rig",R(40)?us:any());if(!R(300)){d.set("big",Json::string(std::string(size_t(131000-d.dump(-1).size()+R(100)),'x')));}
  Json q=R(100)?d:any();
  std::string ea,eb;bool a=O::validStudioFacialRigDraft(q,&ea),b=N::validStudioFacialRigDraft(q,&eb);
  same("rig",q.dump(-1).substr(0,900),(a?"=":"!")+ea,(b?"=":"!")+eb);
 }
 std::cout<<total<<" compared, "<<okc<<" accepted, "<<bad<<" differ\n";for(auto&[k,n]:diffs)std::cout<<k<<" "<<n<<"\n";
}
