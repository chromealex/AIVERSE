#pragma once
// Edits of the layers of a map: one item for each of w by h cells, rows from top to bottom. Written in Fledge (cells.fdg).
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace nemi::fledge {

// A layer of one byte a cell.
struct Cells {
    int w, h;
    std::span<uint8_t> at;
    template <class Item> Cells(int width, int height, std::vector<Item>& items) : Cells(width, height, std::span<Item>(items)) {}
    template <class Item> Cells(int width, int height, std::span<Item> items)
        : w(width), h(height), at(reinterpret_cast<uint8_t*>(items.data()), items.size()) {
        static_assert(sizeof(Item) == 1);
    }
};

void paintDisc(const Cells& cells, int x, int y, int radius, int item);
void paintRect(const Cells& cells, int x0, int y0, int x1, int y1, int item); // corners in any order, with both

void raiseCells(std::span<int16_t> heights, int w, int h, int x, int y, int radius, int by); // in 1/16 metre, from -160 to 320
std::vector<char> withLongerRamps(std::span<const char> cells, int w, int h, std::span<const int8_t> levels);

// Copies the left half over the right one, from column `first` on; `turned`: around the middle point.
void mirrorItems(void* items, size_t count, int bytes, int w, int h, int first, bool turned); // 1, 2 or 4 bytes for a cell
template <class Item> void mirrorLayer(std::vector<Item>& items, int w, int h, int first, bool turned) {
    static_assert(std::is_trivially_copyable_v<Item>);
    mirrorItems(items.data(), items.size(), int(sizeof(Item)), w, h, first, turned);
}

// `edge`: new cells get what is at the edge next to them, not `fill`.
void resizeItems(const void* from, size_t count, int fromW, int fromH, void* to, int bytes, int w, int h, bool edge); // 1 or 2 bytes
template <class Item> void resizeLayer(std::vector<Item>& items, int fromW, int fromH, int w, int h, Item fill, bool edge = false) {
    static_assert(std::is_trivially_copyable_v<Item>);
    std::vector<Item> made(size_t(w) * size_t(h), fill);
    resizeItems(items.data(), items.size(), fromW, fromH, made.data(), int(sizeof(Item)), w, h, edge);
    items = std::move(made);
}

// The layers of a map that people and agents read as letters: a field is there where its number is not below 0 and its amount not 0.
struct LetterLayers {
    std::span<const char> cells;
    std::span<const int8_t> levels, fields;
    std::span<const uint8_t> amounts;
};

// Each step-th cell as a letter: fields over levels over cells, then names[i] at things[2 i], things[2 i + 1].
std::string mapLetters(const LetterLayers& layers, int w, int h, int step, std::span<const int32_t> things, std::string_view names);

} // namespace nemi::fledge
