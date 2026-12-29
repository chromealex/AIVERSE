// Calls of map_fields.fdg.
#include "MapFields.h"
#include "Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::items;
using detail::value;

namespace {
::MapField shape(const FieldBoard& b) {
    return {.w = b.w, .h = b.h, .layers = b.layers, .across = b.across, .down = b.down, .usual = b.usual, .least = b.least, .most = b.most, .stops = b.stops};
}
FieldChanges changes(const fl_arr_int& log) {
    FieldChanges out;
    if (log.len < 3) return out;
    out.changed = log.ptr[0];
    out.otherChanged = log.ptr[1];
    out.looked = log.ptr[2];
    out.events.reserve(size_t(log.len - 3) / 4);
    for (int64_t i = 3; i + 4 <= log.len; i += 4) out.events.push_back({log.ptr[i], log.ptr[i + 1], log.ptr[i + 2], log.ptr[i + 3]});
    return out;
}
} // namespace

#define BOARD(b) shape(b), items((b).values), items((b).live), items((b).dirty), items((b).stopped), items((b).hooks)

FieldChanges fieldStep(const FieldBoard& field, const FieldBoard* other, const FieldRule& r, std::span<const int64_t> ground, std::span<const uint8_t> fuel,
                       std::span<int64_t, 2> random, std::span<int64_t> change) {
    const SmallMemory memory;
    static constexpr FieldBoard none{};
    const FieldBoard& food = other ? *other : none;
    const ::FieldRule rule{.scale = r.scale, .kind = int32_t(r.kind), .amount = r.amount, .percent = r.percent, .rate = r.rate, .above = r.above,
                           .below = r.below, .set = r.set, .chance = r.chance, .fuel_chance = r.fuelChance, .fuel_least = r.fuelLeast,
                           .shallow = r.shallow, .out = r.out, .eight = r.eight, .needs_fuel = r.needsFuel};
    return changes(nemi_fdg_map_field_step(BOARD(field), BOARD(food), rule, items(ground), items(fuel), items(random), items(change)));
}

FieldChanges fieldWrite(const FieldBoard& field, int32_t index, int32_t v, int mode) {
    const SmallMemory memory;
    if (field.stopped.empty() && field.hooks.empty()) {
        FieldChanges out;
        out.changed = nemi_fdg_map_field_put(shape(field), items(field.values), items(field.live), items(field.dirty), index, v, mode);
        return out;
    }
    return changes(nemi_fdg_map_field_write(BOARD(field), index, v, mode));
}
FieldChanges fieldTake(const FieldBoard& field, std::span<const int32_t> values) {
    const SmallMemory memory;
    return changes(nemi_fdg_map_field_take(BOARD(field), items(values)));
}
FieldChanges fieldBox(const FieldBoard& field, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t layer, int32_t v, int mode) {
    const SmallMemory memory;
    return changes(nemi_fdg_map_field_box(BOARD(field), x0, y0, x1, y1, layer, v, mode));
}
FieldChanges fieldCircle(const FieldBoard& field, Real x, Real z, Real radius, int32_t cellSize, int32_t layer, int32_t v, int mode) {
    const SmallMemory memory;
    return changes(detail::pick<Real>(nemi_fdg_map_field_circle, nemi_fdg_map_field_circle_float)(BOARD(field), value(x), value(z), value(radius), cellSize,
                                                                                                  layer, v, mode));
}

std::vector<int32_t> fieldCells(const FieldBoard& field, int32_t least, bool each) {
    const SmallMemory memory;
    return detail::copiedAs<int32_t>(nemi_fdg_map_field_cells(shape(field), items(field.values), items(field.live), least, each));
}
int64_t fieldSum(std::span<const int32_t> values, int32_t least, bool scaled) {
    const SmallMemory memory;
    return nemi_fdg_map_field_sum(items(values), 0, int32_t(values.size()), least, scaled);
}
void fieldCount(const FieldBoard& field) {
    const SmallMemory memory;
    nemi_fdg_map_field_count(shape(field), items(field.values), items(field.live));
}
std::vector<int32_t> fieldRuns(std::span<const int32_t> values) {
    const SmallMemory memory;
    return detail::copiedAs<int32_t>(nemi_fdg_map_field_runs(items(values)));
}
std::string fieldText(std::span<const int32_t> values) {
    const SmallMemory memory;
    return detail::text(nemi_fdg_map_field_text(items(values)));
}
bool fieldFromText(std::string_view text, std::span<int32_t> cells) {
    const SmallMemory memory;
    return nemi_fdg_map_field_read(detail::given(text), items(cells));
}

} // namespace nemi::fledge
