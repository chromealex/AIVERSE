#include "engine/fx/SpectraFxCueInbox.h"
#include "engine/fx/SpectraFxAccelerationFields.h"
#include "engine/fx/SpectraTerrainCollision.h"
#include <cstdio>
#include <fstream>
#include "engine/fledge/Call.h"
using namespace nemi::fx; using nemi::render::float3;
long rss(){std::ifstream f("/proc/self/statm");long a,b;f>>a>>b;return b*4;}
int main(){SpectraFxCueInbox b(1024);SpectraFxCue c;auto e=b.epoch();
 for(int r=0;r<2;++r){for(int i=0;i<4000;++i){for(int k=0;k<50;++k)b.submit(c,true,e);b.drain([](auto&){return true;});}printf("inbox %ld\n",rss());}
 for(int r=0;r<2;++r){for(int i=0;i<4000;++i){for(int k=0;k<50;++k)b.submit(c,true,e);b.drainPrioritized([](auto&){return 1.0;},[](auto&){return true;});}printf("best %ld\n",rss());}
 for(int r=0;r<2;++r){for(int i=0;i<200000;++i){b.submit(c,true,e);b.drain([](auto&){return true;});}printf("one %ld\n",rss());}
 SceneCollisionRegistry g;g.bind(1,makeSceneSdfSweep([](float3 p,float& d){d=nemi::render::length(p)-1;return true;}));SceneCollisionStats st;SceneCollisionHit h;
 for(int r=0;r<2;++r){for(int i=0;i<200000;++i)g.sweep({{-3,float(i%10)*.2f,0},{3,0,0},.1f},h,st);printf("sweep %ld\n",rss());}
 {auto* m=nemi_fdg_memory_new(0);nemi::fledge::detail::InMemory in(m);for(int r=0;r<2;++r){for(int i=0;i<200000;++i)g.sweep({{-3,float(i%10)*.2f,0},{3,0,0},.1f},h,st);printf("sweep in an object %ld\n",rss());}}
 SpectraFxAccelerationFields f;f.bind(1,1,[](float3 p,float3& o){o=p;return true;});float3 o;
 for(int r=0;r<2;++r){for(int i=0;i<200000;++i)f.evaluate({1,2,3},o);printf("fields %ld\n",rss());}}
