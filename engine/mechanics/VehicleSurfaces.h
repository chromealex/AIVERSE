#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-controllers: road surfaces for every host (grid maps, metre maps, any project). A surface is a named grip
// and rolling-resistance multiplier; the host finds the surface under each wheel (authored zones, collider tags, its
// own terrain data) and reports it through VehicleWheelContact. The controller never looks surfaces up itself.
// Built-in names (ids 0..10, in this order): default, asphalt, concrete, wet_asphalt, gravel, dirt, grass, sand, mud,
// snow, ice. Projects override them or add their own (readVehicleSurfaces, VehicleData.h). Weather-driven grip
// (wetness, snow, ice) stays with PHYSIS: a host may map PHYSIS surface conditions to these names.
#include "engine/mechanics/VehicleControllers.h"
#include "engine/fledge/VehicleCare.h"
#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kVehicleMaxSurfaces=256,kVehicleMaxSurfaceZones=4096;

struct VehicleSurfaceDef{int64_t id=0;std::string name;Real grip=1_fx,rolling=1_fx;bool operator==(const VehicleSurfaceDef&)const=default;};
// Ascending id, unique names; id 0 ("default", grip 1, rolling 1) always exists.
struct VehicleSurfaceTable{std::vector<VehicleSurfaceDef> surfaces;bool operator==(const VehicleSurfaceTable&)const=default;};
// Axis-aligned rectangle in the host's ground units (x, z). Later zones win where zones overlap.
struct VehicleSurfaceZone{Real minX,minZ,maxX,maxZ;int64_t surface=0;bool operator==(const VehicleSurfaceZone&)const=default;};

// Fledge reads these in place.
static_assert(sizeof(VehicleSurfaceDef)%8==0&&offsetof(VehicleSurfaceDef,rolling)==offsetof(VehicleSurfaceDef,grip)+8&&sizeof(VehicleSurfaceZone)==40&&sizeof(VehicleWheelDef)%8==0);

inline VehicleSurfaceTable defaultVehicleSurfaces(){
    VehicleSurfaceTable out;std::array<Real,22> numbers;fledge::usualRoads<Real>(numbers);const auto names=fledge::roadNames();
    for(std::size_t i=0,at=0;i<numbers.size()/2;++i){const auto end=std::min(names.find('\n',at),names.size());out.surfaces.push_back({int64_t(i),names.substr(at,end-at),numbers[2*i],numbers[2*i+1]});at=end+1;}
    return out;
}
inline bool valid(const VehicleSurfaceTable& t){
    if(t.surfaces.size()>kVehicleMaxSurfaces)return false;
    std::vector<std::string> names;names.reserve(t.surfaces.size());for(const auto& s:t.surfaces)names.push_back(s.name);
    return fledge::soundRoads<Real>(fledge::listOf(t.surfaces),int32_t(offsetof(VehicleSurfaceDef,grip)/8),names);
}
inline const VehicleSurfaceDef* vehicleSurface(const VehicleSurfaceTable& t,int64_t id){const auto i=fledge::foundRoad(fledge::listOf(t.surfaces),id);return i<0?nullptr:&t.surfaces[std::size_t(i)];}
// -1 when the name is unknown.
inline int64_t vehicleSurfaceId(const VehicleSurfaceTable& t,std::string_view name){
    for(const auto& s:t.surfaces)if(s.name==name)return s.id;return -1;
}
// Surface id at a ground point: the last zone containing it (edges inclusive), else `fallback`.
inline int64_t vehicleSurfaceAt(std::span<const VehicleSurfaceZone> zones,Real x,Real z,int64_t fallback=0){return fledge::roadAt<Real>(fledge::memoryOf(zones),x,z,fallback);}
namespace vehicleDetail {
inline void applySurface(const VehicleSurfaceDef* s,VehicleWheelContact& w){w.surface=s?s->id:0;w.grip=s?s->grip:1_fx;w.rolling=s?s->rolling:1_fx;}
}
// Writes the surface's grip, rolling and id into a wheel contact (unknown ids act as "default").
inline void applyVehicleSurface(const VehicleSurfaceTable& t,int64_t id,VehicleWheelContact& w){vehicleDetail::applySurface(vehicleSurface(t,id),w);}
// Per-wheel contacts of a wheeled vehicle from surface zones: every wheel takes `k.grounded` and the surface under its
// world point (metres; the zones in host units: zone = metres / metresPerUnit), else `fallback`. Leaves k untouched
// for other kinds or without zones and with fallback 0 (the legacy contacts, bit for bit).
inline void vehicleWheelSurfaces(const VehicleControllerDef& d,const VehicleState& s,const VehicleSurfaceTable& t,std::span<const VehicleSurfaceZone> zones,
    VehicleContacts& k,int64_t fallback=0,Real metresPerUnit=1_fx){
    if(d.kind!=VehicleKind::Wheeled||(zones.empty()&&fallback==0)||metresPerUnit<=Real{})return;
    const auto& wheels=d.wheeled.wheels;
    if(k.wheels.size()!=wheels.size()){k.wheels.assign(wheels.size(),VehicleWheelContact{});for(auto& w:k.wheels)w.grounded=k.grounded;}
    std::array<int32_t,kVehicleMaxWheels> few;std::vector<int32_t> more;std::span<int32_t> under(few);
    if(wheels.size()>few.size()){more.resize(wheels.size());under=more;}
    under=under.first(wheels.size());
    fledge::roadsUnder<Real>(fledge::listOf(t.surfaces),fledge::memoryOf(zones),s.position.x,s.position.z,s.yaw,fledge::listOf(wheels),fallback,metresPerUnit,under);
    for(std::size_t i=0;i<wheels.size();++i)vehicleDetail::applySurface(under[i]<0?nullptr:&t.surfaces[std::size_t(under[i])],k.wheels[i]);
}
}
