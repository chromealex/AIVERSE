#include "apps/editor/core/ProjectDocumentJournal.h"
#include "engine/data/Json.h"
#include "apps/editor/core/TexturePublicationJournal.h"
#include <iostream>
#include <memory>
using namespace nemi;using namespace nemi::editor;namespace fs=std::filesystem;
int main(int c,char**v){std::ifstream in(v[1]);std::string l;int n=0;
 while(std::getline(in,l)){const auto j=Json::parse(l);fs::path r=fs::path(v[2])/std::to_string(n)/"p";std::cout<<"== "<<n++<<"\n";
  std::unique_ptr<TexturePublicationJournal> Q;
  for(auto&o:j["ops"].items()){const auto k=o[size_t(0)].str();std::string a="ok";
   using T=TexturePublicationJournal;auto id=[&]{return o[1].str();};
   auto sorted=[](Json x){std::vector<std::string> v;for(auto&y:x.items())v.push_back(y.dump(-1));std::sort(v.begin(),v.end());std::string s;for(auto&y:v)s+=y+";";return s;};
   try{ if(k=="inspect")a=sorted(T::inspect(r)); else if(k=="quarantined")a=sorted(T::inspectQuarantine(r));
    else if(k=="quarantine")a=T::quarantine(r,id()); else if(k=="restore")a=T::restoreQuarantine(r,id());
    else if(k=="finalize")T::finalize(r,id()); else if(k=="resume")T::resume(r,id());
    else if(k=="begin"){Q.reset();Q=std::make_unique<T>(r,id(),o[2].str());} else if(!Q)a="-"; else if(k=="evidence")Q->evidence(o[1]); else if(k=="finish")Q->finish();
   }catch(const std::exception&e){a=std::string("! ")+e.what();}
   std::cout<<k<<" "<<a<<"\n";
   std::vector<std::string> t;for(auto&e:fs::recursive_directory_iterator(r)){auto p=e.path().lexically_relative(r).string();if(p.ends_with(".lock"))continue;
     if(e.is_symlink()){t.push_back(p+" link");continue;}if(e.is_directory()){continue;}
     std::string b;{std::ifstream q(e.path(),std::ios::binary);b.assign(std::istreambuf_iterator<char>(q),{});}
     char m[16];snprintf(m,16,"%o",unsigned(e.status().permissions()));bool own=p.find("document-journal/")!=std::string::npos;t.push_back(p+" "+(own?std::string():std::string(m))+" "+project_file_detail::digest(b).substr(0,8));}
   std::sort(t.begin(),t.end());for(auto&x:t)std::cout<<"  "<<x<<"\n";
  }}}
