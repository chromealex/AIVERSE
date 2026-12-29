#include "FileTypes.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {

std::string made(std::string_view what, const FileKind& kind, std::string_view of) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_type_text(given(what), GivenTexts(kind), given(of)));
}

} // namespace

std::string desktopCommand(std::string_view program) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_type_command(given(program)));
}

std::string fileTypeXml(const FileKind& kind) { return made("type", kind, {}); }
std::string desktopEntry(const FileKind& kind, std::string_view program) { return made("entry", kind, program); }
std::string typeOpener(const FileKind& kind, std::string_view list) { return made("opener", kind, list); }
std::string withOpener(const FileKind& kind, std::string_view list) { return made("list", kind, list); }

FileTypeState fileTypeState(const FileKind& kind, std::string_view program, const DesktopFiles& f) {
    const EditorMemory memory;
    const std::string state = text(nemi_editor_fdg_type_state(GivenTexts(kind), given(program), given(f.entry), given(f.type), given(f.known),
                                                              given(f.list), given(f.place), f.exists));
    return {state[0] == '1', state[0] == '2', state.substr(1)};
}

std::vector<std::string> fixedWords(std::string_view markup) {
    const EditorMemory memory;
    return texts(nemi_editor_fdg_markup_words(items(std::span(reinterpret_cast<const uint8_t*>(markup.data()), markup.size()))));
}

} // namespace nemi::fledge
