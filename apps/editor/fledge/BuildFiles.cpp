#include "BuildFiles.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<FileOrder> fileOrders(const std::string& game, const std::string& target, const std::vector<std::string>& paths,
                                  const std::vector<std::string>& fixed) {
    GivenTexts all(paths), kept(fixed);
    const EditorMemory memory;
    fl_arr_Order made{};
    need(nemi_editor_fdg_build_orders(given(game), given(target), all, kept, &made));
    return copiedAs<FileOrder>(made);
}

PictureSize orderedSize(int w, int h, const FileOrder& order) {
    const auto size = nemi_editor_fdg_build_shrunk(w, h, value(order));
    return {size.w, size.h};
}

std::vector<std::string> namedFiles(std::string_view document, Names what) {
    const EditorMemory memory;
    const fl_arr_u8 bytes{reinterpret_cast<uint8_t*>(const_cast<char*>(document.data())), int64_t(document.size())}; // only read
    return texts(nemi_editor_fdg_build_named(bytes, int32_t(what)));
}

std::vector<std::string> spriteSheetImages(const std::string& css, const std::string& path) {
    const EditorMemory memory;
    return texts(nemi_editor_fdg_build_style_sheets(given(css), given(path)));
}

bool isNotice(std::string_view name) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_build_notice(given(name));
}

} // namespace nemi::fledge
