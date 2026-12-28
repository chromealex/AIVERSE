#include "Wizard.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::string wizardPart(std::string_view part, std::string_view game) {
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_wizard(given(part), given(game), &out));
    return {out.ptr, size_t(out.len)};
}

std::string wizardSkin(std::span<const uint8_t> px, std::string_view keyArt, std::string_view menu) {
    const EditorMemory memory;
    const fl_str out = nemi_editor_fdg_wizard_skin(items(px), given(keyArt), given(menu));
    return {out.ptr, size_t(out.len)};
}

} // namespace nemi::fledge
