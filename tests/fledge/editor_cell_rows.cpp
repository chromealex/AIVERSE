// Layers of a map as the texts of its document (apps/editor/fledge/CellRows.h). nemi_tests has whole maps.
#include "apps/editor/fledge/CellRows.h"
#include <cstdio>
using namespace nemi::fledge;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}
static CellRows rows(std::initializer_list<const char*> list) {
    CellRows out;
    for (const char* row : list) out.add(row);
    return out;
}
static std::string all(const std::vector<char>& cells) { return {cells.begin(), cells.end()}; }

int main() {
    std::vector<char> cells(12, '.');
    readRows(rows({"~~~~", "#", "", "too long"}), {4, 3, cells}, CellKind::Cells);
    check(all(cells) == "~~~~#.......", "short, missing and extra rows");
    readRows(rows({"A  B"}), {4, 3, cells}, CellKind::Regions);
    check(all(cells) == "A..B#.......", "a space is no region");
    std::vector<int8_t> levels(12, 0);
    readRows(rows({"0123", "9x/:", "4444"}), {4, 3, levels}, CellKind::Levels);
    check(levelRows(levels) == "012390004444", "levels there and back");
    levels[0] = 20, levels[1] = -3;
    check(levelRows(levels).substr(0, 2) == "90", "a level has one digit");

    std::vector<int8_t> kinds(12, -1);
    std::vector<uint8_t> amounts(12, 0);
    readFieldRows(rows({"0120", "9"}), 4, 3, kinds, amounts, 1);
    readFieldRows(rows({"0300"}), 4, 3, kinds, amounts, 0);
    check(fieldRows(kinds, amounts, 0) == "030000000000" && fieldRows(kinds, amounts, 1) == "002090000000", "the later field wins");
    check(kinds[0] == -1 && fieldRows(kinds, amounts, 2).empty(), "no field");
    roundField(4, 3, kinds, amounts, 2, 0, 0, 2);
    check(fieldRows(kinds, amounts, 2) == "983086003000", "a disc of old maps");
    roundField(4, 3, kinds, amounts, 2, 0, 0, -1);

    oldRect({4, 3, cells}, "water", 2, 1, 9, 1);
    oldRect({4, 3, cells}, "?", -1, 2, 2, 1);
    oldRect({4, 3, cells}, "rock", 0, 0, 0, 3);
    oldRect({4, 3, cells}, "unknown", 0, 0, 1, 1);
    check(all(cells) == "...B#.~~?...", "rectangles of old maps");
    check(layerMatters(cells, '.') && !layerMatters(std::vector<char>(5, '.'), '.'), "an empty layer");
    if (!failed) std::puts("ok");
    return failed != 0;
}
