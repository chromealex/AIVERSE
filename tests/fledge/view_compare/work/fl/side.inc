#include <cstring>
#include <chrono>
using namespace nemi; using namespace nemi::spectra::functional; using render::mat4; using render::float4;
namespace vol=nemi::spectra::volume;
static double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
#if OLD
#define WORTH(g,n) spatialIndexWorthwhile(g,n)
#else
#define WORTH(g,n) g.worthwhile
#endif
#if OLD
#define CG compileGpuProgramContinuous
#else
#define CG compileGpuProgram
#endif
static mat4 M(const float* v){mat4 m;memcpy(m.m,v,64);return m;}
extern "C" {
size_t N(size)(){return sizeof(Definition);}
int N(valid)(const Definition* d){return d->valid();}
// out: 512 parts*4, masks 48*4, then numbers
int N(pack)(const Definition* d,float t,float l,float* o){static GpuProgram p;if(!CG(*d,t,l,p))return -1;
 memcpy(o,p.parts.data(),p.count*128);memcpy(o+2048,p.masks.data(),p.maskCount*48);float* q=o+2048+192;
 memcpy(q,&p.transportOrigin,48);q+=12;*q++=p.lo.x;*q++=p.lo.y;*q++=p.lo.z;*q++=p.hi.x;*q++=p.hi.y;*q++=p.hi.z;*q++=p.minFeature;*q++=p.time;*q++=p.globalStrength;*q++=p.count;*q++=p.maskCount;*q++=p.globalMaskBits;*q++=p.detailLevel;return p.count;}
static Field F;
int N(field)(const Definition* d){return F.compile(*d);}
int N(sample)(const float* p,float t,float l,int filt,float* o){Sample s;
#if OLD
 bool ok=filt?F.sampleFiltered({p[0],p[1],p[2]},t,l,s):F.sampleContinuous({p[0],p[1],p[2]},t,l,s);
#else
 bool ok=F.sample({p[0],p[1],p[2]},t,l,s,filt?Field::Detail::Filtered:Field::Detail::Mixed);
#endif
 float v[9]={s.density,s.temperature,s.scatteringDensity,s.emission.x,s.emission.y,s.emission.z,s.velocity.x,s.velocity.y,s.velocity.z};memcpy(o,v,36);return ok;}
int N(march)(const float* r,float t,float l,int filt,int steps,const Lighting* L,float* o){vol::RayResult x;
#if OLD
 bool ok=F.marchContinuous({r[0],r[1],r[2]},{r[3],r[4],r[5]},r[6],r[7],t,l,steps,2.5f,x,*L,filt);
#else
 bool ok=F.march({r[0],r[1],r[2]},{r[3],r[4],r[5]},r[6],r[7],t,l,steps,2.5f,x,*L,filt?Field::Detail::Filtered:Field::Detail::Mixed);
#endif
 o[0]=x.radiance.x;o[1]=x.radiance.y;o[2]=x.radiance.z;o[3]=x.alpha;o[4]=x.steps;return ok;}
int N(plan)(const Definition* d,float t,float l,const float* r,int steps,int hot,int exact,float* o){GpuProgram p;if(!CG(*d,t,l,p))return -1;RayPlan q;
#if OLD
 bool ok=exact?planRay(p,{r[0],r[1],r[2]},{r[3],r[4],r[5]},r[6],r[7],steps,hot,q):planRayBins(p,{r[0],r[1],r[2]},{r[3],r[4],r[5]},r[6],r[7],steps,hot,q);
#else
 p.head={float(p.count),float(p.maskCount),float(p.globalMaskBits),p.time};bool ok=planRay(p,{r[0],r[1],r[2]},{r[3],r[4],r[5]},r[6],r[7],steps,hot,exact,q);
#endif
 if(!ok)return -2;for(size_t i=0;i<q.count;++i){*o++=q.segments[i].lo;*o++=q.segments[i].hi;*o++=q.segments[i].importance;*o++=q.segments[i].steps;}*o++=q.occupiedLength;*o++=q.fallback;return q.count;}
int N(cells)(const Definition* d,float t,float l,float* o){GpuProgram p;if(!CG(*d,t,l,p))return -1;SpatialIndex g;bool ok=buildSpatialIndex(p,g);if(!ok)return 0;
#if OLD
 float4 r[66];packSpatialIndex(g,r);memcpy(o,r,sizeof r);
#else
 memcpy(o,g.rows.data(),66*16);
#endif
 return 1+WORTH(g,p.count);}
int N(batch)(const Definition* const* d,int n,const float* t,const float* l,const int* f,const float* vp,int w,int h,float* o,unsigned char* tiles){BatchSource s[9];for(int i=0;i<n;++i)s[i]={d[i],t[i],l[i],bool(f[i])};static BatchPacket p;p=BatchPacket{};if(!compileBatch(s,n,p))return -1;
 BatchTiles g;if(!buildBatchTiles(p,M(vp),w,h,g))return -2;memcpy(tiles,g.masks.data(),256);appendBatchTiles(p,g);memcpy(o,p.parts.data(),p.rowCount*16);memcpy(o+4*1154,p.masks.data(),p.maskCount*48);float* q=o+4*1154+4*192;*q++=p.count;*q++=p.partCount;*q++=p.maskCount;*q++=p.rowCount;*q++=p.lo.x;*q++=p.lo.y;*q++=p.lo.z;*q++=p.hi.x;*q++=p.hi.y;*q++=p.hi.z;*q++=p.minFeature;return p.count;}
float N(pixels)(const float* b,const float* vp,int w,int h){return projectedVolumePixels({b[0],b[1],b[2]},{b[3],b[4],b[5]},M(vp),w,h);}
float N(cover)(const float* b,const float* vp){return sceneFunctionalCoverage({b[0],b[1],b[2]},{b[3],b[4],b[5]},M(vp));}
int N(choose)(const float* f,const int* w,float px,int tier,int steps,int sh,int prev,float* o){ScreenQualityPolicy p;p.enabled=w[0];p.continuous=w[1];p.transition=f[0];p.tier1Pixels=f[1];p.tier2Pixels=f[2];p.tier3Pixels=f[3];p.hysteresis=f[4];p.minSteps=w[2];p.maxSteps=w[3];p.maxShadowSteps=w[4];p.maxTier=w[5];
 ScreenQualityState s;if(prev>=0)s={true,uint32_t(prev)};ScreenQualityDecision q;if(!chooseScreenQuality(p,px,tier,steps,sh,s,q))return 0;o[0]=q.tier;o[1]=q.steps;o[2]=q.shadowSteps;o[3]=q.detailLevel;return 1;}
static TimingQualityGovernor G;
int N(time)(int reset,double target,int age,int over,int under,long a,long b,long c,double ms,double* o){if(reset)G.reset();TimingQualityPolicy p;p.enabled=true;p.targetMs=target;p.maxAge=age;p.overSamples=over;p.underSamples=under;int r=G.observe(p,a,b,c,ms,true);auto s=G.stats();o[0]=s.rung;o[1]=s.accepted;o[2]=s.rejected;o[3]=s.changes;o[4]=s.filteredMs;o[5]=s.lastMs;o[6]=s.lastFence;auto l=G.limits(77,7,2.6f);o[7]=l.steps;o[8]=l.shadows;o[9]=l.detail;return r;}
static SceneFunctionalScheduler* S;
void N(scene)(const Definition* const* kinds,const float* kv,int k,const float* rows,int n){delete S;S=new SceneFunctionalScheduler;for(int i=0;i<k;++i){SceneFunctionalAsset a;a.definition=*kinds[i];a.priority=kv[3*i];a.level=kv[3*i+1];a.filtered=kv[3*i+2];S->registerAsset(std::to_string(i),a);}
 std::vector<SceneFunctionalSource> v;for(int i=0;i<n;++i){auto r=rows+6*i;v.push_back({std::to_string(i*7919%100003),std::to_string(int(r[0])),1,{r[1],r[2],r[3]},r[4]});}S->synchronize(v);}
void N(advance)(float t){S->advance(t);}
int N(splan)(const float* vp,const float* eye,int smooth,int on,float* o,char* names){ScreenQualityPolicy p=ScreenQualityPolicy::mobile();p.enabled=on;p.continuous=smooth;static SceneFunctionalPlan q;if(!S->plan(M(vp),{eye[0],eye[1],eye[2]},1280,720,p,96,4,q))return -1;*names=0;for(size_t i=0;i<q.count;++i){strcat(names,q.identities[i].c_str());strcat(names," ");*o++=q.seconds[i];*o++=q.levels[i];*o++=q.filtered[i];*o++=q.definitions[i].origin.x;*o++=q.definitions[i].scale;}
 auto s=q.stats;for(double v:{double(q.primarySteps),double(q.shadowSteps),double(s.tracked),double(s.inactive),double(s.invalid),double(s.candidates),double(s.visible),double(s.admitted),double(s.deferred),double(s.worldCells),double(s.visibleCells),double(s.parts),double(s.masks)})*o++=v;return q.count;}
double N(cost)(int what,const Definition* d,int n){static GpuProgram p;static BatchPacket b;Sample s;double t=now();float sum=0;
 if(what==0)for(int i=0;i<n;++i){CG(*d,1.3f+i*1e-4f,2.5f,p);sum+=p.count;}
 if(what==1){BatchSource q[4]={{d,1.1f,2.5f,true},{d,1.2f,1,false},{d,1.3f,2,false},{d,1.4f,3,false}};for(int i=0;i<n;++i){compileBatch(q,4,b);sum+=b.count;}}
 if(what==2){F.compile(*d);t=now();float o[9];for(int i=0;i<n;++i){float r[3]={-.6f+.0123f*(i%97),.02f*(i%83),-.6f+.0131f*(i%91)};N(sample)(r,1.3f,2.5f,1,o);sum+=o[0];}}
 if(what==3){F.compile(*d);t=now();Lighting L;L.ambient={.1f,.1f,.1f};L.sunColor={1,1,1};L.sunIntensity=1;L.shadowSteps=2;float o[5];for(int i=0;i<n;++i){float r[8]={-.6f+.0123f*(i%97),.02f*(i%83),-2,0,0,1,0,4};N(march)(r,1.3f,2.5f,0,64,&L,o);sum+=o[3];}}
 if(what==4){ScreenQualityPolicy q=ScreenQualityPolicy::mobile();ScreenQualityDecision c;for(int i=0;i<n;++i){chooseScreenQuality(q,i%400,3,128,8,{},c);sum+=c.steps;}}
 if(what==5){mat4 m;for(int i=0;i<n;++i)sum+=projectedVolumePixels({-.1f,-.1f,-.1f},{.1f+i*1e-6f,.1f,.1f},m,800,600);}
 if(what==6){static BatchTiles g;mat4 m;BatchSource q[4]={{d,1.1f,2.5f,true},{d,1.2f,1,false},{d,1.3f,2,false},{d,1.4f,3,false}};compileBatch(q,4,b);t=now();for(int i=0;i<n;++i){buildBatchTiles(b,m,800,600,g);sum+=g.masks[7];}}
 if(what==7){static SpatialIndex g;CG(*d,1.3f,3,p);t=now();for(int i=0;i<n;++i){buildSpatialIndex(p,g);sum+=WORTH(g,p.count);}}
 volatile float z=sum;(void)z;return (now()-t)/n*1e9;}
double N(scost)(int what,const float* vp,int n){float o[99];char nm[999];float eye[3]={0,3,-10};N(splan)(vp,eye,1,1,o,nm);double t=now();for(int i=0;i<n;++i){if(what)S->advance(.001f);N(splan)(vp,eye,1,1,o,nm);}return (now()-t)/n*1e6;}
}
