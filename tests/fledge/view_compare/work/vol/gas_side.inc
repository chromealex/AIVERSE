#include "engine/fx/SpectraVolumeGrid.h"
#include <memory>
#include <cstring>
using namespace nemi::spectra;
struct SIDE { volume::GasGrid g; };
extern "C" {
void* N(make)(const float* cfg,const float* src,int count,float wall){ auto* s=new SIDE; volume::Config c; memcpy((void*)&c,cfg,sizeof c); if(!s->g.init(c)){delete s;return nullptr;}
 std::vector<volume::Source> v(count); if(count)memcpy((void*)v.data(),src,count*sizeof(volume::Source)); if(!s->g.setSources(v)){delete s;return nullptr;}
 if(wall>-100){ nemi::fx::StaticSdfVolume o;o.dimension=5;float ext=c.cellSize*c.dimension;o.spacing=ext/4;o.origin=c.origin;for(int z=0;z<5;++z)for(int y=0;y<5;++y)for(int x=0;x<5;++x){float dx=x-2,dy=y-2+wall,dz=z-2;o.samples.push_back((std::sqrt(dx*dx+dy*dy+dz*dz)-1.1f)*o.spacing);} s->g.setObstacle(o);}
 return s;}
void N(step)(void* p){((SIDE*)p)->g.step();}
void N(inject)(void* p,const float* src,float t){volume::Source s;memcpy((void*)&s,src,sizeof s);((SIDE*)p)->g.inject(s,t);}
const float* N(cells)(void* p){return (const float*)((SIDE*)p)->g.cells().data();}
int N(march)(void* p,const float* ray,const float* mat,float* out){volume::Material m;memcpy((void*)&m,mat,sizeof m);volume::RayResult r;if(!((SIDE*)p)->g.march({ray[0],ray[1],ray[2]},{ray[3],ray[4],ray[5]},ray[6],m,r,(uint32_t)ray[7]))return 0;out[0]=r.radiance.x;out[1]=r.radiance.y;out[2]=r.radiance.z;out[3]=r.alpha;out[4]=r.steps;return 1;}
void N(stats)(void* p,double* o){auto s=((SIDE*)p)->g.stats();o[0]=s.density;o[1]=s.temperature;o[2]=s.fuel;o[3]=s.peakSpeed;o[4]=s.solidCells;}
void N(free)(void* p){delete (SIDE*)p;}
}
