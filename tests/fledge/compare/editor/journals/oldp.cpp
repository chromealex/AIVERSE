#include "engine/data/Json.h"
#include "apps/studio-native/StudioMaterialPublicationJournal.h"
#include "apps/editor/fledge/Replays.h"
#include <iostream>
#include <memory>
namespace nemi::studio{bool studioValidGuid(const std::string&g){if(g.size()!=32)return false;for(char c:g)if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')))return false;return true;}
std::filesystem::path studioMetaPath(const std::filesystem::path&s){return std::filesystem::path(s.string()+".meta");}}
static std::string dg(const std::string&b){nemi::pack::Sha256 h;h.update(b.data(),b.size());auto x=h.finish();return nemi::pack::toHex(x.data(),4);}
using namespace nemi;using namespace nemi::studio;namespace fs=std::filesystem;
int main(int c,char**v){std::ifstream in(v[1]);std::string l;int n=0;
 while(std::getline(in,l)){const auto j=Json::parse(l);fs::path r=fs::path(v[2])/std::to_string(n)/"p";std::cout<<"== "<<n++<<"\n";
  using T=StudioMaterialPublicationJournal;std::unique_ptr<T> Q;
  for(auto&o:j["ops"].items()){const auto k=o[size_t(0)].str();std::string a="ok";auto id=[&]{return o[1].str();};
   auto sorted=[](const Json&x){std::vector<std::string> v;for(auto&y:x.items())v.push_back(y.dump(-1));std::sort(v.begin(),v.end());std::string s;for(auto&y:v)s+=y+";";return s;};
   try{ if(k=="inspect")a=sorted(T::inspect(r)); else if(k=="quarantined")a=sorted(T::inspectQuarantine(r));
    else if(k=="quarantine")a=T::quarantineIsolated(r,id()); else if(k=="restore")T::restoreQuarantine(r,id());
    else if(k=="finalize")T::finalize(r,id()); else if(k=="recipe_of")a=T::retryRecipe(r,id()).dump(-1);
    else if(k=="preview"){auto x=T::rollbackPreview(r,id(),o[2],o[3]);a=sorted(x["blockers"]);x.set("blockers",Json::string(""));a+=x.dump(-1);}
    else if(k=="rollback")T::rollbackEmpty(r,id(),o[2],o[3]); else if(k=="meta")T::restoreMissingMetadata(r,id(),o[2].str());
    else if(k=="touch"){if(fs::is_regular_file(r/id())){std::ofstream(r/id(),std::ios::binary)<<"{\"a\":1}";}}
    else if(k=="begin"){Q.reset();Q=std::make_unique<T>(r,id(),o[2].boolean());} else if(!Q)a="-";
    else if(k=="recipe")Q->recipe(o[1]); else if(k=="candidate")Q->candidate(o[1]); else if(k=="assets")Q->assets(o[1]); else if(k=="exposure")Q->beginExposure(); else if(k=="finish")Q->finish();
   }catch(const std::exception&e){a=std::string("! ")+e.what();}
   std::cout<<k<<" "<<a<<"\n";
   std::vector<std::string> t;for(auto&e:fs::recursive_directory_iterator(r)){auto p=e.path().lexically_relative(r).string();if(p.ends_with(".lock"))continue;
     if(e.is_symlink()){t.push_back(p+" link");continue;}if(e.is_directory()){continue;}
     std::string b;{std::ifstream q(e.path(),std::ios::binary);b.assign(std::istreambuf_iterator<char>(q),{});}
     t.push_back(p+" "+std::to_string(b.size())+" "+dg(b.substr(0,100000)));}
   std::sort(t.begin(),t.end());for(auto&x:t)std::cout<<"  "<<x<<"\n";
  }}}
