#include "try_spine.h"
#include "tests/fledge/trace_device.h"
#include "engine/spine/SpineRender.h"
#include "engine/platform/Platform.h"
#include "engine/render/TextureCache.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/flat_quads.h"
#include <random>
#include <bit>
#include <chrono>
#include <fstream>
#include <sstream>
using namespace nemi;using namespace nemi::spine;
struct Dev:TraceDevice{};std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}bool one(int n){return k(1,n)==1;}
std::string J,At;int files,T;
namespace nemi::platform{bool readContentFile(const std::string&p,std::string&o){if(p=="a/f.json"&&files&1){o=J;return true;}if((files&2)&&(p==(files&8?"a/f.atlas":"a/f.atlas.txt")||p=="b/x.at")){o=At;return true;}return false;}}
namespace nemi::render{TextureRef TextureCache::resolve(const std::string&p,bool,const std::string&,bool){TextureRef x;x.tex={uint32_t(p.size()*T)};return x;}}
std::string lg;void put(const std::string&s){lg+=s+"\n";}std::string S(long x){return std::to_string(x);}long bits(float f){return std::bit_cast<uint32_t>(f);}
std::string oldRun(float scale,const std::vector<double>&c,gfx::Device&d){lg.clear();SpineAsset a;try{a=loadSpineAsset("a/f.json",files&4?"b/x.at":"",scale);}catch(const std::exception&e){return e.what();}
 for(auto&w:a.data->warnings)put(w);for(auto&p:a.pagePaths)put(p);SpinePlayback p=makePlayback(a);SpineRenderer R;if(!R.init(d)){R.shutdown();return "no card";}render::TextureCache tc;auto&m_=a.data->animations;const int n=int(m_.size());
 for(size_t i=0;i<c.size()/5;++i){int op=int(c[5*i]),t=int(c[5*i+1]),m=int(c[5*i+2]);bool on=c[5*i+3]!=0;float x=float(c[5*i+4]);std::string name=m<n?m_[m]:"gone";
  auto L=[&](const TrackEvent&e){int mo=int(&e.animation-&m_[0]);put("e"+S(e.type)+" "+S(e.track)+" "+S(mo)+" "+S(e.mark?e.mark-&a.data->marks[0]:-1));};auto&st=p.tracks;auto&po=p.pose;
  if(op==0){stepPlayback(p,x,L);put(S(p.list.vertices.size())+" "+S(p.list.indices.size())+" "+S(p.list.batches.size()));}
  else if(op==1){if(!st.setAnimation(t,name,on,L))put("no");}else if(op==2)put(st.addAnimation(t,name,on,x)?"added":"no");else if(op==3)st.setEmptyAnimation(t,x,L);else if(op==4)st.clearTrack(t);
  else if(op==5)put(std::string("skin ")+(po.setSkin(m<int(a.data->skins.size())?a.data->skins[m]:"gone")?"true":"false"));else if(op==6)st.setMix(name,t<n&&t>=0?m_[t]:"gone",x);
  else if(op==7){put(st.current(t)+" "+(st.finished(t)?"true":"false"));auto b=po.bounds();put(S(bits(b[0]))+" "+S(bits(b[1]))+" "+S(bits(b[2]))+" "+S(bits(b[3])));}
  else if(op==8)st.clearTracks();else if(op==9)st.timeScale=x;else{T=t;float to[16];for(int j=0;j<16;++j)to[j]=x*float(j);drawSkeleton(d,R,tc,p,to,on,x);put("calls "+S(R.drawCalls()));}}
 R.shutdown();if(!lg.empty())lg.pop_back();return lg;}
std::string file(const char*n){std::ifstream f(std::string("@REPO@/tests/data/spine/")+n);std::stringstream s;s<<f.rdbuf();return s.str();}
int main(int c,char**a){std::string js[]={file("mini.json"),file("rig_small.json"),file("rig_middle.json"),file("rig_large.json")},at[]={file("mini.atlas"),file("rigs.atlas")};int bad=0,seed=0,big=0;long calls=0;double to=0,tn=0;using C=std::chrono::steady_clock;std::map<std::string,int>seen;
 for(int s=atoi(a[1]);s<atoi(a[2]);++s){r.seed(s);int w=k(0,30)?k(0,2):3;J=js[w];At=at[w?1:0];if(one(60))At=at[w?0:1];if(one(40))J.erase(k(0,int(J.size())-1),k(1,3));files=one(20)?k(0,15):3|k(0,3)*4;float scale=one(3)?.5f:1;
  std::vector<double>q;int n=k(1,60);for(int i=0;i<n;++i){int op=one(2)?0:one(2)?10:k(1,9);q.push_back(op);q.push_back(op==10?!one(20):one(30)?k(-1,17):k(0,2));q.push_back(k(0,8));q.push_back(k(0,1));double v[]={1/60.,1/30.,.1,.5,0,1.3};q.push_back(op==9?k(0,3):op==2&&one(3)?-.2:v[k(0,5)]);}
  Dev A,B;A.dice=B.dice=s*77;A.fails=B.fails=one(8)?k(1,200):0;auto t0=C::now();auto x=oldRun(scale,q,A);auto t1=C::now();std::string y;{gfx::DeviceDoor door(B);const char*sh[]={render::flat_quads::spine::kVertex,render::flat_quads::spine::kFragment,render::flat_quads::spine::kMetal};fl_str t[3];for(int i=0;i<3;++i)t[i]={sh[i],(int64_t)strlen(sh[i])};fl_str out{};
   int rc=try_spine_run(door.door(),{J.data(),(int64_t)J.size()},{At.data(),(int64_t)At.size()},scale,files,{t,3},{q.data(),(int64_t)q.size()},&out);y=rc?std::string("RC ")+try_spine_error():std::string(out.ptr,out.len);}auto t2=C::now();to+=(t1-t0).count();tn+=(t2-t1).count();calls+=A.calls;
  if(x.compare(0,6,"spine:")==0)++seen[x.substr(0,60)];
  if(x!=y||A.hash!=B.hash){if(++bad<=3){size_t p=0;while(p<x.size()&&p<y.size()&&x[p]==y[p])++p;size_t e=x.rfind('\n',p?p-1:0);e=e==x.npos?0:e;printf("seed %d calls %llu %llu rig %d\nOLD %s\nNEW %s\n",s,(long long)A.calls,(long long)B.calls,w,x.substr(e,200).c_str(),y.substr(std::min(e,y.size()),200).c_str());}}}
 printf("%d differ, %ld calls, old %.1f new %.1f ms\n",bad,calls,to/1e6,tn/1e6);if(c>3)for(auto&[k,n]:seen)printf("%5d %s\n",n,k.c_str());}
