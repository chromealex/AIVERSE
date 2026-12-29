#pragma once
// Presentation-only authoring light rigs. No scene/gameplay state or asset mutation.
#include "engine/render/Renderer3D.h"
#include "engine/render/AdaptiveShadowResolution.h"
#include "engine/data/Json.h"
#include <array>
#include <string>
#include <stdexcept>
namespace nemi::vivid {
struct HumanStudioPreset {
 const char* id;const char* label;
 render::float3 keyDirection,keyColor;float key;
 render::float3 ambient,background;
 std::array<render::PointLight,3> lights;
};
const std::array<HumanStudioPreset,8>& humanStudioPresets();
struct HumanStudioLighting {
 std::string preset="neutral";float rotation=0,gain=1;bool backdrop=true;
 const HumanStudioPreset& rig() const {for(const auto& p:humanStudioPresets())if(preset==p.id)return p;throw std::invalid_argument("Unknown studio light preset");}
 Json toJson() const {auto j=Json::object();j.set("preset",Json::string(preset));j.set("rotation",Json::number(double(rotation)));j.set("gain",Json::number(double(gain)));j.set("backdrop",Json::fromBool(backdrop));return j;}
 static HumanStudioLighting fromJson(const Json& j){
  if(!j.isObject())throw std::invalid_argument("Studio lighting must be an object");
  for(const auto& [k,v]:j.members())if(k!="preset"&&k!="rotation"&&k!="gain"&&k!="backdrop")throw std::invalid_argument("Unknown studio lighting field");
  HumanStudioLighting out;out.preset=j.getStr("preset");(void)out.rig();
  auto number=[&](const char* k,float lo,float hi){const auto& v=j[k];if(!v.isNumber()||!std::isfinite(v.toDouble())||v.toDouble()<lo||v.toDouble()>hi)throw std::invalid_argument("Studio lighting value out of range");return float(v.toDouble());};
  out.rotation=number("rotation",-180,180);out.gain=number("gain",.25f,2);
  if(j["backdrop"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid backdrop toggle");out.backdrop=j.getBool("backdrop");return out;
 }
 Json describe()const {auto j=Json::object(),items=Json::array();for(const auto& p:humanStudioPresets()){auto item=Json::object();item.set("id",Json::string(p.id));item.set("label",Json::string(p.label));item.set("sources",Json::number(int64_t(4)));items.push(item);}j.set("settings",toJson());j.set("presets",items);return j;}
};
void applyHumanStudioLighting(render::Renderer3D& renderer,const HumanStudioLighting& settings,render::float3 foot,float height);
// The same rig for a scene that cannot hand its sun and classic point lights to one person (a museum hall
// with a baked light grid, several people): world point lights per person, published by the host as
// dynamic (Luma) sources. The directional key becomes a broad soft point light keyDistance x height from
// the head along keyDirection; every light is scaled so that its irradiance at the head matches the studio
// rig (window^2 / (1 + d^2) falloff of the grid / Luma lights). yawRadians turns the rig with the person
// (model +Z = face), on top of settings.rotation. Index 0 = key, 1..3 = the preset's lights.
struct HumanStudioPointLight {render::float3 position,color;float intensity=0,radius=1,sourceRadius=0;};
std::array<HumanStudioPointLight,4> humanStudioPointLights(const HumanStudioLighting& settings,render::float3 foot,float height,float yawRadians,
                                                             float keyDistance=1.6f);
// Call once per presented view after lighting setup. Coverage includes the
// renderer fitting margin and the diagonal of our fixed character-stage box.
inline void updateHumanStudioShadows(render::Renderer3D& renderer,
                                    render::AdaptiveShadowResolution& policy,
                                    float height,int viewportHeight) {
 if(renderer.shadowQuality()!=render::ShadowQuality::High)return;
 const auto& camera=renderer.camera();
 const float coverage=2.44f*std::max(.01f,height)+2.f;
 const float demand=render::shadowTexelDemand(coverage,float(viewportHeight),camera.distance,camera.fovY);
 if(policy.update(demand)) (void)renderer.setShadowMapSize(policy.resolution);
}
// Unit-height cyclorama: smooth quarter circle from horizontal floor to wall.
render::MeshBuilder humanStudioCyclorama(render::float3 foot={},float height=1);
}
