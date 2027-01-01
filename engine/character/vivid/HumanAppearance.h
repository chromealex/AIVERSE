// VIVID appearance recipe: imported surface adjustments and presentation-only body shaping.
#pragma once
#include "engine/data/Json.h"
#include "engine/render/Model.h"
#include <map>
#include <span>
#include <string>
#include <vector>
namespace nemi::vivid {
// Every control: its key, name and range (engine/fledge/look_fields.fdg).
struct AppearanceField {std::string key;std::string label;float min,max,initial;};
const std::vector<AppearanceField>& appearanceFields();
// Resolve old v1 profiles at import, including the coverage-core copies of cards.
std::string strandRole(const std::string& name);
struct HumanAppearance {
 std::map<std::string,float> values;
 std::map<std::string,std::string> materials;
 std::string hairstyle; // Project asset GUID, resolved by the wardrobe owner.
 float get(const std::string& key) const;
 std::vector<float> all() const; // of every control, in the order of appearanceFields()
 static HumanAppearance fromJson(const Json& j);
 Json toJson() const;
 static Json schema();
};
// Distances above the floor on the reference Y-up model, in centimetres.
struct HumanBodyMeasurements {
 float sourceCm, heightCm, kneeCm, hipCm;
 static HumanBodyMeasurements fromJson(const Json& m);
};
HumanBodyMeasurements measureHumanBody(const HumanAppearance&, float sourceCm);
void fitHumanBody(HumanAppearance&, HumanBodyMeasurements);
// Resolve a saved profile against the requested model height. Never persist
// these derived values: the same profile can be applied to another model.
Json humanLookMeasurements(const Json& look, const Json& sourceCm);
// Apply once to a fresh unpublished model. Does not change textures, geometry or gameplay.
void applyHumanAppearance(render::Model&,const HumanAppearance&);
// Post-animation presentation deformation. Upright Y-up full body only; all garment
// skeletons receive the same world-space field. Does not mutate bind data/Animator.
void applyHumanBody(const render::Model&,const HumanAppearance&,std::span<render::mat4>);
} // namespace nemi::vivid

namespace nemi::vivid {
// Operates on an unpublished CPU candidate; caller discards it on failure.
void bakeHumanAppearance(render::Model&,const HumanAppearance&,int maxTextureSize=1024);
}
