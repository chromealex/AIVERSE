#include "apps/editor/core/ProjectDocumentJournal.h"
#include "engine/data/Json.h"
#include "apps/studio-native/StudioMoveJournal.h"
#include <iostream>
#include <memory>
using namespace nemi;using namespace nemi::editor;namespace fs=std::filesystem;
int main(int c,char**v){std::ifstream in(v[1]);std::string l;int n=0;
 while(std::getline(in,l)){const auto j=Json::parse(l);fs::path r=fs::path(v[2])/std::to_string(n)/"p";std::cout<<"== "<<n++<<"\n";
  
  for(auto&o:j["ops"].items()){const auto k=o[size_t(0)].str();std::string a="ok";
   auto hex=[](const std::string& t){std::string r;for(size_t i=0;i+1<t.size();i+=2)r+=char(std::stoi(t.substr(i,2),nullptr,16));return r;};
   using namespace nemi::studio;const auto R0=fs::canonical(r);
   auto edits=[&](const Json& a,bool full){std::vector<ProjectFileEdit> e;for(auto&x:a.items()){ProjectFileEdit y;y.path=full?R0/x[size_t(0)].str():fs::path(x[size_t(0)].str());y.before=hex(x[1].str());y.after=hex(x[2].str());y.tailDigest=x[3].str();y.tailBytes=uint64_t(x[4].integer(0));e.push_back(y);}return e;};
   StudioMoveJournal J(R0);
   try{ if(k=="begin"){std::vector<StudioMoveJournalOperation> m;for(auto&x:o[1].items()){StudioMoveJournalOperation y;y.from=x[size_t(0)].str();y.to=x[1].str();y.digest=x[2].str();m.push_back(y);}const auto q=o[2].integer(0);J.begin(m,q>0,q==2,edits(o[3],false));}
    else if(k=="links")J.applyResources(edits(o[1],true)); else if(k=="commit")J.commit(); else if(k=="recover")StudioMoveJournal::recover(R0);
    else if(k=="mv"){std::error_code e;if(!fs::exists(r/o[2].str()))fs::rename(r/o[1].str(),r/o[2].str(),e);}
    else if(k=="write"){std::ofstream(r/o[1].str(),std::ios::binary)<<hex(o[2].str());}
    else if(k=="rm"){std::error_code e;fs::remove_all(r/o[1].str(),e);}
    else if(k=="link"){std::error_code e;fs::remove_all(r/o[1].str(),e);fs::create_symlink(R0/o[2].str(),r/o[1].str(),e);}
   }catch(const std::exception&e){a=std::string("! ")+e.what();}
   std::cout<<k<<" "<<a<<"\n";
   std::vector<std::string> t;for(auto&e:fs::recursive_directory_iterator(r)){auto p=e.path().lexically_relative(r).string();if(p.ends_with(".lock"))continue;
     if(e.is_symlink()){t.push_back(p+" link");continue;}if(e.is_directory()){continue;}
     std::string b;{std::ifstream q(e.path(),std::ios::binary);b.assign(std::istreambuf_iterator<char>(q),{});}
     char m[16];snprintf(m,16,"%o",unsigned(e.status().permissions()));bool own=p.find("document-journal/")!=std::string::npos;t.push_back(p+" "+(own?std::string():std::string(m))+" "+project_file_detail::digest(b).substr(0,8));}
   std::sort(t.begin(),t.end());for(auto&x:t)std::cout<<"  "<<x<<"\n";
  }}}
