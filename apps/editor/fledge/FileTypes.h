#pragma once
// The type of project files on Linux, in Fledge (file_types.fdg), and words in documents of the interface (markup_words.fdg).
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

std::string desktopCommand(std::string_view program); // how the menu starts it with a file

// `kind`: the type, its icon, the file of the editor in the menu and its icon.
using FileKind = std::vector<std::string>;
std::string fileTypeXml(const FileKind& kind);
std::string desktopEntry(const FileKind& kind, std::string_view program);
// What mimeapps.list says about the program that opens the type (empty: nothing), and the list with the editor in that place.
std::string typeOpener(const FileKind& kind, std::string_view list);
std::string withOpener(const FileKind& kind, std::string_view list);

struct FileTypeState {
    bool registered = false, other = false; // `other`: the person chose another program
    std::string detail;
};
// The files of the desktop: the entry in the menu at `place` (`exists`: there is one), the type, the types it knows and the list.
struct DesktopFiles {
    std::string entry, type, known, list, place;
    bool exists = false;
};
FileTypeState fileTypeState(const FileKind& kind, std::string_view program, const DesktopFiles& files);

// Words of a document that no translation reaches: outside of tags, comments, the title and {{ }}.
std::vector<std::string> fixedWords(std::string_view markup);

} // namespace nemi::fledge
