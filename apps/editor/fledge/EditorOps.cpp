#include "EditorOps.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<EditorOp> editorOps(std::string_view group) {
    const EditorMemory memory;
    std::vector<std::string> list = texts(nemi_editor_fdg_op_table(given(group)));
    std::vector<EditorOp> out;
    out.reserve(list.size() / 4);
    for (size_t i = 0; i + 3 < list.size(); i += 4) out.push_back({std::move(list[i]), std::move(list[i + 1]), std::move(list[i + 2]), std::move(list[i + 3])});
    return out;
}

std::string editorOpStep(std::string_view group, std::string_view name, std::string_view params, std::string_view around, std::string_view file) {
    const EditorMemory memory;
    fl_str step{};
    need(nemi_editor_fdg_op_step(given(group), given(name), given(params), given(around), items(std::span(reinterpret_cast<const uint8_t*>(file.data()), file.size())), &step));
    return text(step);
}

} // namespace nemi::fledge
