#include "Wizard.h"
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
using namespace detail;

std::string wizardPart(std::string_view part, const JsonRows& game) {
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_wizard(given(part), items(std::span(reinterpret_cast<const uint8_t*>(game.texts.data()), game.texts.size())), {const_cast<int32_t*>(&game.rows.data()->kind), int64_t(game.rows.size() * 4)}, &out));
    return {out.ptr, size_t(out.len)};
}

std::string wizardSkin(std::span<const uint8_t> px, std::string_view keyArt, std::string_view menu) {
    const EditorMemory memory;
    const fl_str out = nemi_editor_fdg_wizard_skin(items(px), given(keyArt), given(menu));
    return {out.ptr, size_t(out.len)};
}

} // namespace nemi::fledge
