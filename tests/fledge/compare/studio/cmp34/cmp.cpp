#include "apps/studio-native/StudioPlaceGroup.h"
#include "engine/fledge/Call.h"
#include <iostream>
#include <map>
#include <set>
#include <random>
typedef struct{int32_t(*fn)(void*);void*ctx;}FnCode;typedef struct{void(*fn)(void*,fl_str);void*ctx;}FnStr;typedef struct{void(*fn)(void*,int32_t);void*ctx;}FnStep;
extern "C"{fl_str try34_group(fl_str,fl_arr_int,fl_arr_str,fl_arr_f64,FnCode,FnStr,FnStep);const char*try34_error(void);}
using namespace nemi;using namespace nemi::studio;using S=std::string;namespace fs=std::filesystem;
static std::mt19937_64 rng;static int n(int k){return int(rng()%uint64_t(k));}static S one(std::initializer_list<const char*> l){return *(l.begin()+n(int(l.size())));}
static std::map<S,long> kinds;static long differ=0;static S root;static void put(const S&p,const S&s){std::ofstream(p,std::ios::binary)<<s;}
struct Op{int v[5];S extra;double now;S file,text;int code;};
static std::vector<Op> ops;static StudioPlaceGroup* old_;static S A,mineOld,mineNew;static int code_=-1;
static void step(void*,int32_t i){auto&o=ops[size_t(i)];code_=o.code;
 if(!o.file.empty())for(auto*d:{&mineOld,&mineNew})if(!d->empty()&&fs::exists(*d)){if(o.text=="-")fs::remove(*d+"/"+o.file);else put(*d+"/"+o.file,o.text);}
 S said;auto&g=*old_;auto id=std::to_string(o.v[1]);try{switch(o.v[0]){
  case 0:g.start(o.v[2]==1?root+"/none":o.v[2]==2?S("player"):root+"/player",o.now,[&](const fs::path&,const std::vector<S>&a)->StudioPlaceGroup::Exit{mineOld=a[4];if(o.v[4]==0)return {};return []()->std::optional<int>{if(code_<0)return {};return code_;};},root,o.extra,o.v[3]?"L":"");++kinds["started"];break;
  case 1:g.stop(id);break;case 2:g.reconnect(id,o.now);++kinds["reconnected"];break;case 3:g.simulate(id,o.extra,o.v[2]);++kinds["simulated"];break;case 4:g.tick(o.now);break;
  case 5:{auto y=g.network();if(y){said=y->dump(-1);++kinds["network"];}break;}case 6:for(auto&x:g.scenes(root))said+=(said.empty()?"":",")+x;break;case 7:g.shutdown();break;}}catch(std::exception&e){said=S("!")+e.what();++kinds[said];}
 S files;if(!mineOld.empty()&&fs::exists(mineOld)&&g.state()!="idle"&&g.state()!="failed"){std::set<S> l;for(auto&x:fs::directory_iterator(mineOld))l.insert(x.path().filename().string());for(auto&x:l){std::ifstream f(mineOld+"/"+x);S t((std::istreambuf_iterator<char>(f)),{});for(auto&c:t)if(c=='\n')c=';';files+=x+"="+t.substr(0,90)+",";}}
 kinds["state "+g.state()]++;A+=(i?"\n":"")+said+" "+g.state()+" "+g.generation()+" "+std::to_string(g.port())+" "+g.sceneName()+" "+g.sourceLifetime()+" "+g.error()+" "+files;}
int main(int,char**v){rng.seed(uint64_t(atoi(v[2])));root=(fs::temp_directory_path()/("cmp34_"+S(v[2]))).string();
 for(int r=0;r<atoi(v[1]);++r){fs::remove_all(root);fs::create_directories(root+"/place");put(root+"/player","");if(n(20))put(root+"/scene.json","{}");put(root+"/place/a.json","{}");put(root+"/place/b c.json","{}");put(root+"/place/.json","{}");put(root+"/place/x.txt","");fs::create_symlink(root+"/scene.json",root+"/place/l.json");fs::create_directory(root+"/place/d.json");
  if(!n(15)){fs::rename(root+"/place",root+"/p2");fs::create_directory_symlink(root+"/p2",root+"/place");}
  ops.clear();double now=0;int gen=0;std::vector<int> f;std::vector<fl_str> e;std::vector<double> t;
  int phase=0;for(int i=0;i<60;++i){now+=n(8)?double(n(5))/8:n(6)?1:70;Op o{};o.now=now;o.code=phase==2?(n(3)?0:n(3)):n(60)?-1:n(3);int k=n(100);auto set=[&](int a,int b=0,int c=0,int d=0,int x=0){int z[5]{a,b,c,d,x};std::copy(z,z+5,o.v);};int id=n(15)?gen:n(4);
   if(phase==0||k<3){set(0,0,n(12)?0:n(3),n(15),n(15));o.extra=n(2)?"":one({"a.json","b c.json","l.json","d.json",".json","../a.json"});++gen;phase=1;}
   else if(k<6)set(6);else if(k<9){set(1,id);phase=2;}else if(k<13)set(2,id);else if(k<25){set(3,id,n(12)?n(3):n(6)-2);o.extra=n(10)?one({"off","lan","wifi","4g","3g","bad"}):one({"","5g"});}
   else if(k<40)set(5);else if(k==40)set(7);else set(4);
   if(phase==2&&!n(6))phase=0;
   int q=n(14);if(q<3){o.file="ready";o.text=n(8)?one({"4000\n","65535"," 80 \n"}):one({"","0","65536","12x","1 2","-5","-"});}else if(q==3){o.file="reconnect";o.text="-";}else if(q==4&&!n(6)){o.file="error";o.text="secret";}else if(q<8){o.file="network";o.text=one({"1 7 1500 0 0\n","2 7 1500 0 0\n","1 9 250 3 0\n","2\n","xx","1 7 1500 0 0"});if(!n(9))o.text=S(size_t(510+n(5)),'2');}else if(q==8&&!n(3)){o.file=one({"profile.tmp","other"});o.text=n(2)?"x":"-";}
   ops.push_back(o);}
  // How many starts succeed decides the number of the group; the ids are only guesses.
  std::vector<S> keep;for(auto&o:ops){f.insert(f.end(),o.v,o.v+5);t.push_back(o.now);e.push_back({o.extra.data(),int64_t(o.extra.size())});}
  StudioPlaceGroup g;old_=&g;A.clear();mineOld.clear();mineNew.clear();code_=-1;
  fl_str out=try34_group({root.data(),int64_t(root.size())},{f.data(),int64_t(f.size())},{e.data(),int64_t(e.size())},{t.data(),int64_t(t.size())},{[](void*)->int32_t{return code_;},nullptr},{[](void*,fl_str s){mineNew=S(s.ptr,size_t(s.len));},nullptr},{step,nullptr});
  S B=try34_error()?S("!! ")+try34_error():S(out.ptr,size_t(out.len));if(A!=B&&++differ<4){size_t i=0;while(i<A.size()&&i<B.size()&&A[i]==B[i])++i;size_t z=i>250?i-250:0;std::cout<<"differ\n A "<<A.substr(z,420)<<"\n B "<<B.substr(z,420)<<"\n";}
  for(auto*d:{&mineOld,&mineNew})if(!d->empty())fs::remove_all(*d);}
 fs::remove_all(root);for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<v[1]<<" rounds, "<<differ<<" differ\n";}
