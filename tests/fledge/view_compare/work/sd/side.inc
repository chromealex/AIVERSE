#include "engine/fx/SpectraStaticSdfVolume.h"
#include "engine/fx/SpectraSdfBinary.h"
#include "engine/fx/SpectraParticleVolumeTexture.h"
#include "engine/data/Json.h"
#ifdef OLD
#include "engine/fx/SpectraSdfBaker.h"
#else
namespace nemi::fx { Json staticSdfToJson(const StaticSdfVolume&); }
#endif
#include "iface.h"
using namespace nemi;
static fx::StaticSdfVolume sdf(const Vol& v){fx::StaticSdfVolume s;s.origin={v.o[0],v.o[1],v.o[2]};s.spacing=v.spacing;s.dimension=v.n;s.samples=v.s;return s;}
Side SIDE{
 [](const Vol& v){return sdf(v).valid();},
 [](const Vol& v,const float* p,float* o){render::float3 g{};float d=0;bool ok=sdf(v).sample({p[0],p[1],p[2]},d,g);o[0]=d;o[1]=g.x;o[2]=g.y;o[3]=g.z;return ok;},
 [](const Vol& v,const float* c,uint32_t n,std::vector<uint8_t>& to){auto s=sdf(v);
#ifdef OLD
  to.assign(n*n*n,0);if(!s.valid())return;size_t i=0;
  for(uint32_t z=0;z<n;++z)for(uint32_t y=0;y<n;++y)for(uint32_t x=0;x<n;++x,++i){render::float3 m=render::float3{c[0],c[1],c[2]}+render::float3{float(x)+.5f,float(y)+.5f,float(z)+.5f}*c[3];float d=0;render::float3 g{};to[i]=s.dimension&&s.sample(m,d,g)&&d<=0;}
#else
  s.walls({c[0],c[1],c[2]},c[3],n,to);
#endif
 },
 [](const Vol& v,std::string& b){return fx::encodeSdfBinary(sdf(v),b);},
 [](std::string_view b,Vol& v,std::string& e){fx::StaticSdfVolume s;bool ok=fx::decodeSdfBinary(b,s,&e);if(ok){v={{s.origin.x,s.origin.y,s.origin.z},s.spacing,s.dimension,s.samples};}return ok;},
 [](const Vol& v){return fx::staticSdfToJson(sdf(v)).dump(-1);},
 [](const Cl& c,std::string& b){return spectra::encodeParticleVolumeTexture({c.n,c.f,c.d},b);},
 [](std::string_view b,Cl& c,std::string& e){spectra::ParticleVolumeTexture t;bool ok=spectra::decodeParticleVolumeTexture(b,t,e);if(ok)c={t.dimension,t.frames,t.density};return ok;},
 [](const Cl& c,std::vector<uint32_t>& s,std::vector<uint8_t>& m,std::vector<uint8_t>& a){spectra::SparseParticleVolume o;bool ok=spectra::buildSparseParticleVolume({c.n,c.f,c.d},o);s={o.grid,o.atlasX,o.atlasY,o.atlasZ,o.occupied};m=o.map;a=o.atlas;return ok;},
};
