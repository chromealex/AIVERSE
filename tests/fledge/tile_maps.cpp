// Maps of tiles, in Fledge (tile_maps.fdg), are read, shown and made into ground as by the C++ before, with the same errors.
// With an argument: times.
#include "by_order.h"
#include "engine/game/Tiles.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace nemi;
using namespace nemi::game;
namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t v) { value = (value ^ uint64_t(v)) * 1099511628211ull; }
    void add(const std::string& s) { for (char c : s) add(int64_t(uint8_t(c))); add(int64_t(s.size())); }
};
struct Dice {
    std::mt19937_64 numbers;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(numbers() % uint64_t(high - low + 1)); }
    bool rare(int one) { return numbers() % uint64_t(one) == 0; }
    std::string of(std::initializer_list<const char*> list) { return list.begin()[numbers() % list.size()]; }
};
template <class F> double micros(F&& f) {
    double best = 1e18;
    for (int again = 0; again < 7; ++again) {
        const auto start = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
    }
    return best;
}

std::string marked(const std::string& s) { return "\"" + s + "\""; }

// A file of tiles; `rough` puts mistakes into it.
std::string tileset(Dice& dice, int sorts, bool rough) {
    const auto odd = [&](std::string good, std::initializer_list<const char*> bad) { return rough && dice.rare(40) ? dice.of(bad) : good; };
    const auto number = [&](int64_t low, int64_t high) { return odd(std::to_string(dice.in(low, high)), {"1e3", "\"7\"", "2.75", "-3", "null", "99999999999999999999", "4294967301"}); };
    std::string out = "{";
    if (!dice.rare(4)) out += "\"name\":" + odd("\"dunes\"", {"5"}) + ",";
    out += "\"atlas\":" + odd("\"a.png\"", {"\"\"", "7"});
    if (dice.rare(2)) out += ",\"tileSize\":[" + number(8, 64) + (dice.rare(2) ? "]" : "," + number(8, 64) + "]");
    if (dice.rare(2)) out += ",\"columns\":" + number(1, 20);
    if (dice.rare(2)) out += ",\"filter\":" + dice.of({"\"linear\"", "\"nearest\"", "1"});
    out += ",\"terrains\":[";
    const char* letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    const auto id = [&](int64_t i) { return marked(std::string(1, letters[i]) + "x" + std::to_string(i)); };
    for (int i = 0; i < sorts; ++i) {
        if (i) out += ",";
        out += "{\"id\":" + odd(id(i), {"\"\"", "\"ax0\"", "3"});
        if (dice.rare(3)) out += ",\"name\":" + odd("\"Sort\"", {"3"});
        if (dice.rare(3)) out += ",\"char\":" + odd(marked(std::string(1, letters[i])), {"\"\"", "\"xy\"", "\"a\"", "3"});
        if (dice.rare(2)) out += ",\"cell\":" + odd(dice.of({"\".\"", "\"~\"", "\"#\"", "\",\"", "\"=\"", "\"/\"", "\"R\""}), {"\"?\"", "\"\"", "3"});
        if (dice.rare(5)) out += ",\"level\":" + number(-1, 9);
        if (dice.rare(5)) out += ",\"field\":{\"resource\":" + odd(dice.of({"\"ore\"", "\"spice\"", "\"gold\""}), {"\"\"", "1"}) + (dice.rare(3) ? "}" : ",\"density\":" + number(-1, 12) + "}");
        if (dice.rare(3)) out += ",\"color\":" + odd("[0." + std::to_string(dice.in(0, 9999)) + "," + number(-1, 1) + ",1.5]", {"[0.5]", "[]", "{\"r\":1}", "7"});
        const bool plain = i == 0 || dice.rare(2);
        if (plain) {
            out += ",\"tiles\":[";
            for (int64_t k = dice.in(1, 4); k > 0; --k) {
                out += dice.rare(2) ? number(0, 200) : "{\"tile\":" + number(0, 200) + (dice.rare(3) ? "}" : ",\"weight\":" + odd("0." + std::to_string(dice.in(1, 99999)), {"0", "-1", "1e2", "0.0001"}) + "}");
                if (k > 1) out += ",";
            }
            out += "]";
        }
        if (!plain || dice.rare(3)) {
            const std::string type = dice.of({"mask16", "corner16", "blob47"});
            out += ",\"autotile\":{\"type\":" + odd(marked(type), {"\"mask9\"", "\"\"", "4"});
            if (dice.rare(2)) out += ",\"first\":" + number(0, 500);
            else {
                out += ",\"tiles\":[";
                const int count = type == "blob47" ? 47 : 16;
                for (int k = odd("0", {"1"}) == "1"; k < count; ++k) out += (k + 1 < count ? number(0, 500) + "," : number(0, 500));
                out += "]";
            }
            if (dice.rare(3)) out += ",\"with\":[" + odd(id(dice.in(0, sorts - 1)), {"\"zz\"", "3"}) + "]";
            out += "}";
        }
        if (dice.rare(3)) out += ",\"under\":" + odd(id(0), {"\"zz\"", "null", "\"bx1\""});
        if (dice.rare(5)) out += ",\"depleted\":" + odd(id(dice.in(0, sorts - 1)), {"\"zz\"", "null"});
        out += "}";
    }
    return out + "]}";
}

std::string rows(Dice& dice, int wide, int high, const std::string& of) {
    std::string out = "[";
    for (int y = 0; y < high; ++y) {
        if (y) out += ",";
        if (dice.rare(30)) { out += dice.of({"null", "\"\"", "5"}); continue; }
        std::string row;
        for (int64_t x = dice.rare(10) ? dice.in(0, wide + 4) : wide; x > 0; --x) row += row.empty() || dice.rare(3) ? of[size_t(dice.in(0, int64_t(of.size()) - 1))] : row.back();
        out += marked(row);
    }
    return out + "]";
}

std::string map(Dice& dice, int wide, int high, int sorts) {
    const std::string letters = std::string("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789").substr(0, size_t(sorts)) + (dice.rare(2) ? "?" : "");
    std::string out = "{\"size\":[" + std::to_string(wide) + "," + std::to_string(high) + "],\"tiles\":{\"tileset\":\"t.json\",\"rows\":" +
                      rows(dice, wide, dice.rare(6) ? int(dice.in(0, high + 3)) : high, letters);
    if (dice.rare(2)) out += ",\"seed\":" + std::to_string(dice.in(-5, 5000000000));
    if (dice.rare(2)) {
        out += ",\"fixed\":[";
        for (int64_t k = dice.in(0, 9); k >= 0; --k)
            out += "[" + std::to_string(dice.in(-1, wide)) + "," + std::to_string(dice.in(-1, high)) + (dice.rare(9) ? "]" : "," + std::to_string(dice.in(-1, 90)) + "]") + (k ? "," : "]");
    }
    out += "}";
    if (dice.rare(2)) out += ",\"terrain\":{\"rows\":" + rows(dice, wide, high, ".#") + ",\"levels\":" + rows(dice, wide, high, "012345") + "}";
    if (dice.rare(2)) {
        out += ",\"fields\":[{\"resource\":\"ore\",\"rows\":" + rows(dice, wide, high + 1, "0123") + "},{\"resource\":\"tree\",\"center\":[3,3]},{\"fromTiles\":true,\"rows\":[]}";
        out += dice.rare(3) ? ",{\"resource\":\"tree\",\"rows\":" + dice.of({"3", "{\"a\":1}", "[]", "null"}) + "}]" : "]";
    }
    return out + "}";
}

void add(Digest& d, const Tileset& ts) {
    d.add(ts.name), d.add(ts.atlas);
    for (int v : {ts.tileW, ts.tileH, ts.columns, int(ts.nearest)}) d.add(v);
    for (const TileTerrain& t : ts.terrains) {
        d.add(t.id), d.add(t.name), d.add(t.fieldResource);
        for (int v : {int(t.ch), int(t.cell), t.level, t.fieldDensity, int(t.color[0]), int(t.color[1]), int(t.color[2]), int(t.autoKind), t.under, t.depleted}) d.add(v);
        for (const TileVariant& v : t.tiles) d.add(v.tile), d.add(v.weight);
        for (int v : t.autoTiles) d.add(v);
        for (int v : t.same) d.add(v);
    }
}
} // namespace

int main(int argc, char**) {
    Dice dice{std::mt19937_64(5)};
    if (argc > 1) {
        const Json file = Json::parse(tileset(dice, 12, false));
        const Tileset ts = loadTileset(file);
        const Json game = Json::parse(map(dice, 256, 256, 12));
        const TileLayer L = loadTileLayer(game["tiles"], ts, 256, 256);
        int64_t sum = 0;
        printf("a file of 12 sorts: %.1f us\n", micros([&] { for (int i = 0; i < 100; ++i) sum += loadTileset(file).columns; }) / 100);
        printf("a layer of 256 x 256: %.0f us\n", micros([&] { sum += loadTileLayer(game["tiles"], ts, 256, 256).seed; }));
        printf("its document: %.0f us\n", micros([&] { sum += int64_t(tileLayerToJson(L, ts)["rows"].size()); }));
        printf("the ground: %.0f us\n", micros([&] { Json m = game; applyTilesToMap(m, ts); sum += int64_t(m.size()); }));
        printf("one cell: %.0f ns\n", micros([&] { for (int i = 0; i < 65536; ++i) sum += resolveCell(ts, L, i % 256, i / 256).top; }) / 65.536);
        printf("all cells: %.0f us\n", micros([&] { sum += resolveCells(ts, L, 0, 0, 256, 256)[7].top; }));
        return sum == 42;
    }
    Digest files, cells, ground;
    int good = 0;
    for (int i = 0; i < 6000; ++i) {
        const int sorts = int(dice.in(1, 20));
        const Json file = Json::parse(tileset(dice, sorts, i % 2 == 0));
        Tileset ts;
        try {
            ts = loadTileset(file);
        } catch (const std::exception& e) {
            files.add(std::string(e.what()));
            continue;
        }
        ++good;
        add(files, ts);
        if (i % 4) continue;
        const int wide = int(dice.in(1, 40)), high = int(dice.in(1, 40));
        Json game = Json::parse(map(dice, wide, high, sorts));
        const TileLayer L = loadTileLayer(game["tiles"], ts, wide, high);
        cells.add(tileLayerToJson(L, ts).dump());
        for (int y = -1; y <= high; ++y)
            for (int x = -1; x <= wide; ++x) {
                const CellTiles c = resolveCell(ts, L, x, y);
                cells.add(c.under), cells.add(c.top);
            }
        const auto all = resolveCells(ts, L, 0, 0, wide, high);
        for (int c = 0; c < wide * high; ++c) {
            const CellTiles one = resolveCell(ts, L, c % wide, c / wide);
            if (all[size_t(c)].under != one.under || all[size_t(c)].top != one.top) return 1;
        }
        applyTilesToMap(game, ts);
        ground.add(game.dump());
        applyTilesToMap(game, ts);
        ground.add(game.dump());
    }
    for (int m = 0; m < 256; ++m) cells.add(blob47Index(m));
    for (int i = 0; i < 1000; ++i) cells.add(tileHash(uint32_t(dice.numbers()), int(dice.numbers()), int(dice.numbers())));
    printf("files %016llx (%d good), cells %016llx, ground %016llx\n", (unsigned long long)files.value, good, (unsigned long long)cells.value, (unsigned long long)ground.value);
    return NEMI_NUMERIC_FLOAT || (files.value == BY_ORDER(0xe81fd130637874b8, 0x738579a9c6e27f1c) && cells.value == BY_ORDER(0xb1fa8e818dd4dc29, 0xeb9a01268bf5e0b8) && ground.value == BY_ORDER(0x1ef12ab1ed228b95, 0x9bf0615aaace8cf9)) ? 0 : 1;   // of the C++ before
}
