#pragma once
// Emergency priority: a vehicle answering a call (or one a script turned on with VehicleSignals) has its beacon on.
#include "Systems.h"
#include "engine/game/Traffic.h"
#include "engine/game/Driving.h"
#include "engine/game/ServiceState.h"
namespace nemi::game {
inline bool activeResponse(nemi::game::GameCore&,nemi::Simulation& sim,nemi::Entity e){
 if(drivingData(sim.world()))if(auto*car=drivingCar(sim, e))if(car->player)return false;
 if(!trafficData(sim.world())||!trafficStore(sim))return false;
 const auto* carry=sim.world().tryGet<nemi::game::CarryCar>(e);
 const bool transporting=carry&&carry->owned;
 if(const auto*tc=sim.world().tryGetConst<nemi::game::TrafficCar>(e)){const auto&c=*tc;return c.kind==nemi::game::kTrafficEmergency && (c.task==nemi::game::kTaskNone||c.task==nemi::game::kTaskGoing||(c.task==nemi::game::kTaskHome&&transporting));}
 return false;
}
inline bool beaconEnabled(nemi::game::GameCore& m,nemi::Simulation& sim,nemi::Entity e){
 if(!sim.world().alive(e)||sim.world().get<nemi::game::Unit>(e).hp <= Real{})return false;
 if(const auto*sig=sim.world().tryGet<nemi::game::VehicleSignals>(e);sig&&sig->beacon)return sig->beacon>0;
 return activeResponse(m,sim,e);
}
template<class Host> void syncTrafficSignals(nemi::Simulation& sim,Host& host){
 auto&m=hostOf(sim);auto*d=drivingData(sim.world());if(!d||!d->rules.enabled)return;
 for(const nemi::Entity e:nemi::vehicles::vehicleEntities(sim.world())){bool beacon=beaconEnabled(m,sim,e);const auto*sig=sim.world().tryGet<nemi::game::VehicleSignals>(e);
  bool siren=beacon&&(sig&&sig->siren?sig->siren>0:activeResponse(m,sim,e));
  host.trafficSignals(e.packed(),beacon,siren);
 }
}
}
