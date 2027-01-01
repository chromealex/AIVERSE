// The small rules of engine/gameplay and the zones of engine/strategy do what the C++ of 2026-12 did: the digests come from it, on the same random input.
#include "engine/gameplay/ConstructionGrid.h"
#include "engine/gameplay/Input.h"
#include "engine/gameplay/Inventory.h"
#include "engine/gameplay/TouchAccessibility.h"
#include "engine/strategy/ZoneGraph.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>

using namespace nemi::lib;
using namespace nemi::lib::gameplay;

namespace {
std::mt19937 dice(33);
int64_t from(int64_t least, int64_t most) { return least + int64_t(dice() % uint64_t(most - least + 1)); }

struct Digest {
    uint64_t sum = 14695981039346656037u;
    void add(int64_t v) {
        for (int i = 0; i < 8; ++i) sum = (sum ^ uint8_t(v >> (i * 8))) * 1099511628211u;
    }
    void add(const Decision& d) {
        add(int64_t(d.reason));
        add(d.subject);
        add(d.required);
        add(d.available);
    }
    void add(const std::vector<ItemStack>& bag) {
        add(int64_t(bag.size()));
        for (const auto& s : bag) add(s.type), add(s.count);
    }
    void rounded(float v) { add(std::llround(double(v) * 100)); } // platforms differ in the last bits
};
bool is(const char* what, const Digest& d, uint64_t expected) {
    if (d.sum != expected) std::printf("%s: %016llx\n", what, static_cast<unsigned long long>(d.sum));
    return d.sum == expected;
}

void cells() {
    Digest out;
    for (int i = 0; i < 20000; ++i) {
        const int64_t world = from(0, 9) ? from(-5000, 5000) : INT64_MAX - from(0, 9), size = from(-1, 40);
        const auto cell = gridCell(world, {size}), corner = gridWorldMin(world, {size});
        out.add(cell.value_or(77));
        out.add(corner.value_or(77));
        const int64_t pushed = from(-1200, 1200), still = from(-5, 1100);
        out.add(deadzone(pushed, still));
        const Placement p{from(-9, 9), from(-9, 9), from(0, 5), from(0, 5), from(-1, 4), from(0, 1), from(-1, 4), from(0, 1) == 1};
        const int64_t seed = from(0, 1000);
        out.add(checkPlacement(p, [&](Cell c) {
            const int64_t mix = (seed + c.x * 31 + c.z * 17 + 10000) % 97;
            return CellInfo{mix != 5, mix % 13 == 0, mix % 5, mix};
        }));
    }
    NEMI_TEST_CHECK(is("cells", out, 0xe5e620175ff5e167u));
    NEMI_TEST_CHECK(reasonKey(Reason::Cancelled) == "library.reason.cancelled" && reasonKey(Reason(99)) == "library.reason.invalid");
}

void picked() {
    Digest out;
    for (int i = 0; i < 10000; ++i) {
        std::vector<Binding> bindings;
        for (int64_t k = from(0, 8); k > 0; --k) {
            Binding b;
            b.id = from(0, 9), b.action = from(0, 99), b.code = from(0, 2), b.modifiers = from(0, 1), b.priority = from(-1, 2), b.enabled = from(0, 5) != 0;
            bindings.push_back(b);
        }
        InputEvent e;
        e.code = from(0, 2), e.modifiers = from(0, 1);
        out.add(resolveInput(bindings, e).value_or(-1));
        std::vector<int64_t> now, more;
        for (int64_t k = from(0, 9); k > 0; --k) now.push_back(from(-5, 9));
        for (int64_t k = from(0, 9); k > 0; --k) more.push_back(from(-5, 9));
        updateSelection(now, more, SelectionMode(from(0, 2)));
        for (const int64_t id : now) out.add(id);
        DragGesture g;
        const int32_t at[]{int32_t(from(-9, 9)), int32_t(from(-9, 9)), int32_t(from(-9, 9)), int32_t(from(-9, 9))};
        g.begin(at[0], at[1]);
        out.add(g.isDrag(at[2], at[3], from(-1, 9)));
    }
    NEMI_TEST_CHECK(is("picks", out, 0xeb29aab1524a9ee6u));
}

void bags() {
    Digest out;
    for (int i = 0; i < 20000; ++i) {
        std::vector<ItemType> types;
        for (int k = 0; k < 4; ++k) {
            ItemType t;
            t.id = k, t.maxStack = from(from(0, 9) ? 1 : 0, 6), t.weight = from(0, 3), t.slots = uint64_t(from(0, 3));
            types.push_back(t);
        }
        const auto lookup = [&](int64_t id) -> const ItemType* { return id >= 0 && id < 4 ? &types[size_t(id)] : nullptr; };
        std::vector<ItemStack> a, b;
        for (int64_t k = from(0, 6); k > 0; --k) {
            const int64_t type = from(0, 3), count = from(1, std::max<int64_t>(1, types[size_t(type)].maxStack));
            (k % 2 ? a : b).push_back({type, count});
        }
        InventoryConfig config;
        config.slots = size_t(from(1, 8)), config.maxWeight = from(5, 60);
        ItemStack thing;
        thing.type = from(0, 4), thing.count = from(0, 9);
        out.add(checkInventory(a, config, lookup));
        out.add(addItem(a, config, thing, lookup));
        thing.count = from(0, 4);
        out.add(transferItem(a, b, config, thing, lookup));
        out.add(removeItem(b, {from(0, 3), from(0, 3)}));
        std::vector<Equipment> worn;
        for (int k = 0; k < 2; ++k) {
            const int64_t type = from(0, 3), place = from(0, 1);
            out.add(equipItem(a, worn, type, uint32_t(place), lookup));
        }
        out.add(unequipItem(a, worn, config, uint32_t(from(0, 1)), lookup));
        out.add(int64_t(worn.size()));
        const ItemStack takes[]{{from(0, 3), 1}}, gives[]{{from(0, 3), from(1, 3)}};
        out.add(craftItems(a, config, takes, gives, lookup));
        out.add(a);
        out.add(b);
    }
    NEMI_TEST_CHECK(is("bags", out, 0xa396e4113ed2795fu));
}

void fingers() {
    Digest out;
    for (int i = 0; i < 300; ++i) {
        touch::Layout l;
        for (int64_t k = from(0, 2); k > 0; --k) {
            touch::Stick s;
            s.centerX = float(from(0, 200)), s.centerY = float(from(0, 200)), s.radius = float(from(20, 80)), s.deadZone = 0.125f, s.floating = from(0, 1) == 1;
            s.areaX1 = float(from(50, 200)), s.areaY1 = float(from(50, 200));
            l.sticks.push_back(s);
        }
        for (int64_t k = from(0, 3); k > 0; --k) {
            touch::Button b;
            b.x = float(from(0, 300)), b.y = float(from(0, 300)), b.radius = float(from(10, 50)), b.toggle = from(0, 1) == 1;
            l.buttons.push_back(b);
        }
        touch::TouchState state;
        std::vector<touch::Touch> down;
        int64_t next = 0;
        for (int frame = 0; frame < 40; ++frame) {
            if (down.size() < 4 && from(0, 3) == 0) {
                const float x = float(from(0, 300)), y = float(from(0, 300));
                down.push_back({next++, x, y, true});
            }
            for (auto& t : down) {
                if (from(0, 2) == 0) continue;
                t.x += float(from(-30, 30));
                t.y += float(from(-30, 30));
                t.down = from(0, 5) != 0;
            }
            const auto f = touch::updateTouch(l, state, down, 0.0625f);
            std::erase_if(down, [](const auto& t) { return !t.down; });
            for (const auto& s : f.sticks) out.add(s.active), out.rounded(s.x), out.rounded(s.y);
            for (const auto& b : f.buttons) out.add(b.held * 4 + b.pressed * 2 + b.released);
            for (const auto& g : f.gestures) {
                out.add(int64_t(g.kind));
                out.rounded(g.dx);
                out.rounded(g.dy);
            }
        }
    }
    NEMI_TEST_CHECK(is("fingers", out, 0x6c39a114463066e4u));
}

void access() {
    using namespace accessibility;
    Digest out;
    for (int v = 0; v < 4; ++v) {
        for (const float x : simulationMatrix(ColorVision(v))) out.add(std::llround(double(x) * 1e6));
        const std::array<float, 3> colour{0.8f, 0.3f, 0.1f};
        for (const float x : compensate(ColorVision(v), colour, 0.7f)) out.rounded(x);
    }
    NEMI_TEST_CHECK(is("access", out, 0xf4ac50cf5b22710cu));
    Settings s;
    NEMI_TEST_CHECK(!validate(s) && rebind(s, "jump", 0, "space") && rebind(s, "jump", 1, "w") && rebind(s, "climb", 0, "w") && !rebind(s, "jump", 9, "x"));
    const auto same = bindingConflicts(s);
    NEMI_TEST_CHECK(same.size() == 1 && same[0].first == "w" && same[0].second == std::vector<std::string>({"climb", "jump"}));
    NEMI_TEST_CHECK(rebind(s, "jump", 1, "up") && bindingConflicts(s).empty() && flashScale(s) == 1);
    s.reducedMotion = true;
    NEMI_TEST_CHECK(shakeScale(s) == 0 && flashScale(s) == 0.3f);
    s.bindings["climb"][0].clear();
    NEMI_TEST_CHECK(validate(s) == "bindings.climb");
    s.uiScale = 4;
    NEMI_TEST_CHECK(validate(s) == "uiScale");
}

void zones() {
    using namespace strategy;
    Digest out;
    for (int i = 0; i < 5000; ++i) {
        ZoneGraph g;
        const int64_t count = from(2, 8);
        for (int64_t k = 0; k < count; ++k) {
            ZoneDef z;
            z.grants = from(0, 3) ? 0u : 1u << from(0, 31), z.checkpoint = k == 0 || from(0, 3) == 0, z.final = from(0, 5) == 0;
            g.zones.push_back(z);
        }
        for (int64_t k = from(0, count * 3); k > 0; --k) {
            ZoneDoor d;
            d.from = uint32_t(from(0, count - 1)), d.to = uint32_t(from(0, count - 1)), d.required = from(0, 2) ? 0u : 1u << from(0, 31);
            bool known = d.from == d.to;
            for (const auto& o : g.doors) known |= o.from == d.from && o.to == d.to;
            if (!known) g.doors.push_back(d);
        }
        out.add(valid(g));
        auto s = beginZones(g, 0);
        for (uint64_t k = 1; k < 9; ++k) {
            const uint32_t to = uint32_t(from(0, count));
            out.add(from(0, 4) ? moveZone(g, *s, to, k) : respawnZone(g, *s, k));
            out.add(s->zone * 100 + s->checkpoint);
            out.add(s->abilities);
            out.add(int64_t(s->visited.size()));
        }
        out.add(compatible(g, *s));
        const bool back = from(0, 1) == 1;
        const auto proof = proveZones(g, *s, back, from(0, 9) ? 1000 : 3);
        out.add(int64_t(proof.status));
        out.add(int64_t(proof.explored));
        for (const auto& w : proof.path) out.add(w.zone * 100 + w.checkpoint), out.add(w.abilities);
    }
    NEMI_TEST_CHECK(is("zones", out, 0xd71b9fbca8870afdu));
}
} // namespace

int main() {
    cells();
    picked();
    bags();
    fingers();
    access();
    zones();
    std::puts("ok");
}
