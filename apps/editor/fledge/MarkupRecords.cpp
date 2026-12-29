#include "MarkupRecords.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

static fl_arr_u8 bytes(std::string_view from) {
    return items(std::span(reinterpret_cast<const uint8_t*>(from.data()), from.size()));
}

std::string markupRecord(std::string_view surface, std::string_view words, std::string_view picture, std::string_view second) {
    const EditorMemory memory;
    fl_arr_u8 out{};
    need(nemi_editor_fdg_markup_record(given(surface), bytes(words), bytes(picture), bytes(second), &out));
    return text(out);
}

MarkupParts markupParts(std::string_view record) {
    const EditorMemory memory;
    Parts p{};
    need(nemi_editor_fdg_markup_parts(bytes(record), &p));
    const auto part = [&](int32_t from, int32_t size) { return record.substr(size_t(from), size_t(size)); };
    return {p.game != 0, part(p.at, p.text), part(p.at + p.text, p.picture), part(p.at + p.text + p.picture, p.second)};
}

bool markupRecordId(std::string_view id) {
    const BriefEditorMemory memory;
    return id.size() == 64 && nemi_editor_fdg_markup_is_id(given(id));
}

std::string markupSummary(std::string_view words) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_markup_summary(given(words)));
}

} // namespace nemi::fledge
