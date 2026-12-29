#include <cstdio>
#include <cstring>
#include <limits>
#include <optional>
#include <type_traits>
#include "engine/mechanics/Telegraphs.h"
#include "engine/mechanics/CombatActions.h"
#include "engine/mechanics/VehicleSurfaces.h"
#include "engine/mechanics/EcsDamageSystems.h"
#include "engine/mechanics/VehicleControllers.h"
#include "engine/mechanics/Vehicles.h"
#include "engine/mechanics/EncounterPersistence.h"
#include "engine/mechanics/Persistence.h"
#include "engine/mechanics/MatchObjectives.h"
#include "engine/mechanics/LocomotionModes.h"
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
#ifndef NO_TelegraphDef
 run<TelegraphDef>("TelegraphDef",[](const TelegraphDef& v){return valid(v);});
#endif
#ifndef NO_TelegraphSet
 run<TelegraphSet>("TelegraphSet",[](const TelegraphSet& v){return valid(v);});
#endif
#ifndef NO_DodgeConfig
 run<DodgeConfig>("DodgeConfig",[](const DodgeConfig& v){return valid(v);});
#endif
#ifndef NO_GuardConfig
 run<GuardConfig>("GuardConfig",[](const GuardConfig& v){return valid(v);});
#endif
#ifndef NO_PoiseConfig
 run<PoiseConfig>("PoiseConfig",[](const PoiseConfig& v){return valid(v);});
#endif
#ifndef NO_LockOnConfig
 run<LockOnConfig>("LockOnConfig",[](const LockOnConfig& v){return valid(v);});
#endif
#ifndef NO_DodgeState
 run<DodgeState>("DodgeState",[](const DodgeState& v){return valid(v);});
#endif
#ifndef NO_GuardState
 run<GuardState>("GuardState",[](const GuardState& v){return valid(v);});
#endif
#ifndef NO_PoiseState
 run<PoiseState>("PoiseState",[](const PoiseState& v){return valid(v);});
#endif
#ifndef NO_LockOnState
 run<LockOnState>("LockOnState",[](const LockOnState& v){return valid(v);});
#endif
#ifndef NO_CombatActorState
 run<CombatActorState>("CombatActorState",[](const CombatActorState& v){return valid(v);});
#endif
#ifndef NO_VehicleSurfaceTable
 run<VehicleSurfaceTable>("VehicleSurfaceTable",[](const VehicleSurfaceTable& v){return valid(v);});
#endif
#ifndef NO_NexusDamageLink
 run<NexusDamageLink>("NexusDamageLink",[](const NexusDamageLink& v){return validNexusDamageLink(v);});
#endif
#ifndef NO_VehicleWheeledConfig
 run<VehicleWheeledConfig>("VehicleWheeledConfig",[](const VehicleWheeledConfig& v){return valid(v);});
#endif
#ifndef NO_VehicleTrackedConfig
 run<VehicleTrackedConfig>("VehicleTrackedConfig",[](const VehicleTrackedConfig& v){return valid(v);});
#endif
#ifndef NO_VehicleHoverConfig
 run<VehicleHoverConfig>("VehicleHoverConfig",[](const VehicleHoverConfig& v){return valid(v);});
#endif
#ifndef NO_VehicleFlightConfig
 run<VehicleFlightConfig>("VehicleFlightConfig",[](const VehicleFlightConfig& v){return valid(v);});
#endif
#ifndef NO_VehicleControllerDef
 run<VehicleControllerDef>("VehicleControllerDef",[](const VehicleControllerDef& v){return valid(v);});
#endif
#ifndef NO_VehicleInput
 run<VehicleInput>("VehicleInput",[](const VehicleInput& v){return valid(v);});
#endif
#ifndef NO_VehicleState
 run<VehicleState>("VehicleState",[](const VehicleState& v){return valid(v);});
#endif
#ifndef NO_VehicleDefinition
 run<VehicleDefinition>("VehicleDefinition",[](const VehicleDefinition& v){return valid(v);});
#endif
#ifndef NO_TelegraphInstance
 run<TelegraphInstance>("TelegraphInstance",[](const TelegraphInstance& v){return valid(v);});
#endif
#ifndef NO_StatusActorState
 run<StatusActorState>("StatusActorState",[](const StatusActorState& v){return valid(v);});
#endif
#ifndef NO_BossState
 run<BossState>("BossState",[](const BossState& v){return valid(v);});
#endif
#ifndef NO_BossRotation
 run<BossRotation>("BossRotation",[](const BossRotation& v){return valid(v);});
#endif
#ifndef NO_ScheduleState
 run<ScheduleState>("ScheduleState",[](const ScheduleState& v){return valid(v);});
#endif
#ifndef NO_MobState
 run<MobState>("MobState",[](const MobState& v){return valid(v);});
#endif
#ifndef NO_MotionState
 run<MotionState>("MotionState",[](const MotionState& v){return valid(v);});
#endif
#ifndef NO_MeleeState
 run<MeleeState>("MeleeState",[](const MeleeState& v){return valid(v);});
#endif
#ifndef NO_RecoilState
 run<RecoilState>("RecoilState",[](const RecoilState& v){return valid(v);});
#endif
#ifndef NO_ProjectileState
 run<ProjectileState>("ProjectileState",[](const ProjectileState& v){return valid(v);});
#endif
#ifndef NO_MatchState
 run<MatchState>("MatchState",[](const MatchState& v){return valid(v);});
#endif
#ifndef NO_CaptureState
 run<CaptureState>("CaptureState",[](const CaptureState& v){return valid(v);});
#endif
#ifndef NO_StoryState
 run<StoryState>("StoryState",[](const StoryState& v){return valid(v);});
#endif
#ifndef NO_ZoneConfig
 run<ZoneConfig>("ZoneConfig",[](const ZoneConfig& v){return valid(v);});
#endif
#ifndef NO_ZoneState
 run<ZoneState>("ZoneState",[](const ZoneState& v){return valid(v);});
#endif
#ifndef NO_PayloadTrack
 run<PayloadTrack>("PayloadTrack",[](const PayloadTrack& v){return valid(v);});
#endif
#ifndef NO_PayloadConfig
 run<PayloadConfig>("PayloadConfig",[](const PayloadConfig& v){return valid(v);});
#endif
#ifndef NO_PayloadState
 run<PayloadState>("PayloadState",[](const PayloadState& v){return valid(v);});
#endif
#ifndef NO_EliminationConfig
 run<EliminationConfig>("EliminationConfig",[](const EliminationConfig& v){return valid(v);});
#endif
#ifndef NO_EliminationState
 run<EliminationState>("EliminationState",[](const EliminationState& v){return valid(v);});
#endif
#ifndef NO_ExtractionConfig
 run<ExtractionConfig>("ExtractionConfig",[](const ExtractionConfig& v){return valid(v);});
#endif
#ifndef NO_ExtractionState
 run<ExtractionState>("ExtractionState",[](const ExtractionState& v){return valid(v);});
#endif
#ifndef NO_BombConfig
 run<BombConfig>("BombConfig",[](const BombConfig& v){return valid(v);});
#endif
#ifndef NO_BombState
 run<BombState>("BombState",[](const BombState& v){return valid(v);});
#endif
#ifndef NO_RouteConfig
 run<RouteConfig>("RouteConfig",[](const RouteConfig& v){return valid(v);});
#endif
#ifndef NO_RouteState
 run<RouteState>("RouteState",[](const RouteState& v){return valid(v);});
#endif
#ifndef NO_ObjectiveClockConfig
 run<ObjectiveClockConfig>("ObjectiveClockConfig",[](const ObjectiveClockConfig& v){return valid(v);});
#endif
#ifndef NO_ObjectiveClockState
 run<ObjectiveClockState>("ObjectiveClockState",[](const ObjectiveClockState& v){return valid(v);});
#endif
#ifndef NO_SpectatorConfig
 run<SpectatorConfig>("SpectatorConfig",[](const SpectatorConfig& v){return valid(v);});
#endif
#ifndef NO_SpectatorState
 run<SpectatorState>("SpectatorState",[](const SpectatorState& v){return valid(v);});
#endif
#ifndef NO_LocomotionState
 run<LocomotionState>("LocomotionState",[](const LocomotionState& v){return valid(v);});
#endif
}
