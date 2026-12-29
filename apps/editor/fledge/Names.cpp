#include "Names.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

bool isName(NameKind kind, std::string_view name) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_name_fits(int32_t(kind), given(name));
}

bool versionFits(std::string_view version, std::string_view range) {
    const BriefEditorMemory memory;
    bool fits = false;
    need(nemi_editor_fdg_name_version(given(version), given(range), &fits));
    return fits;
}

std::string pluginTitle(std::string_view id) {
    const BriefEditorMemory memory;
    return text(nemi_editor_fdg_name_title(given(id)));
}

std::string meantName(const std::vector<std::string>& names, std::string_view key) {
    GivenTexts list(names);
    const BriefEditorMemory memory;
    return text(nemi_editor_fdg_name_meant(list, given(key)));
}

std::vector<int32_t> missingWords(std::string_view all, const std::vector<std::string>& words) {
    GivenTexts list(words);
    const EditorMemory memory;
    const fl_arr_u8 bytes{reinterpret_cast<uint8_t*>(const_cast<char*>(all.data())), int64_t(all.size())}; // only read
    return copiedAs<int32_t>(nemi_editor_fdg_name_missing(bytes, list));
}

std::string materialFileName(std::string_view material) {
    const BriefEditorMemory memory;
    return text(nemi_editor_fdg_name_material(given(material)));
}

} // namespace nemi::fledge
