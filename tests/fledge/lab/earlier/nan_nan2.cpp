#include <cstdio>
#include <cstring>
#include <limits>
#include <optional>
#include <type_traits>
#include "nemilib/world/EvolveArea.h"
#include "nemilib/world/EvolvePlanetNaturalFalls.h"
#include "nemilib/world/EvolveSurfaceRegions.h"
#include "nemilib/world/NereidPlanetBankErosion.h"
#include "nemilib/world/PlanetGranularPhysicalFrame.h"
#include "nemilib/world/GranularSurfaceField.h"
#include "nemilib/world/AetherPhysisStratification.h"
#include "nemilib/world/CircuitDevices.h"
#include "nemilib/world/SurfaceGravitySupport.h"
namespace nemi::lib::mechanics{}namespace nemi::lib::bots{}using namespace nemi;using namespace nemi::lib;using namespace nemi::lib::mechanics;using namespace nemi::lib::bots;namespace nemi::lib::worldprocess{}using namespace nemi::lib::worldprocess;namespace nemi::physis{}using namespace nemi::physis;namespace nemi::evolve{}namespace nemi::lib::bots{}namespace nemi::lib::mechanics{}namespace nemi::granular{}namespace nemi::aether{}namespace nemi::circuit{}namespace nemi::lib::nereid{}using namespace nemi::lib::nereid;using namespace nemi::evolve;using namespace nemi::granular;using namespace nemi::aether;using namespace nemi::circuit;
static unsigned long long seed=7;static unsigned draw(unsigned n){seed=seed*6364136223846793005ull+1442695040888963407ull;return unsigned(seed>>33)%n;}
template<class T,class F>void run(const char* name,F ok){
 if constexpr(std::is_trivially_copyable_v<T>&&std::is_default_constructible_v<T>&&sizeof(T)%4==0){
  seed=7;constexpr size_t N=sizeof(T);alignas(16) unsigned char b[N],c[N];T base{};int sound=0,bits=0;unsigned long long h=1469598103934665603ull;
  const Real picks[]={Real{},Real::fromRatio(1,8),Real::fromInt(1),Real::fromRatio(1,2),Real::fromInt(5)};
  auto holds=[&](const unsigned char* p){alignas(T) unsigned char k[N];std::memcpy(k,p,N);return bool(ok(*reinterpret_cast<const T*>(k)));};
  std::memcpy(b,&base,N);
  for(int i=0;i<30000&&sound<40;++i){
   std::memcpy(c,b,N);const unsigned m=draw(5);
   for(unsigned j=0;j<m;++j){if(draw(2)){const size_t at=draw(N/4)*4;const int v=int(draw(3));std::memcpy(c+at,&v,4);}else if(N>=sizeof(Real)){const size_t at=draw((N-sizeof(Real))/alignof(Real)+1)*alignof(Real);const Real v=picks[draw(5)];std::memcpy(c+at,&v,sizeof v);}}
   if(!holds(c))continue;
   ++sound;if(draw(3)==0)std::memcpy(b,c,N);
   for(size_t at=0;at+sizeof(Real)<=N;at+=alignof(Real)){unsigned char d[N];std::memcpy(d,c,N);const Real n=Real::fromDouble(1.0);Real q=n;const double bad=std::numeric_limits<double>::quiet_NaN();static_assert(sizeof(Real)==8);std::memcpy(&q,&bad,8);std::memcpy(d+at,&q,8);
    const bool y=holds(d);if(y&&sound<=1)printf("%s passes at %zu\n",name,at);bits+=y;h=(h^y)*1099511628211ull;}
  }
  printf("%s sound %d passes %d %llx\n",name,sound,bits,h);
 }else printf("%s skipped\n",name);
}
int main(){
#ifndef NO_Area
 run<Area>("Area",[](const Area& v){return valid(v);});
#endif
#ifndef NO_PlanetForestCapsuleRecipe
 run<PlanetForestCapsuleRecipe>("PlanetForestCapsuleRecipe",[](const PlanetForestCapsuleRecipe& v){return validPlanetForestCapsule(v);});
#endif
#ifndef NO_SurfaceArea
 run<SurfaceArea>("SurfaceArea",[](const SurfaceArea& v){return valid(v);});
#endif
#ifndef NO_PlanetBankSoilComponent
 run<PlanetBankSoilComponent>("PlanetBankSoilComponent",[](const PlanetBankSoilComponent& v){return validPlanetBank(v);});
#endif
#ifndef NO_PlanetGranularScale
 run<PlanetGranularScale>("PlanetGranularScale",[](const PlanetGranularScale& v){return valid(v);});
#endif
#ifndef NO_SurfaceFieldPlacement
 run<SurfaceFieldPlacement>("SurfaceFieldPlacement",[](const SurfaceFieldPlacement& v){return valid(v);});
#endif
#ifndef NO_StratificationSettings
 run<StratificationSettings>("StratificationSettings",[](const StratificationSettings& v){return valid(v);});
#endif
#ifndef NO_Device
 run<Device>("Device",[](const Device& v){return valid(v);});
#endif
#ifndef NO_GravitySupportSettings
 run<GravitySupportSettings>("GravitySupportSettings",[](const GravitySupportSettings& v){return valid(v);});
#endif
}
