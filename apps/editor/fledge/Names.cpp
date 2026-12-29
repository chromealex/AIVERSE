#include "Names.h"
#include "Call.h"

#include <memory>

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::string_view text) { // only read
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(text.data())), int64_t(text.size())};
}

// The text that `write` puts into memory for `most` bytes.
template <class Write> std::string made(size_t most, Write write) {
    uint8_t small[512];
    std::unique_ptr<uint8_t[]> large;
    if (most > sizeof small) large.reset(new uint8_t[most]);
    uint8_t* room = large ? large.get() : small;
    const BriefEditorMemory memory;
    const int32_t size = write(fl_arr_u8{room, int64_t(most)});
    return {reinterpret_cast<const char*>(room), size_t(size)};
}
} // namespace

bool isName(NameKind kind, std::string_view name) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_name_fits(int32_t(kind), bytes(name));
}

bool versionFits(std::string_view version, std::string_view range) {
    const BriefEditorMemory memory;
    bool fits = false;
    need(nemi_editor_fdg_name_version(given(version), given(range), &fits));
    return fits;
}

std::string pluginTitle(std::string_view id) {
    return made(id.size(), [&](fl_arr_u8 out) { return nemi_editor_fdg_name_title(bytes(id), out); });
}

std::string meantName(const std::vector<std::string>& names, std::string_view key) {
    GivenTexts list(names);
    const BriefEditorMemory memory;
    return text(nemi_editor_fdg_name_meant(list, given(key)));
}

std::vector<int32_t> missingWords(std::string_view all, const std::vector<std::string>& words) {
    GivenTexts list(words);
    const EditorMemory memory;
    return copiedAs<int32_t>(nemi_editor_fdg_name_missing(bytes(all), list));
}

std::string materialFileName(std::string_view material) {
    return made(3 * material.size() + 32, [&](fl_arr_u8 out) { return nemi_editor_fdg_name_material(bytes(material), out); });
}

} // namespace nemi::fledge
