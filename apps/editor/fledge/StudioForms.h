#pragma once
// What the pages of Studio may send for a project, one value at a time. The code is Fledge (studio_forms.fdg); its group of the same name
// (editorStep of EditorOps.h) checks whole requests: "map_light", "light", "rig", "material", "macro", "macro_shown".
#include <cstdint>
#include <string_view>

namespace nemi::fledge {

enum class StudioForm : int32_t { Lighting /* of the whole map */, Light, Material, NewMaterial };

bool studioFormName(std::string_view name); // of a file that Studio makes: 1 to 64 letters, digits, "_" and "-"
bool studioFormNumber(StudioForm form, std::string_view key, double value);
bool studioFormText(StudioForm form, std::string_view key, std::string_view value); // not "alpha" of a material, see parseMaterialBlend
bool studioFormFlag(StudioForm form, std::string_view key); // may be true or false
bool studioMaterialPicture(std::string_view key); // is a place of a material for a picture

// The facing of the map, clockwise from above, as the angle of a Transform and back; from 0 to less than 360.
double studioFacingToYaw(double facing);

} // namespace nemi::fledge
