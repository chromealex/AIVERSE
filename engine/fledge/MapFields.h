// Fields over a map (map_fields.fdg) for engine/game/GridFields.cpp: one whole number for each cell and layer, in blocks of 16 by 16 cells. The lists stay
// the caller's; each call tells what the caller must do in the rest of the game.
#pragma once
#include "engine/core/Fixed.h"
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct FieldBoard {
    int32_t w = 0, h = 0, layers = 1, across = 0, down = 0;   // cells, layers, blocks
    int32_t usual = 0, least = 0, most = 0;  // numbers of a cell
    int32_t stops = 0;                       // from this number on nobody can walk there (with `stopped`)
    std::span<int32_t> values = {};
    std::span<uint16_t> live = {};           // for each block: cells that do not have the usual number
    std::span<uint8_t> dirty = {}, stopped = {}; // blocks that changed; cells that stop
    std::span<const int32_t> hooks = {};     // three numbers for each: its name, a number, and 1 if it waits for a fall
};

enum class FieldStep : int32_t { Decay, Diffuse, Spread, Flow, Consume };
struct FieldRule {
    FieldStep kind = FieldStep::Decay;
    bool eight = false, needsFuel = false;
    int32_t amount = 0, percent = 0, rate = 0;
    int32_t above = 1, below = 1, set = 1, chance = 0, fuelChance = 0, fuelLeast = 1;
    int32_t shallow = 0, out = 0;
    int64_t scale = 65536;                   // of the chance to spread, in 1/65536
};

// What happened: cells that stop somebody now or not any more, and hooks, in the order of the changes. `name` is -1 for the field, -2 for the other one, or
// the hook.
struct FieldEvent { int32_t name, a, b, c; };   // the cell and 1 or 0; or the layer, the cell and the new number
struct FieldChanges {
    int32_t changed = 0, otherChanged = 0, looked = 0;   // numbers that changed, and cells that were looked at
    std::vector<FieldEvent> events;
};

// `other` is the field that burns, `ground` the height of each cell for water, `fuel` marks of cells that burn, `random` the state and step of a stream,
// `change` one zero for each cell (for water), and again after it.
FieldChanges fieldStep(const FieldBoard& field, const FieldBoard* other, const FieldRule& rule, std::span<const int64_t> ground, std::span<const uint8_t> fuel,
                       std::span<int64_t, 2> random, std::span<int64_t> change);
// mode 0 sets, 1 adds, 2 takes the larger one.
FieldChanges fieldWrite(const FieldBoard& field, int32_t index, int32_t v, int mode);
FieldChanges fieldTake(const FieldBoard& field, std::span<const int32_t> values);   // all at once, as they are
FieldChanges fieldBox(const FieldBoard& field, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t layer, int32_t v, int mode);
FieldChanges fieldCircle(const FieldBoard& field, Real x, Real z, Real radius, int32_t cellSize, int32_t layer, int32_t v, int mode);
// Cells with at least `least`, once or (each) for every layer that has it: the layer times all cells, plus the cell.
std::vector<int32_t> fieldCells(const FieldBoard& field, int32_t least, bool each);
int64_t fieldSum(std::span<const int32_t> values, int32_t least, bool scaled);
void fieldCount(const FieldBoard& field);
std::vector<int32_t> fieldRuns(std::span<const int32_t> values);   // how many and which, again and again
std::string fieldText(std::span<const int32_t> values);            // the same as text: "0*12 7 0*3"
bool fieldFromText(std::string_view text, std::span<int32_t> cells);   // false: not such a text, or not so many cells

} // namespace nemi::fledge
