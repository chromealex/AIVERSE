#include "Cells.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
// Fledge does not write to it, except where the caller owns it.
fl_arr_u8 bytes(std::span<const char> list) {
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(list.data())), int64_t(list.size())};
}
} // namespace

void paintDisc(const Cells& cells, int x, int y, int radius, int item) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_cells_disc(cells.w, cells.h, items(cells.at), x, y, radius, uint8_t(item));
}

void paintRect(const Cells& cells, int x0, int y0, int x1, int y1, int item) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_cells_rect(cells.w, cells.h, items(cells.at), x0, y0, x1, y1, uint8_t(item));
}

void raiseCells(std::span<int16_t> heights, int w, int h, int x, int y, int radius, int by) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_cells_raise(w, h, items(heights), x, y, radius, by);
}

std::vector<char> withLongerRamps(std::span<const char> cells, int w, int h, std::span<const int8_t> levels) {
    const BriefEditorMemory memory;
    std::vector<char> out(cells.begin(), cells.end());
    nemi_editor_fdg_cells_ramps(w, h, bytes(cells), items(levels), bytes(std::span<const char>(out)));
    return out;
}

void mirrorItems(void* items, size_t count, int bytes, int w, int h, int first, bool turned) {
    const BriefEditorMemory memory;
    const auto n = int64_t(count);
    if (bytes == 1) nemi_editor_fdg_cells_mirror_8({static_cast<uint8_t*>(items), n}, w, h, first, turned);
    else if (bytes == 2) nemi_editor_fdg_cells_mirror_16({static_cast<int16_t*>(items), n}, w, h, first, turned);
    else if (bytes == 4) nemi_editor_fdg_cells_mirror_32({static_cast<int32_t*>(items), n}, w, h, first, turned);
    else throw std::invalid_argument("A layer of a map has 1, 2 or 4 bytes for a cell");
}

void resizeItems(const void* from, size_t count, int fromW, int fromH, void* to, int bytes, int w, int h, bool edge) {
    const BriefEditorMemory memory;
    void* old = const_cast<void*>(from); // only read
    const auto n = int64_t(count), made = int64_t(w) * h;
    if (bytes == 1)
        nemi_editor_fdg_cells_resized_8({static_cast<uint8_t*>(old), n}, fromW, fromH, {static_cast<uint8_t*>(to), made}, w, h, edge);
    else if (bytes == 2)
        nemi_editor_fdg_cells_resized_16({static_cast<int16_t*>(old), n}, fromW, fromH, {static_cast<int16_t*>(to), made}, w, h, edge);
    else throw std::invalid_argument("A layer of a map has 1 or 2 bytes for a cell");
}

std::string mapLetters(const LetterLayers& layers, int w, int h, int step, std::span<const int32_t> things, std::string_view names) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_cells_letters(w, h, bytes(layers.cells), items(layers.levels), items(layers.fields), items(layers.amounts), step,
                                              items(things), bytes(std::span(names.data(), names.size()))));
}

} // namespace nemi::fledge
