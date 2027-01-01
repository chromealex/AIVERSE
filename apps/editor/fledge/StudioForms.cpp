#include "StudioForms.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

bool studioFormName(std::string_view name) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_form_name(given(name));
}

bool studioFormNumber(StudioForm form, std::string_view key, double value) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_form_number(int32_t(form), given(key), value);
}

bool studioFormText(StudioForm form, std::string_view key, std::string_view value) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_form_text(int32_t(form), given(key), given(value));
}

bool studioFormFlag(StudioForm form, std::string_view key) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_form_flag(int32_t(form), given(key));
}

bool studioMaterialPicture(std::string_view key) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_form_picture(given(key));
}

double studioFacingToYaw(double facing) { return nemi_editor_fdg_facing_to_yaw(facing); }

} // namespace nemi::fledge
