#include "apps/editor/core/ProjectDocumentJournal.h"
#include "engine/data/Json.h"
#include <iostream>
#include <memory>
using namespace nemi;using namespace nemi::editor;namespace fs=std::filesystem;
int main(int c,char**v){std::ifstream in(v[1]);std::string l;int n=0;
 while(std::getline(in,l)){const auto j=Json::parse(l);fs::path r=fs::path(v[2])/std::to_string(n)/"p";std::cout<<"== "<<n++<<"\n";
  std::unique_ptr<ProjectDocumentJournal> J;
  auto edits=[&](const Json& a){std::vector<ProjectFileEdit> e;const auto root=fs::canonical(r);for(auto&x:a.items()){ProjectFileEdit y;y.path=root.string()+"/"+x[size_t(0)].str();y.before=x[1].str();y.after=x[2].str();y.createOnly=x[3].dump()=="true";e.push_back(y);}return e;};
  for(auto&o:j["ops"].items()){const auto k=o[size_t(0)].str();std::string a="ok";
   try{ if(k=="open"){J.reset();J=std::make_unique<ProjectDocumentJournal>(r);}
    else if(k=="close")J.reset();
    else if(k=="apply")applyProjectFileEdits(r,edits(o[1]));
    else if(k=="recover_all")a=recoverProjectFileEdits(r)?"1":"0";
    else if(k=="write"){std::ofstream(r/o[1].str(),std::ios::binary)<<o[2].str();}
    else if(k=="rm"){std::error_code e;fs::remove_all(r/o[1].str(),e);}
    else if(k=="chmod"){std::error_code e;fs::permissions(r/o[1].str(),fs::perms(o[2].integer(0)),e);}
    else if(k=="link"){std::error_code e;fs::remove(r/o[1].str(),e);fs::create_symlink(o[2].str(),r/o[1].str(),e);}
    else if(!J)a="-";
    else if(k=="begin")a=J->begin(edits(o[1]))?"1":"0";
    else if(k=="publish")J->publish(size_t(o[1].integer(0)));
    else if(k=="commit")J->commit();
    else if(k=="recover")a=J->recover()?"1":"0";
   }catch(const std::exception&e){a=std::string("! ")+e.what();}
   std::cout<<k<<" "<<a<<"\n";
   std::vector<std::string> t;for(auto&e:fs::recursive_directory_iterator(r)){auto p=e.path().lexically_relative(r).string();if(p.ends_with(".lock"))continue;
     if(e.is_symlink()){t.push_back(p+" link");continue;}if(e.is_directory()){continue;}
     std::string b;{std::ifstream q(e.path(),std::ios::binary);b.assign(std::istreambuf_iterator<char>(q),{});}
     char m[16];snprintf(m,16,"%o",unsigned(e.status().permissions()));bool own=p.find("document-journal/")!=std::string::npos;t.push_back(p+" "+(own?std::string():std::string(m))+" "+project_file_detail::digest(b).substr(0,8));}
   std::sort(t.begin(),t.end());for(auto&x:t)std::cout<<"  "<<x<<"\n";
  }}}
