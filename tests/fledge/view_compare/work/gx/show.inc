#include "fake.h"
#include "engine/fx/SpectraFxGpuBillboardRenderer.h"
#include <random>
namespace nemi { namespace {
using namespace fx;using render::float3;using B=SpectraFxGpuBillboardRenderer;
struct R{std::mt19937 g;float f(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}int n(int k){return int(g()%unsigned(k));}float3 v(float a){float x=f(-a,a),y=f(-a,a),z=f(-a,a);return {x,y,z};}};
B::Appearance look(R& r){B::Appearance a;a.color={r.f(0,2),r.f(0,2),r.f(0,2)};a.radius=r.f(.01f,3);a.additive=r.n(2);if(r.n(2))a.shape=r.n(2)?B::Shape::HexCrystal:B::Shape::Snowflake;a.crystalThicknessRatio=r.f(.01f,1);a.crystalNormal=r.n(3)?r.v(2):float3{0,1,0};if(r.n(2)){a.crystalVariation=r.f(0,1);a.crystalTumbleTurns=r.f(0,8);}a.crystalEdgeAA=r.n(2);a.crystalSeed=r.n(1<<24);
 switch(r.n(60)){case 0:a.radius=0;break;case 1:a.radius=1001;break;case 2:a.shape=B::Shape(3);break;case 3:a.crystalSeed=1<<24;break;case 4:a.crystalNormal={};break;case 5:a.color.x=0.f/0.f;break;case 6:a.crystalTumbleTurns=9;break;case 7:a.crystalVariation=-1;break;case 8:a.crystalNormal={1e5f,0,0};break;}return a;}
}
void show_run(unsigned x,std::string& log){R r{std::mt19937(x)};Fake d;d.log=&log;gfx::Backend bs[]={gfx::Backend::Metal,gfx::Backend::Metal,gfx::Backend::Metal,gfx::Backend::Vulkan,gfx::Backend::GLES3};d.description.backend=bs[r.n(5)];d.description.clipDepthZeroToOne=r.n(2);d.indirect=r.n(4);d.fuse=r.n(3)?0:1+r.n(60);if(r.n(30)==0)d.floats=false;
 {SpectraFxGpuEvolution e;SpectraFxGpuCompaction c;SpectraFxGpuAlphaSort s;B b;uint32_t n=1+r.n(r.n(2)?30:600);bool tw=r.n(4)==0,id=r.n(2);std::vector<SpectraFxGpuSeed> seeds(n);for(auto&q:seeds){q.position=r.v(5);q.velocity=r.v(2);q.lifetime=r.f(.1f,3);}
 d.beginFrame(64,32);
 bool k=e.init(d,seeds,false,{},tw,id);d.add("evolution %d",k);
 auto facts=[&]{d.add(" c%d %u %llu %s | s%d %u %llu %s | b%d %s",c.ready(),c.capacity(),(unsigned long long)c.nominalGpuBytes(),c.lastError().c_str(),s.ready(),s.capacity(),(unsigned long long)s.nominalGpuBytes(),s.lastError().c_str(),b.ready(),b.lastError().c_str());d.add(" %d%d %u %u %u",c.preparedFor(e),s.preparedFor(e),c.denseIndexTexture().id,c.indirectArguments().id,s.sortedIndexTexture().id);};
 bool in=true;for(int i=0;i<40;++i){int op=i<3?i:r.n(12);switch(op){
 case 0:{if(i>2&&r.n(4))break;gfx::ComputeHandle h;if(r.n(3)==0)h.id=998;d.add("pack %d",c.init(d,r.n(8)?n:r.n(2)?0:n+1,h));break;}
 case 1:{if(i>2&&r.n(4))break;gfx::ComputeHandle h;if(r.n(3)==0)h.id=997;d.add("sort %d",s.init(d,r.n(8)?n:r.n(2)?5000:n+1,h));break;}
 case 2:if(i>2&&r.n(4))break;d.add("draws %d",b.init(d));break;
 case 3:{auto a=look(r);d.add("look %d %d %d",B::validAppearance(a),B::requiresCrystalIdentity(a),b.prepareAppearance(a));LiveFxAppearance l;l.tint={r.f(0,1),r.f(0,1),r.f(0,1.1f),1};l.size=r.f(.2f,4.1f);B::Appearance o;bool q=B::composeLiveBillboard(a,l,o);d.add(" live %d %a %a",q,q?o.color.y:0,q?o.radius:0);break;}
 case 4:if(r.n(2)){if(in)d.endFrame();else d.beginFrame(64,32);in=!in;}break;
 case 5:d.blocked=r.n(4)==0;break;
 case 6:d.add("step %d",e.step(r.f(0,.1f)));break;
 case 7:d.add("packed %d",c.prepare(e));break;
 case 8:{float3 a=r.v(9),q=r.n(8)?r.v(2):r.n(2)?float3{}:float3{1.f/0.f,0,0};d.add("sorted %d",s.prepare(e,a,q));break;}
 case 9:if(r.n(6)==0){int w=r.n(3);if(w==0)c.release();else if(w==1)s.release();else b.release();}break;
 default:{auto a=look(r);b.prepareAppearance(a);auto m=render::mat4::perspective(1,2,.1f,100,r.n(2))*render::mat4::translate(r.v(3));if(r.n(9)==0)m.m[0]=0;if(r.n(30)==0)m.m[3]=0.f/0.f;float3 q=r.v(1),u=r.v(1);if(r.n(40)==0)u.x=1.f/0.f;gfx::TextureHandle t;if(r.n(5)==0)t.id=996;d.add("draw %d",b.draw(e,m,q,u,a,r.n(2)?&c:nullptr,r.n(2)?&s:nullptr,r.n(4)?1.f:r.f(0,1.05f),t));}}
 facts();}
 c.release();s.release();b.release();e.shutdown();}}
}
