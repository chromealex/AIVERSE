// What Studio may set in a material, one value at a time; no paths, no shaders. A whole patch: `material` of the group "studio_forms".
// The rules are Fledge (apps/editor/fledge/studio_forms.fdg).
#pragma once
#include "apps/editor/fledge/StudioForms.h"
#include "engine/render/MaterialBlend.h"

namespace nemi::studio {
inline bool studioMaterialTextureKey(std::string_view key) { return fledge::studioMaterialPicture(key); }
inline bool validStudioMaterialPreset(std::string_view preset) { return fledge::studioFormText(fledge::StudioForm::NewMaterial, "preset", preset); }
inline bool validStudioMaterialName(std::string_view name) { return fledge::studioFormName(name); }
inline bool validStudioMaterialNumber(std::string_view key, double value) { return fledge::studioFormNumber(fledge::StudioForm::Material, key, value); }
inline bool validStudioMaterialBoolean(std::string_view key) { return fledge::studioFormFlag(fledge::StudioForm::Material, key); }
inline bool validStudioMaterialText(std::string_view key, std::string_view value) {
    render::AlphaMode mode;
    if (key == "alpha") return render::parseMaterialBlend(value, mode);
    return fledge::studioFormText(fledge::StudioForm::Material, key, value);
}
} // namespace nemi::studio
