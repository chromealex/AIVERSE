#include "apps/studio-native/StudioAssetUsage.h"
#include "apps/studio-native/StudioContentDirectory.h"
#include "apps/studio-native/StudioPreviewAssetVersions.h"
#include "engine/fledge/Call.h"
#include <iostream>
#include <random>
typedef struct{void(*fn)(void*,int32_t);void*ctx;}Step33;
extern "C"{fl_str try33_lists(fl_str,fl_arr_str,fl_arr_str);fl_str try33_versions(fl_str,fl_arr_str,Step33);const char*try33_error(void);}
using namespace nemi;using namespace nemi::studio;using S=std::string;namespace fs=std::filesystem;
static std::mt19937_64 rng;static int n(int k){return int(rng()%uint64_t(k));}static S one(std::initializer_list<const char*> l){return *(l.begin()+n(int(l.size())));}
static std::map<S,long> kinds;static long differ=0;static S root;
static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
static void put(const S&p,const S&s){std::ofstream(p,std::ios::binary)<<s;}
static S name(){return one({"a","b","tank","Tank 2","ж",".hidden"})+(n(6)?one({".json",".lua",".gltf",".GLTF",".png",".meta",".cpp",".rml",".nemi",".txt",".aiverse-tmp",".toml"}):"");}
static S text(){S s;int k=n(12);while(k--)s+=one({"content/","a.png","\"uri\":\"","\"uri\" : \"b.bin\"","\"","\n"," ","content/a/tank.gltf","xcontent/b.png","content/b.png,","data:x","../","\t  ","tank.json","line",")"});return s;}
static void fill(const S&dir,int deep){int k=n(6);while(k--){S p=dir+"/"+(n(3)||deep>3?name():one({"a","b","content",".git","Builds","dist",".nemi",".aiverse","node_modules",".aiverse-save-1","logs",".aiverse-cache"}));if(fs::exists(fs::symlink_status(p)))continue;int q=n(20);if(q==0){std::error_code e;fs::create_symlink(root+"/content",p,e);}else if(q==1){std::error_code e;fs::create_symlink(root+"/gone",p,e);}else if(q<9&&deep<4){fs::create_directory(p);fill(p,deep+1);}else put(p,text());}}
static std::vector<S> names_;static void step(void*,int32_t i);
static void lists(){fs::remove_all(root);fs::create_directories(root);if(n(12))fs::create_directory(root+"/content");else if(n(2))put(root+"/content","x");else if(n(3)){fs::create_directory(root+"/real");fs::create_directory_symlink(root+"/real",root+"/content");}
 fill(root,0);if(fs::is_directory(fs::symlink_status(root+"/content")))fill(root+"/content",0);
 S a;auto L=[&](const S&s){a+=(a.empty()?"":"\n")+s;};
 std::vector<S> want{"content/b.png","tank.json","","content/a/tank.gltf"},paths{"b.png","a/tank.gltf","a.png"};
 // Fledge first: both make the folder content if it is not there.
 bool had=fs::exists(fs::symlink_status(root+"/content"));std::vector<fl_str> w,p;for(auto&x:want)w.push_back(g(x));for(auto&x:paths)p.push_back(g(x));fl_str out=try33_lists(g(root),{w.data(),int64_t(w.size())},{p.data(),int64_t(p.size())});S b=try33_error()?S("!! ")+try33_error():S(out.ptr,size_t(out.len));if(!had)fs::remove(root+"/content");
 try{for(auto&x:studioContentFiles(root)){L(x.path+" "+std::to_string(x.bytes));++kinds["assets"];}}catch(std::exception&x){L(S("!")+x.what());++kinds[x.what()];}
 auto all=studioProjectTextFiles(root);std::sort(all.begin(),all.end(),[](auto&x,auto&y){return x.path<y.path;});for(auto&t:all){L("text "+t.path+" "+std::to_string(t.text.size()));++kinds["texts"];}
 for(auto&x:studioNamedContent(all)){L("named "+x);++kinds["names"];}
 for(auto&q:paths){const Json mm=studioAssetMentions(all,q);for(auto&r:mm.items()){L("line "+q+" "+r["file"].str()+" "+std::to_string(int(r["line"].toDouble()))+" "+r["text"].str());++kinds["lines"];}}
 auto s=studioRecoveryTextScan(root,want);L("scan "+std::to_string(s.visited)+" "+std::to_string(s.scanned)+" "+std::to_string(s.skipped)+" "+(s.truncated?"true":"false"));std::vector<S> m;for(auto&r:s.mentions.items())m.push_back(r["file"].str()+" "+r["reference"].str());std::sort(m.begin(),m.end());for(auto&x:m){L(x);++kinds["mentions"];}
 if(a!=b&&++differ<5){size_t i=0;while(i<a.size()&&i<b.size()&&a[i]==b[i])++i;size_t z=i>150?i-150:0;std::cout<<"differ\n A "<<a.substr(z,300)<<"\n B "<<b.substr(z,300)<<"\n";}}
static StudioPreviewAssetVersions* old_;static S olds;static size_t at_;
static void step(void*,int32_t i){S p=root+"/v/"+one({"a.json","d/b.png","d","later.json"});int k=n(24);if(k==0)put(p.ends_with("/d")?p+"/b.png":p,S(size_t(n(40)),'x'));if(k==1&&!p.ends_with("/d"))fs::remove(p);if(k==2){fs::remove_all(root+"/v/d");fs::create_directory(root+"/v/d");}if(k==3){fs::remove_all(root+"/v/d");fs::create_directory_symlink(root+"/v",root+"/v/d");}
 bool o=old_->observe(root+"/v",names_[size_t(i)]);bool c=old_->current();kinds[o?"seen":"not seen"]++;kinds[c?"current":"stale"]++;olds+=(i?" ":"")+S(o?"true":"false")+(c?"true":"false")+std::to_string(old_->size());}
static void versions(){fs::remove_all(root);fs::create_directories(root+"/v/d");put(root+"/v/a.json","1");put(root+"/v/d/b.png","2");StudioPreviewAssetVersions v;old_=&v;olds.clear();names_.clear();for(int i=0;i<30;++i)names_.push_back(n(12)?one({"a.json","d/b.png","d//b.png","later.json","d/none.png","none/x"}):one({"","../a","d","d/","/a","a:b","d\\b.png","./a.json"}));std::vector<fl_str> t;for(auto&x:names_)t.push_back(g(x));S base=root+"/v";fl_str out=try33_versions(g(base),{t.data(),int64_t(t.size())},{step,nullptr});S b(out.ptr,size_t(out.len));if(b!=olds&&++differ<5)std::cout<<"differ versions\n A "<<olds<<"\n B "<<b<<"\n";}
int main(int c,char**v){(void)c;rng.seed(uint64_t(atoi(v[2])));root=(fs::temp_directory_path()/("cmp33_"+S(v[2]))).string();for(int i=0;i<atoi(v[1]);++i){lists();versions();}fs::remove_all(root);for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<v[1]<<" rounds, "<<differ<<" differ\n";}
