#pragma once
// Edits of the layers of a map: one item for each of w by h cells, rows from top to bottom. Written in Fledge (cells.fdg).
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

// A layer as bytes, `size` of them for each cell.
struct Cells {
    int w, h;
    std::span<uint8_t> at;
    int size;
    template <class Item> Cells(int width, int height, std::vector<Item>& items)
        : w(width), h(height), at(reinterpret_cast<uint8_t*>(items.data()), items.size() * sizeof(Item)), size(int(sizeof(Item))) {}
};

// For layers of one byte a cell.
void paintDisc(const Cells& cells, int x, int y, int radius, int item);
void paintRect(const Cells& cells, int x0, int y0, int x1, int y1, int item); // corners in any order, with both

void raiseCells(std::span<int16_t> heights, int w, int h, int x, int y, int radius, int by); // in 1/16 metre, from -160 to 320
std::vector<uint8_t> withLongerRamps(const Cells& cells, std::span<const int8_t> levels);

// Copies the left half over the right one, from column `first` on; `turned`: around the middle point.
void mirrorCells(const Cells& cells, int first, bool turned);

std::vector<uint8_t> resizedCells(const Cells& cells, int w, int h, int fill); // fill -1: what is at the edge next to a new cell
template <class Item> void resizeLayer(std::vector<Item>& items, int fromW, int fromH, int w, int h, int fill) {
    const auto made = resizedCells(Cells(fromW, fromH, items), w, h, fill);
    const auto* from = reinterpret_cast<const Item*>(made.data());
    items.assign(from, from + made.size() / sizeof(Item));
}

// Each step-th cell as a letter: `riches` over levels over cells, then names[i] at things[2 i], things[2 i + 1].
std::string mapLetters(const Cells& cells, std::span<const int8_t> levels, std::span<const uint8_t> riches, int step,
                       std::span<const int32_t> things, std::string_view names);

} // namespace nemi::fledge
