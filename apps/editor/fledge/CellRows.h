#pragma once
// Layers of a map as the texts of its document: a row for each line of cells. Written in Fledge (cell_rows.fdg).
#include "Cells.h"

namespace nemi::fledge {

// The texts of the rows one after another; that of row i ends at ends[i].
struct CellRows {
    std::string letters;
    std::vector<int32_t> ends;
    void add(const std::string& row) {
        letters += row;
        ends.push_back(int32_t(letters.size()));
    }
};

enum class CellKind { Cells, Levels, Regions }; // letters, digits, letters with a space for none

// Missing rows and what a layer cannot have leave the cells as they are.
void readRows(const CellRows& rows, const Cells& cells, CellKind kind);
void readFieldRows(const CellRows& rows, int w, int h, std::span<int8_t> kinds, std::span<uint8_t> amounts, int number);

// Parts of old maps: a field as a disc, ground as a rectangle with a name.
void roundField(int w, int h, std::span<int8_t> kinds, std::span<uint8_t> amounts, int number, int x, int y, int radius);
void oldRect(const Cells& cells, std::string_view kind, int x, int y, int wide, int high);

// All rows of a layer for a document, each as long as the map is wide.
bool layerMatters(std::span<const char> cells, char usual); // something else than `usual`
std::string levelRows(std::span<const int8_t> levels);
std::string fieldRows(std::span<const int8_t> kinds, std::span<const uint8_t> amounts, int number); // empty: none of this resource

} // namespace nemi::fledge
