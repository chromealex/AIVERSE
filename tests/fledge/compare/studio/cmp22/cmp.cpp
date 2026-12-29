#include "old/SourceScopes.h"
#include "pulse_try.h"
#include <iostream>
#include <random>
#include <vector>
#include <cstring>
#include <sstream>
using namespace nemi::pulse;
static std::mt19937_64 rng(7);static int n(int k){return int(rng()%k);}static double u(){return std::uniform_real_distribution<>(0,1)(rng);}
static const std::vector<std::string> IDS={"sim","draw","k.1","bad/x","","rain","night","a","b","c","d","e","f.g","h-i","j_k",std::string(64,'a'),"economy","private.mod","q1","q2","x y"};
static std::string id(uint64_t i){return i<IDS.size()?IDS[i]:"k."+std::to_string(i);}
struct Step{uint64_t w[24]{};double r[24]{};};
static std::string norm(const std::string& s){std::string o;for(size_t i=0;i<s.size();){if(isdigit(s[i])||(s[i]=='-'&&i+1<s.size()&&isdigit(s[i+1])&&(i==0||strchr(":,[",s[i-1])))){if(i&&(isalnum(s[i-1])||s[i-1]=='.'||s[i-1]=='-'||s[i-1]=='_')){o+=s[i++];continue;}size_t j=i+1;while(j<s.size()&&strchr("0123456789.e+-",s[j]))++j;std::string t=s.substr(i,j-i);if(t.find_first_of(".e")!=t.npos||t.size()<16){char b[64];snprintf(b,sizeof b,"%.17g",strtod(t.c_str(),nullptr));o+=b;}else o+=t;i=j;}else o+=s[i++];}return o;}
static double ms(){switch(n(30)){case 0:return -1;case 1:return NAN;case 2:return INFINITY;case 3:return 1e308;case 4:return 0;case 5:return 1e17;default:return n(2)?n(60):u()*60;}}
int main(int c,char**v){
 const int N=atoi(v[1]);long cov[7]{},steps=0,bad=0,yes=0,bytes=0;
 for(int k=0;k<N;++k){
  std::vector<Step> S;std::string want;
  Recorder R;Frame F;std::unique_ptr<Frame> OF;std::unique_ptr<SourceScopes> O;
  static const std::string_view pub[]={"economy","sim","b"};
  uint64_t fr=0,ser=100;double sec=0;double thr=n(3)?20+n(60):0;
  auto say=[&](bool b){want+=b?'+':'-';yes+=b;};
  // owners are fed first to the old class through its public calls
  std::vector<std::array<uint64_t,3>> ow;std::vector<double> owms;
  auto dump=[&](Recorder& r){if(r.ready()){std::ostringstream o;r.writeJsonl(o);want+=o.str();}};
  const bool calm=n(8)==0;const int big=calm?700:80;
  auto step=[&](int op)->Step&{S.emplace_back();S.back().w[0]=op;++steps;return S.back();};
  for(int i=0;i<big;++i){
   if(i==0||n(60)==0){auto&s=step(0);uint64_t a=n(9)?n(30):n(3)?8192:UINT32_MAX,b=n(9)?n(9):9000;double t=calm?0:n(20)?thr:ms();s.w[1]=a;s.w[2]=b;s.r[0]=t;say(R.start({a,b,t}));}
   {step(1);F=Frame{};want+='-';}
   for(int q=n(n(9)?6:40);q--;){auto&s=step(2);s.w[1]=n(60);s.r[0]=ms();say(F.addScope(id(s.w[1]),s.r[0]));}
   for(int q=n(n(9)?3:12);q--;){auto&s=step(3);s.w[1]=n(60);say(F.addEvent(id(s.w[1])));}
   for(int q=n(n(5)?2:9);q--;){auto&s=step(4);s.w[1]=n(30)?n(3):3;s.w[2]=n(6);s.r[0]=ms();say(F.resources.add(ResourceKind(s.w[1]),uint16_t(s.w[2]),s.r[0]));}
   for(int q=0;q<3;++q)if(n(2)){auto&s=step(5);s.w[1]=q;s.w[2]=n(60);say((q==0?F.region:q==1?F.projectIdentity:F.mapIdentity).assign(id(s.w[2])));}
   if(n(3)==0){ // owners of this frame
     SourceScopes sc(F,pub);
     for(int q=n(9)?n(20):2200;q--;){auto&s=step(13);const int kd=n(5);s.w[1]=kd;s.w[2]=kd==0||kd==4?0:1+n(3);s.r[0]=n(4)?n(9):u()*9;std::string nm=id(n(130));s.w[3]=kd==0?0:kd==4?n(40):nemi::fnv1a64(nm);
       if(kd==4){sc.resource(uint16_t(s.w[3]),s.r[0]);}
       else if(kd==0){s.w[1]=1;s.w[2]=7;if(sc.admit())sc.function(SourceScopes::Kind::SimLua,s.w[3],7,s.r[0]);}
       else if(sc.admit())sc.function(SourceScopes::Kind(kd),s.w[3],int(s.w[2]),s.r[0]);
       want+='-';}
   }
   {step(14);want+='-';}
   {auto&s=step(6);fr+=n(20)?1+n(3):0;sec+=n(20)?u():-u()*.1;if(sec<0)sec=0;ser+=n(12)?1+n(2):0;
    F.frame=fr;F.seconds=sec;F.ms=n(30)?(n(2)?n(40):u()*40):ms();uint64_t kn=0;auto B=[&](int bit,int one){bool y=n(one)==0;if(y)kn|=bit;return y;};
    if(n(4)){kn|=1;F.serial=ser;}if(B(2,2))F.tick=n(999);if(B(4,2))F.bodyMs=n(30)?F.ms*u():ms();if(B(8,9))F.startup=true;if(n(3)){kn|=16;F.hasCamera=true;F.eye={u(),n(9)?u()*1e-7:NAN,n(9)*1.};if(F.eye[1]!=F.eye[1]&&n(3))F.eye[1]=2;F.yaw=n(40)?u():INFINITY;}
    if(B(32,9))F.callbackSerial=true;
    double p[13]{};uint64_t wd=0,hg=0;
    if(B(64,4)){OrbitPose o;for(auto&t:o.target)t=float(u()*9);o.distance=n(20)?float(u()*99):0;o.pitch=n(20)?float(u()*3-1.5):1.5712f;o.yaw=float(u());o.fovY=n(20)?float(.1+u()):.0005f;o.ortho=n(2);if(o.ortho)kn|=128;o.zNear=n(20)?.1f:1e-7f;o.zFar=n(20)?500:.05f;o.halfHeight=float(n(9));o.aspect=n(20)?float(u()):129.f;o.shift={float(u()),n(20)?0.f:17.f};o.width=n(20)?1920:-1;o.height=n(20)?1080:65537;
      float a[13]={o.target[0],o.target[1],o.target[2],o.distance,o.pitch,o.yaw,o.fovY,o.zNear,o.zFar,o.halfHeight,o.aspect,o.shift[0],o.shift[1]};for(int i=0;i<13;++i)p[i]=a[i];wd=uint64_t(int64_t(o.width));hg=o.height;F.pose=o;}
    if(B(256,9))F.routeFrame=n(99);if(B(512,4))F.shadows=n(30)?n(4):4;if(B(1024,4))F.postfx=n(30)?n(4):9;if(B(2048,4))F.lod=n(30)?float(.05+u()):n(2)?.04f:NAN;if(B(4096,4))F.textures=n(30)?1+n(3):0;
    if(B(8192,4)){double b=F.bodyMs?*F.bodyMs:0,rest=F.ms-b;double e=rest*u();F.pacing=Pacing{e,n(20)?rest-e:rest};}
    Streaming st{};if(B(16384,3)){st={uint64_t(n(9)),uint64_t(n(9)),rng()>>n(60),{}};if(n(2)){kn|=32768;st.gpuTextures=n(99);}F.streaming=st;}
    uint64_t mm[6]{};if(n(3)==0){MemorySample m;std::optional<uint64_t>*f[]={&m.processBytes,&m.availableBytes,&m.textureBytes,&m.bufferBytes,&m.unknownTextures,&m.unknownBuffers};for(int i=0;i<6;++i)if(n(2)){mm[i]=rng()>>(20+n(40));*f[i]=mm[i];kn|=uint64_t(65536)<<i;}F.memory=m;}
    s.w[1]=fr;s.w[2]=F.serial?ser:0;s.w[3]=F.tick?*F.tick:0;s.w[4]=kn;s.w[5]=F.routeFrame?*F.routeFrame:0;s.w[6]=F.shadows?*F.shadows:0;s.w[7]=F.postfx?*F.postfx:0;s.w[8]=F.textures?*F.textures:0;
    s.w[9]=st.pendingTypes;s.w[10]=st.pendingVariants;s.w[11]=st.stalls;s.w[12]=st.gpuTextures?*st.gpuTextures:0;for(int i=0;i<6;++i)s.w[13+i]=mm[i];s.w[19]=wd;s.w[20]=hg;
    s.r[0]=sec;s.r[1]=F.ms;s.r[2]=F.bodyMs?*F.bodyMs:0;for(int i=0;i<3;++i)s.r[3+i]=F.eye[i];s.r[6]=F.yaw;s.r[7]=F.lod?*F.lod:0;if(F.pacing){s.r[8]=F.pacing->endFrameMs;s.r[9]=F.pacing->nextFrameMs;}for(int i=0;i<13;++i)s.r[10+i]=p[i];want+='-';}
   if(!calm&&n(50)==0){step(8);say(R.mark());}
   {step(7);say(R.record(F));}
   if(n(3)==0){auto&s=step(9);s.w[1]=ser-n(6);s.r[0]=ms();say(R.recordGpu(s.w[1],s.r[0]));}
   if(n(40)==0){auto&s=step(12);s.w[1]=n(20);Recorder K;K.start({s.w[1],0,0});K.stop();bool y=R.snapshotTo(K);say(false);want.pop_back();if(y)dump(K);say(y);}
   if(!calm&&n(80)==0){step(10);R.stop();want+='-';}
  }
  step(10);R.stop();want+='-';step(11);dump(R);want+='-';
  std::vector<uint64_t> w;std::vector<double> r;for(auto&s:S){w.insert(w.end(),s.w,s.w+24);r.insert(r.end(),s.r,s.r+24);}
  std::string m(MemorySample::metric());
  auto got=try_run({w.data(),(int64_t)w.size()},{r.data(),(int64_t)r.size()},{m.data(),(int64_t)m.size()});
  for(auto q:{0,1,2,3,4,5,6})cov[q]+=want.find(((const char*[]){"frameHistory","memoryHistory","\"pose\"","manual","threshold","\"gpu\"","source_limit"})[q])!=want.npos;std::string a=norm(want),b=norm(std::string(got.ptr,got.len));bytes+=a.size();
  if(a!=b){if(++bad<4){size_t i=0;while(i<a.size()&&i<b.size()&&a[i]==b[i])++i;std::cout<<"at "<<i<<"\n old "<<a.substr(i>150?i-150:0,300)<<"\n new "<<b.substr(i>150?i-150:0,300)<<"\n";}}
 }
 for(long q:cov)std::cout<<q<<" ";std::cout<<"runs "<<N<<" steps "<<steps<<" yes "<<yes<<" bytes "<<bytes<<" differ "<<bad<<"\n";
}
