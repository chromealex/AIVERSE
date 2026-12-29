#include "fake.h"
#include "engine/fx/SpectraGpuVolumeRenderer.h"
#include <random>
namespace nemi { namespace {
using namespace spectra::volume;using render::float3;
struct R{std::mt19937 g;float f(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}int n(int k){return int(g()%unsigned(k));}float3 v(float a){float x=f(-a,a),y=f(-a,a),z=f(-a,a);return {x,y,z};}};
Source source(R& r){Source s;s.position=r.v(1);s.radius=r.f(.1f,1);s.smoke=r.f(0,5);s.temperature=r.f(0,5);s.fuel=r.f(0,5);s.radialAcceleration=r.f(-3,3);s.acceleration=r.v(3);s.flickerHz=r.n(2)?r.f(0,9):0;return s;}
}
void gas_run(unsigned seed,std::string& log){R r{std::mt19937(seed)};Fake d;d.log=&log;d.description.backend=r.n(3)?gfx::Backend::Metal:gfx::Backend::Vulkan;d.description.renderTargetFlipY=r.n(2);d.description.clipDepthZeroToOne=r.n(2);d.fuse=r.n(3)?0:1+r.n(60);
 {GpuGasGrid g;GpuVolumeRenderer view;auto say=[&](const char* w,bool k){auto s=g.stats();d.add("%s %d %s | %llu %llu %llu %zu %zu %d %d",w,k,g.error().c_str(),(unsigned long long)s.ticks,(unsigned long long)s.dispatches,(unsigned long long)s.rejectedTicks,s.allocatedBytes,s.maskUploadBytes,g.published(),g.impulsePending());};
 fx::StaticSdfVolume sdf;if(r.n(2)){sdf.dimension=5;sdf.origin={-2,-2,-2};sdf.spacing=1;float3 a=r.v(1);for(int z=0;z<5;++z)for(int y=0;y<5;++y)for(int x=0;x<5;++x)sdf.samples.push_back(a.x*(x-2)+a.y*(y-2)+a.z*(z-2)+.3f);}
 gfx::TextureDesc td;td.width=64;td.height=32;td.format=gfx::PixelFormat::RGBA16F;int keep=d.fuse;d.fuse=0;auto color=d.createTexture(td);td.format=gfx::PixelFormat::Depth;auto depth=d.createTexture(td);d.fuse=keep?keep+2:0;
 bool in=false;for(int k=0;k<34;++k){int op=k==0?0:r.n(14);switch(op){
 case 0:{Config c;c.dimension=r.n(9)?8+r.n(5):200;c.pressureIterations=r.n(3)?r.n(8):0;c.origin=r.v(2);c.cellSize=r.f(.05f,.3f);c.wind=r.v(5);if(r.n(4)==0)c.gravity={};c.smokeDecay=r.f(0,2);c.burnRate=r.f(0,9);if(k&&r.n(3))break;bool ok=g.init(d,c,sdf);say("init",ok);break;}
 case 1:{std::vector<Source> s;for(int i=r.n(5);i>0;--i)s.push_back(source(r));bool ok=g.setSources(s);say("sources",ok);break;}
 case 2:{auto s=source(r);bool ok=g.queueImpulse(s,r.f(0,1.1f));say("impulse",ok);break;}
 case 11:d.blocked=!d.blocked;if(d.blocked&&r.n(3))d.blocked=false;break;case 3:say("move",g.translate(r.v(1)));break;case 4:say("wind",g.setWind(r.v(110))|g.setGravity(r.v(20)));break;
 case 5:if(in)d.endFrame();else d.beginFrame(64,32);in=!in;d.done=d.fence>2?d.fence-2:0;break;
 case 6:if(r.n(3)==0)say("clear",g.clear());break;
 case 7:{float3 v={r.f(0,9),r.f(0,9),r.f(0,9)};if(r.n(5)==0)v={};say("give",g.depositParticles(d,{77},1+r.n(5000),v,r.f(0,.1f)));break;}
 case 8:{std::vector<GpuCell> c;bool ok=g.snapshot(c);d.add("snap %d %zu",ok,c.size());break;}
 case 9:case 10:{render::PostFrame f{};f.width=64;f.height=32;float a=r.f(-3,3);f.viewProj=render::mat4::perspective(1,2,.1f,100,r.n(2))*render::mat4::translate(r.v(3));if(r.n(6)==0)f.viewProj=render::mat4::translate(r.v(3));if(r.n(9)==0)f.viewProj.m[0]=0;f.lighting.sunDir=r.n(5)?r.v(1):float3{};f.lighting.sunIntensity=r.f(0,4);f.lighting.sunColor=r.v(2);
  Material m;m.smokeColor={r.f(0,1),r.f(0,1),r.f(0,1)};m.extinction=r.f(0,5);m.smokeDetail=r.f(0,1);m.emberIntensity=r.f(0,1);m.smokeDetailVelocity=r.v(1);RenderSettings s;s.steps=1+r.n(100);s.shadowSteps=r.n(9);s.anisotropy=r.f(-.8f,.8f);s.scatterFill=r.f(0,1);for(int i=r.n(5);i>0;--i){PointLight l;l.position=r.v(3);l.radius=r.f(.1f,9);l.color={r.f(0,2),1,r.f(0,2)};s.pointLights.push_back(l);}
  namespace F=spectra::functional;F::SceneFunctionalAsset as;const char* names[]={"fire_tongues","fire_fronts","smoke","magic"};bool have=F::makeFunctionalPreset(names[r.n(4)],as);if(!have){d.add("no preset");break;}
  s.spatialFunctionCulling=r.n(2);s.forceSpatialFunctionCulling=r.n(2);s.filteredContinuousLod=r.n(2);s.filteredFirstTransition=r.n(2);s.adaptiveHotWeight=r.n(9);if(r.n(3)==0){s.screenQuality=F::ScreenQualityPolicy::mobile();}
  int how=r.n(4);float t=r.f(0,5);gfx::TextureHandle out;F::HybridSettings hy;hy.gasDensity=r.f(0,1);hy.flowSeconds=r.n(2)?r.f(0,.1f):0;
  if(how==0)out=view.draw(d,g,f,color,depth,m,s,{r.f(0,1),r.f(0,1),1});else if(how==1)out=view.drawFunctional(d,as.definition,t,r.n(4),f,color,depth,m,s);else if(how==2)out=view.drawHybridContinuous(d,g,as.definition,t,r.f(0,3),f,color,depth,m,s,hy);
  else{std::array<F::SceneFunctionalAsset,3> a3;std::array<F::BatchSource,3> b;for(int i=0;i<3;++i){F::makeFunctionalPreset(names[r.n(4)],a3[i]);a3[i].definition.origin=r.v(2);b[i]={&a3[i].definition,t+i,float(r.n(4)),false};}s.spatialFunctionCulling=s.forceSpatialFunctionCulling=s.filteredContinuousLod=s.filteredFirstTransition=false;s.batchTileCulling=r.n(2);out=view.drawFunctionalBatch(d,b.data(),size_t(1+r.n(3)),f,color,depth,m,s);}
  d.add("drawn %d %u %s %zu %llu",how,out.id,view.error().c_str(),view.allocatedBytes(),(unsigned long long)view.dispatches());break;}
 default:say("step",g.step());if(r.n(2)){auto v=g.view();d.add("view %u %u %d %llu",v.cells.id,v.solid.id,v.dimension,(unsigned long long)v.tick);}}}
 if(in)d.endFrame();}
 auto b=d.acquireGpuAllocationBudget();if(b){d.add("left %zu",b->stats().charged());d.done=1000;b->collect(1000);d.add("after %zu",b->stats().charged());}}
}
