// The small rules of engine/gameplay over gameplay_settings.fdg, place_grid.fdg, picks.fdg, bag_rules.fdg, touch_screen.fdg and player_access.fdg.
#include "engine/fledge/Call.h"
#include "engine/fledge/GameplaySettings.h"
#include "engine/gameplay/ConstructionGrid.h"
#include "engine/gameplay/Input.h"
#include "engine/gameplay/Inventory.h"
#include "engine/gameplay/TouchAccessibility.h"
#include <algorithm>
#include <bit>

namespace nemi::fledge {
std::vector<std::string> readGameplaySettings(const std::string& json, std::span<std::int64_t> row) {
    const detail::ThreadMemory memory;
    return detail::texts(nemi_fdg_gameplay_settings(detail::given(json), detail::items(row)));
}
}

namespace nemi::lib::gameplay {
using namespace fledge::detail;
namespace {
template <class Said> Decision decision(const Said& s) { return {Reason(s.reason), s.about, s.needed, s.there}; }
std::optional<int64_t> spot(GridCell c) { return c.good ? std::optional(c.at) : std::nullopt; }
}

std::string_view reasonKey(Reason r) {
    static const std::vector<std::string> names = [] {
        const ThreadMemory memory;
        std::vector<std::string> out;
        for (int i = 0; i <= int(Reason::Cancelled) + 1; ++i) out.push_back(text(nemi_fdg_reason_key(i))); // the last is for a number that is no reason
        return out;
    }();
    return names[size_t(std::clamp(int(r), 0, int(names.size()) - 1))];
}

// ---------------------------------------------------------------- places to build

std::optional<std::int64_t> gridCell(std::int64_t world, ConstructionGrid grid) { return spot(nemi_fdg_grid_cell(world, grid.cellSize)); }
std::optional<Cell> gridCell(std::int64_t worldX, std::int64_t worldZ, ConstructionGrid grid) {
    const auto x = gridCell(worldX, grid), z = gridCell(worldZ, grid);
    return x && z ? std::optional(Cell{*x, *z}) : std::nullopt;
}
std::optional<std::int64_t> gridWorldMin(std::int64_t cell, ConstructionGrid grid) { return spot(nemi_fdg_grid_corner(cell, grid.cellSize)); }
std::optional<Placement> gridPlacement(std::int64_t worldX, std::int64_t worldZ, ConstructionGrid grid, Placement footprint) {
    const auto cell = gridCell(worldX, worldZ, grid);
    if (!cell) return std::nullopt;
    footprint.x = cell->x;
    footprint.z = cell->z;
    return footprint;
}
Decision detail::checkPlacement(const Placement& p, void (*look)(void*, std::int64_t, std::int64_t), void* with, std::span<std::int64_t, 4> seen) {
    static_assert(sizeof(Placement) == sizeof(GridHouse) && offsetof(Placement, maxSlope) == offsetof(GridHouse, steepest) &&
                  offsetof(Placement, requireTerritory) == offsetof(GridHouse, own_ground));
    return decision(nemi_fdg_grid_check(value(p), {look, with}, items(seen)));
}

// ---------------------------------------------------------------- picks

static_assert(sizeof(Binding) == sizeof(PickBinding) && offsetof(Binding, phase) == offsetof(PickBinding, phase) && offsetof(Binding, enabled) == offsetof(PickBinding, on));
static_assert(sizeof(InputEvent) == sizeof(PickKey) && offsetof(InputEvent, phase) == offsetof(PickKey, phase));

std::optional<std::int64_t> resolveInput(std::span<const Binding> bindings, const InputEvent& e) {
    const int at = nemi_fdg_pick_meant(items(bindings), value(e));
    return at < 0 ? std::nullopt : std::optional(bindings[size_t(at)].action);
}
std::int64_t deadzone(std::int64_t value, std::int64_t threshold) { return nemi_fdg_pick_past_still(value, threshold); }
void updateSelection(std::vector<std::int64_t>& selected, std::span<const std::int64_t> incoming, SelectionMode mode) {
    const ThreadMemory memory;
    selected = copiedAs<std::int64_t>(nemi_fdg_picked(items(std::span(selected)), items(incoming), int(mode)));
}
bool DragGesture::isDrag(std::int32_t x, std::int32_t y, std::int64_t threshold) const { return active && nemi_fdg_pick_drags(startX, startY, x, y, threshold); }

// ---------------------------------------------------------------- bags

namespace {
static_assert(sizeof(ItemType) == sizeof(BagKind) && offsetof(ItemType, slots) == offsetof(BagKind, places) && sizeof(ItemStack) == sizeof(BagStack));
BagLimits limits(const InventoryConfig& c) { return {int64_t(std::min<size_t>(c.slots, kMost)), c.maxWeight}; }
Items kinds(const ItemTypes& types) { return items(std::span(types)); }
template <class List> std::vector<ItemStack> stacks(const List& list) { return copiedAs<ItemStack>(list); }
}

Decision checkInventory(std::span<const ItemStack> bag, const InventoryConfig& c, const ItemTypes& types) {
    return decision(nemi_fdg_bag_check(items(bag), limits(c), kinds(types)));
}
Decision addItem(std::vector<ItemStack>& bag, const InventoryConfig& c, ItemStack item, const ItemTypes& types) {
    const ThreadMemory memory;
    BagSaid said[1];
    const auto next = nemi_fdg_bag_add(items(std::span(bag)), limits(c), kinds(types), value(item), items(std::span(said)));
    if (!said->reason) bag = stacks(next);
    return decision(*said);
}
Decision removeItem(std::vector<ItemStack>& bag, ItemStack item) {
    const ThreadMemory memory;
    BagSaid said[1];
    const auto next = nemi_fdg_bag_remove(items(std::span(bag)), value(item), items(std::span(said)));
    if (!said->reason) bag = stacks(next);
    return decision(*said);
}
Decision transferItem(std::vector<ItemStack>& from, std::vector<ItemStack>& to, const InventoryConfig& c, ItemStack item, const ItemTypes& types) {
    if (&from == &to) return {Reason::Invalid};
    const ThreadMemory memory;
    BagSaid said[1];
    int32_t left[1]{};
    const auto next = nemi_fdg_bag_move(items(std::span(from)), items(std::span(to)), limits(c), kinds(types), value(item), items(std::span(said)), items(std::span(left)));
    if (!said->reason) {
        const auto both = stacks(next);
        from.assign(both.begin(), both.begin() + left[0]);
        to.assign(both.begin() + left[0], both.end());
    }
    return decision(*said);
}
Decision equipItem(std::vector<ItemStack>& bag, std::vector<Equipment>& equipped, std::int64_t item, std::uint32_t slot, const ItemTypes& types) {
    const ThreadMemory memory;
    std::vector<int32_t> worn;
    for (const auto& e : equipped) worn.push_back(int32_t(e.slot));
    BagSaid said[1];
    const auto next = nemi_fdg_bag_wear(items(std::span(bag)), items(std::span(worn)), kinds(types), item, int32_t(slot), items(std::span(said)));
    if (!said->reason) {
        equipped.push_back({slot, item});
        bag = stacks(next);
    }
    return decision(*said);
}
Decision unequipItem(std::vector<ItemStack>& bag, std::vector<Equipment>& equipped, const InventoryConfig& config, std::uint32_t slot, const ItemTypes& types) {
    const auto it = std::find_if(equipped.begin(), equipped.end(), [&](const auto& e) { return e.slot == slot; });
    if (it == equipped.end()) return {Reason::Missing, slot};
    const auto said = addItem(bag, config, {it->type, 1}, types);
    if (said) equipped.erase(it);
    return said;
}
Decision craftItems(std::vector<ItemStack>& bag, const InventoryConfig& config, std::span<const ItemStack> input, std::span<const ItemStack> output, const ItemTypes& types) {
    const ThreadMemory memory;
    BagSaid said[1];
    const auto next = nemi_fdg_bag_craft(items(std::span(bag)), limits(config), kinds(types), items(input), items(output), items(std::span(said)));
    if (!said->reason) bag = stacks(next);
    return decision(*said);
}
bool canEquip(const ItemType& type, std::uint32_t slot) { return nemi_fdg_bag_can_wear(type.slots, int32_t(slot)); }

// ---------------------------------------------------------------- touch screens

namespace touch {
static_assert(sizeof(Tracked) == sizeof(TouchTrack) && offsetof(Tracked, start) == offsetof(TouchTrack, since) && offsetof(Tracked, longFired) == offsetof(TouchTrack, long_done));
static_assert(sizeof(Touch) == sizeof(ScreenFinger) && offsetof(Touch, down) == offsetof(ScreenFinger, down));

TouchFrame updateTouch(const Layout& l, TouchState& s, std::span<const Touch> touches, float dt) {
    const ThreadMemory memory;
    std::vector<TouchStick> sticks;
    std::vector<TouchButton> buttons;
    for (const auto& k : l.sticks) sticks.push_back({k.centerX, k.centerY, k.radius, k.deadZone, k.areaX0, k.areaY0, k.areaX1, k.areaY1, k.floating});
    for (const auto& b : l.buttons) buttons.push_back({b.x, b.y, b.radius, b.toggle});
    if (s.marks.size() != buttons.size() * 2) s.marks.assign(buttons.size() * 2, 0);
    float times[]{l.doubleTapSeconds, l.longPressSeconds, l.swipeDistance, l.tapSlop};
    int32_t count[]{int32_t(s.touches.size())};
    s.touches.resize(s.touches.size() + touches.size());
    std::vector<TouchWay> ways(sticks.size());
    std::vector<TouchPress> presses(buttons.size());
    std::vector<TouchGesture> made(touches.size() * 2 + 2);
    const int found = nemi_fdg_touch_frame(items(std::span(sticks)), items(std::span(buttons)), items(std::span(times)), items(std::span(s.touches)), items(std::span(count)),
                                           items(std::span(s.marks)), items(std::span(s.now)), items(touches), dt, items(std::span(ways)), items(std::span(presses)), items(std::span(made)));
    s.touches.resize(size_t(count[0]));
    TouchFrame out;
    for (size_t i = 0; i < ways.size(); ++i) out.sticks.push_back({l.sticks[i].action, ways[i].x, ways[i].y, ways[i].active, ways[i].middle_x, ways[i].middle_y});
    for (size_t i = 0; i < presses.size(); ++i) out.buttons.push_back({l.buttons[i].action, presses[i].held, presses[i].pressed, presses[i].released});
    constexpr GestureKind kinds[]{GestureKind::Tap, GestureKind::DoubleTap, GestureKind::LongPress, GestureKind::Swipe, GestureKind::Pan, GestureKind::Pinch, GestureKind::Rotate};
    for (int i = 0; i < found; ++i) {
        const auto& g = made[size_t(i)];
        const auto kind = kinds[size_t(g.kind)];
        out.gestures.push_back({kind, g.x, g.y, g.dx, g.dy, kind == GestureKind::Pinch ? g.amount : 1, kind == GestureKind::Rotate ? g.amount : 0});
    }
    return out;
}
} // namespace touch

// ---------------------------------------------------------------- settings of a player

namespace accessibility {
namespace {
struct Given {
    float numbers[8];
    std::vector<std::string> actions, keys;
    std::vector<int32_t> counts;
    explicit Given(const Settings& s)
        : numbers{s.colorStrength, s.textScale, s.uiScale, s.cameraShake, s.flashIntensity, s.aimAssist, s.subtitles.scale, s.subtitles.backgroundOpacity} {
        for (const auto& [action, list] : s.bindings) {
            actions.push_back(action);
            counts.push_back(int32_t(list.size()));
            keys.insert(keys.end(), list.begin(), list.end());
        }
    }
};
}

Mat3 simulationMatrix(ColorVision v) {
    const ThreadMemory memory;
    Mat3 out{};
    for (int i = 0; i < 3; ++i) {
        const AccessColour c = nemi_fdg_access_seen({i == 0 ? 1.f : 0.f, i == 1 ? 1.f : 0.f, i == 2 ? 1.f : 0.f}, int(v));
        out[size_t(i)] = c.r;
        out[size_t(i + 3)] = c.g;
        out[size_t(i + 6)] = c.b;
    }
    return out;
}
std::array<float, 3> compensate(ColorVision v, std::array<float, 3> rgb, float strength) {
    const SmallMemory memory;
    const AccessColour c = nemi_fdg_access_helped({rgb[0], rgb[1], rgb[2]}, int(v), strength);
    return {c.r, c.g, c.b};
}
std::optional<std::string> validate(const Settings& s) {
    if (uint8_t(s.colorVision) > 3) return "colorVision";
    const ThreadMemory memory;
    Given g(s);
    auto wrong = text(nemi_fdg_access_wrong(items(std::span(g.numbers)), GivenTexts(g.actions), items(std::span(g.counts)), GivenTexts(g.keys)));
    return wrong.empty() ? std::nullopt : std::optional(std::move(wrong));
}
std::vector<std::pair<std::string, std::vector<std::string>>> bindingConflicts(const Settings& s) {
    const ThreadMemory memory;
    Given g(s);
    std::vector<std::pair<std::string, std::vector<std::string>>> out;
    const auto pairs = texts(nemi_fdg_access_conflicts(items(std::span(g.numbers)), GivenTexts(g.actions), items(std::span(g.counts)), GivenTexts(g.keys)));
    for (size_t i = 0; i + 1 < pairs.size(); i += 2) {
        if (out.empty() || out.back().first != pairs[i]) out.push_back({pairs[i], {}});
        out.back().second.push_back(pairs[i + 1]);
    }
    return out;
}
bool rebind(Settings& s, const std::string& action, std::size_t slot, const std::string& key) {
    const auto now = s.bindings.find(action);
    const size_t count = now == s.bindings.end() ? 0 : now->second.size();
    if (!nemi_fdg_access_binds(given(action), given(key), int32_t(std::min<size_t>(slot, 100)), int32_t(count))) return false;
    auto& list = s.bindings[action];
    if (slot == list.size()) list.push_back(key);
    else list[slot] = key;
    return true;
}
float shakeScale(const Settings& s) { return s.reducedMotion ? 0.f : s.cameraShake; }
float flashScale(const Settings& s) { return nemi_fdg_access_flashes(s.reducedMotion, s.flashIntensity); }
} // namespace accessibility

} // namespace nemi::lib::gameplay
