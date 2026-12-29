#include <cstdio>
#include <cstring>
#include <limits>
#include <optional>
#include <type_traits>
#include "nemilib/mechanics/NarrativeScenePersistence.h"
#include "nemilib/mechanics/NarrativeScenes.h"
#include "nemilib/mechanics/EcsImpactQueueSystems.h"
#include "nemilib/mechanics/EcologyResources.h"
#include "nemilib/mechanics/InteractionPersistence.h"
#include "nemilib/mechanics/HerdsTaming.h"
#include "nemilib/mechanics/NarrativeCinematicBridge.h"
#include "nemilib/mechanics/PhysicalInteractions.h"
#include "nemilib/mechanics/Ropes.h"
#include "nemilib/mechanics/InteractionConfig.h"
#include "nemilib/mechanics/TacticsLevels.h"
#include "nemilib/mechanics/Survival.h"
#include "nemilib/mechanics/SportsRules.h"
#include "nemilib/mechanics/Watercraft.h"
#include "nemilib/mechanics/SecretState.h"
#include "nemilib/mechanics/portals-rewind/Palimpsest.h"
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
#ifndef NO_BarkMemory
 run<BarkMemory>("BarkMemory",[](const BarkMemory& v){return valid(v);});
#endif
#ifndef NO_NarrativeState
 run<NarrativeState>("NarrativeState",[](const NarrativeState& v){return valid(v);});
#endif
#ifndef NO_NarrativeWorld
 run<NarrativeWorld>("NarrativeWorld",[](const NarrativeWorld& v){return valid(v);});
#endif
#ifndef NO_OrderedImpactQueue
 run<OrderedImpactQueue>("OrderedImpactQueue",[](const OrderedImpactQueue& v){return validOrderedImpactQueue(v);});
#endif
#ifndef NO_EcologyResourceNode
 run<EcologyResourceNode>("EcologyResourceNode",[](const EcologyResourceNode& v){return valid(v);});
#endif
#ifndef NO_CarryState
 run<CarryState>("CarryState",[](const CarryState& v){return valid(v);});
#endif
#ifndef NO_PushState
 run<PushState>("PushState",[](const PushState& v){return valid(v);});
#endif
#ifndef NO_RopeState
 run<RopeState>("RopeState",[](const RopeState& v){return valid(v);});
#endif
#ifndef NO_DoorState
 run<DoorState>("DoorState",[](const DoorState& v){return valid(v);});
#endif
#ifndef NO_PlatformState
 run<PlatformState>("PlatformState",[](const PlatformState& v){return valid(v);});
#endif
#ifndef NO_BreakableState
 run<BreakableState>("BreakableState",[](const BreakableState& v){return valid(v);});
#endif
#ifndef NO_HerdConfig
 run<HerdConfig>("HerdConfig",[](const HerdConfig& v){return valid(v);});
#endif
#ifndef NO_HerdState
 run<HerdState>("HerdState",[](const HerdState& v){return valid(v);});
#endif
#ifndef NO_NarrativeCueQueue
 run<NarrativeCueQueue>("NarrativeCueQueue",[](const NarrativeCueQueue& v){return valid(v);});
#endif
#ifndef NO_InteractionDefinitions
 run<InteractionDefinitions>("InteractionDefinitions",[](const InteractionDefinitions& v){return valid(v);});
#endif
#ifndef NO_RopeEnd
 run<RopeEnd>("RopeEnd",[](const RopeEnd& v){return valid(v);});
#endif
#ifndef NO_InteractionConfig
 run<InteractionConfig>("InteractionConfig",[](const InteractionConfig& v){return valid(v);});
#endif
#ifndef NO_TacticsPlan
 run<TacticsPlan>("TacticsPlan",[](const TacticsPlan& v){return valid(v);});
#endif
#ifndef NO_SurvivalWeather
 run<SurvivalWeather>("SurvivalWeather",[](const SurvivalWeather& v){return valid(v);});
#endif
#ifndef NO_SurvivalWeatherConfig
 run<SurvivalWeatherConfig>("SurvivalWeatherConfig",[](const SurvivalWeatherConfig& v){return valid(v);});
#endif
#ifndef NO_SurvivalConfig
 run<SurvivalConfig>("SurvivalConfig",[](const SurvivalConfig& v){return valid(v);});
#endif
#ifndef NO_SportsField
 run<SportsField>("SportsField",[](const SportsField& v){return valid(v);});
#endif
#ifndef NO_SportsRulesConfig
 run<SportsRulesConfig>("SportsRulesConfig",[](const SportsRulesConfig& v){return valid(v);});
#endif
#ifndef NO_SportsState
 run<SportsState>("SportsState",[](const SportsState& v){return valid(v);});
#endif
#ifndef NO_BoatState
 run<BoatState>("BoatState",[](const BoatState& v){return valid(v);});
#endif
#ifndef NO_AircraftState
 run<AircraftState>("AircraftState",[](const AircraftState& v){return valid(v);});
#endif
#ifndef NO_SecretState
 run<SecretState>("SecretState",[](const SecretState& v){return valid(v);});
#endif
#ifndef NO_CommitRound
 run<CommitRound>("CommitRound",[](const CommitRound& v){return valid(v);});
#endif
#ifndef NO_SecureCommitRound
 run<SecureCommitRound>("SecureCommitRound",[](const SecureCommitRound& v){return valid(v);});
#endif
#ifndef NO_PalimpsestHistory
 run<PalimpsestHistory>("PalimpsestHistory",[](const PalimpsestHistory& v){return valid(v);});
#endif
}
