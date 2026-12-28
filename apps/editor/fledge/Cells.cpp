#include "Cells.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

void paintDisc(const Cells& cells, int x, int y, int radius, int item) {
    const EditorMemory memory;
    nemi_editor_fdg_cells_disc(cells.w, cells.h, items(cells.at), x, y, radius, uint8_t(item));
}

void paintRect(const Cells& cells, int x0, int y0, int x1, int y1, int item) {
    const EditorMemory memory;
    nemi_editor_fdg_cells_rect(cells.w, cells.h, items(cells.at), x0, y0, x1, y1, uint8_t(item));
}

void raiseCells(std::span<int16_t> heights, int w, int h, int x, int y, int radius, int by) {
    const EditorMemory memory;
    nemi_editor_fdg_cells_raise(w, h, items(heights), x, y, radius, by);
}

std::vector<uint8_t> withLongerRamps(const Cells& cells, std::span<const int8_t> levels) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_cells_ramps(cells.w, cells.h, items(cells.at), items(levels)));
}

void mirrorCells(const Cells& cells, int first, bool turned) {
    const EditorMemory memory;
    nemi_editor_fdg_cells_mirror(cells.w, cells.h, items(cells.at), cells.size, first, turned);
}

std::vector<uint8_t> resizedCells(const Cells& cells, int w, int h, int fill) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_cells_resized(cells.w, cells.h, items(cells.at), cells.size, w, h, fill));
}

std::string mapLetters(const Cells& cells, std::span<const int8_t> levels, std::span<const uint8_t> riches, int step,
                       std::span<const int32_t> things, std::string_view names) {
    const EditorMemory memory;
    const std::span<const uint8_t> letters(reinterpret_cast<const uint8_t*>(names.data()), names.size());
    return text(nemi_editor_fdg_cells_letters(cells.w, cells.h, items(cells.at), items(levels), items(riches), step, items(things),
                                              items(letters)));
}

} // namespace nemi::fledge
