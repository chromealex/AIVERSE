#include "CellRows.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::span<const char> list) { // only read
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(list.data())), int64_t(list.size())};
}

std::string letters(const fl_arr_u8& from) {
    return from.len ? std::string(reinterpret_cast<const char*>(from.ptr), size_t(from.len)) : std::string();
}
} // namespace

void readRows(const CellRows& rows, const Cells& cells, CellKind kind) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_rows_read(bytes(rows.letters), items(std::span(rows.ends)), cells.w, cells.h, items(cells.at), int(kind));
}

void readFieldRows(const CellRows& rows, int w, int h, std::span<int8_t> kinds, std::span<uint8_t> amounts, int number) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_rows_read_field(bytes(rows.letters), items(std::span(rows.ends)), w, h, items(kinds), items(amounts), number);
}

void roundField(int w, int h, std::span<int8_t> kinds, std::span<uint8_t> amounts, int number, int x, int y, int radius) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_rows_round_field(w, h, items(kinds), items(amounts), number, x, y, radius);
}

void oldRect(const Cells& cells, std::string_view kind, int x, int y, int wide, int high) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_rows_old_rect(cells.w, cells.h, items(cells.at), given(kind), x, y, wide, high);
}

bool layerMatters(std::span<const char> cells, char usual) {
    return nemi_editor_fdg_rows_matter(bytes(cells), uint8_t(usual));
}

std::string levelRows(std::span<const int8_t> levels) {
    const EditorMemory memory;
    return letters(nemi_editor_fdg_rows_digits(items(levels)));
}

std::string fieldRows(std::span<const int8_t> kinds, std::span<const uint8_t> amounts, int number) {
    const EditorMemory memory;
    return letters(nemi_editor_fdg_rows_field(items(kinds), items(amounts), number));
}

} // namespace nemi::fledge
