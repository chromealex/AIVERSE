#include "apps/studio-native/StudioAssetCatalog.h"
#include <fstream>
#include <iostream>
#include <random>
#include <regex>
using namespace nemi;using namespace nemi::studio;namespace fs=std::filesystem;
static std::mt19937 g(4);static int r(int n){return int(g()%unsigned(n));}
int main(int,char** v){const fs::path p=v[1];fs::remove_all(p);fs::create_directories(p/"content/sub");auto wr=[&](fs::path f,std::string s){std::ofstream(p/"content"/f)<<s;};
 std::map<std::string,std::string> ids;int n=0;auto say=[&](std::string s){for(auto&[k,x]:ids)for(size_t i;(i=s.find(k))!=std::string::npos;)s.replace(i,32,x);for(size_t i;(i=s.find(p.string()))!=std::string::npos;)s.replace(i,p.string().size(),"P");std::cout<<s<<"\n";};
 for(auto f:{"a.png","b.glb","c.wav","d.json","sub/e.png",".aiverse-save-1","x.aiverse-tmp"})wr(f,"x");
 auto all=[&](StudioAssetCatalog& c){for(auto&e:c.all()){if(!ids.count(e.guid)){ids[e.guid]="G"+std::to_string(n);++n;}}for(auto&e:c.all())say(e.guid+" "+e.path+" "+e.importer+" "+std::to_string(e.bytes)+" "+e.settings.dump(-1));};
 {StudioAssetCatalog c(p);c.rebuild();all(c);std::vector<std::string> gs;for(auto&e:c.all())gs.push_back(e.guid);
 const char* keys[]={"sRGB","mipmaps","mipmaps","metalFormat","vulkanFormat","glesFormat","maxSize","quality","compression","generateLODs"};const char* vals[]={"true","false","1024","2","\"auto\"","\"linear\"","\"bc7\"","\"astc\"","\"etc2\"","null","0.5"};
 for(int i=0;i<1200;++i){auto id=gs[r(int(gs.size()))];auto k=keys[r(10)];auto x=vals[r(11)];try{std::vector<editor::ProjectFileEdit> staged;auto e=c.patchSettings(id,k,Json::parse(x),nullptr,r(3)?nullptr:&staged);say(std::string("set ")+k+" "+x+" "+e.path+e.settings.dump(-1)+(staged.empty()?"":staged[0].after));if(!staged.empty()&&r(2)){auto w=c.applyMetadataEdit(staged[0]);say("apply "+w.settings.dump(-1));auto back=staged[0];std::swap(back.before,back.after);if(r(2))back.after=std::regex_replace(back.after,std::regex("schemaVersion"),"schema");w=c.applyMetadataEdit(back);say("back "+w.settings.dump(-1));}}catch(const std::exception&e){say(std::string("!")+k+x+e.what());}}
 all(c);}
 for(int i=0;i<4;++i){std::string t=i==0?"{\"guid\":\"zz\"}":i==1?"{\"guid\":\"0123456789abcdef0123456789abcdef\",\"importer\":\"model\"}":i==2?"{\"guid\":\"0123456789abcdef0123456789abcdef\",\"importer\":\"texture\",\"settings\":3}":"{\"guid\":\"0123456789abcdef0123456789abcdef\",\"importer\":\"texture\",\"settings\":{}}";wr("a.png.meta",t);try{StudioAssetCatalog c(p);c.rebuild();all(c);}catch(const std::exception&e){say(std::string("!")+e.what());}}
 for(auto&e:fs::recursive_directory_iterator(p/"content"))if(e.is_regular_file()&&e.path().extension()==".meta"){std::ifstream in(e.path());std::string s((std::istreambuf_iterator<char>(in)),{});say(e.path().string()+s);}
}
