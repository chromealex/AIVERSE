// Files of buildings: styles, recipes, bridges and houses, whole and spoiled at random, give the results and the faults that the C++ gave before the
// move. Numbers beyond any whole number type are left out: the C++ had no defined result for them.
#include "engine/toolkit/fledge/HouseRows.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>

using namespace nemi;
using namespace nemi::lib::systems;

namespace {

struct Digest {
    uint64_t h = 1469598103934665603ull;
    void bytes(const void* p, size_t n) {
        for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 1099511628211ull;
    }
    void add(double x) { bytes(&x, sizeof(x)); }
    void add(const std::string& s) {
        add(double(s.size()));
        bytes(s.data(), s.size());
    }
};

// All fields of a style, a recipe or a bridge.
struct Fields {
    Digest& d;
    template <class... T> void operator()(const T&... x) { (put(x), ...); }
    void exact() {}
    template <class T> void put(const T& x) {
        if constexpr (std::is_same_v<T, uint64_t>) {
            d.add(double(x >> 32));
            d.add(double(uint32_t(x)));
        } else if constexpr (std::is_arithmetic_v<T>) d.add(double(x));
        else if constexpr (std::is_enum_v<T>) d.add(double(int(x)));
        else each(*this, const_cast<T&>(x));
    }
    void put(Real x) { d.add(x.toDouble()); }
    void put(const std::string& x) { d.add(x); }
    template <class T, size_t N> void put(const std::array<T, N>& x) { for (const auto& i : x) put(i); }
    template <class T> void put(const std::vector<T>& x) {
        d.add(double(x.size()));
        for (const auto& i : x) put(i);
    }
    template <class K, class T> void put(const std::map<K, T>& x) {
        d.add(double(x.size()));
        for (const auto& [k, v] : x) {
            d.add(double(k));
            put(v);
        }
    }
};

void add(Digest& d, const BuildingDef& b) {
    for (Real x : {b.width, b.depth, b.floorHeight, b.wall, b.slab, b.doorWidth, b.doorHeight, b.windowWidth, b.windowHeight, b.windowSill, b.windowSpacing,
             b.stairWidth, b.stairRun, b.maxStepRise, b.agentRadius, b.agentHeight}) d.add(x.toDouble());
    d.add(b.floors);
    d.add(b.partition);
    d.add(b.roof);
}
template <class T> void add(Digest& d, const T& x) { Fields{d}(x); }

struct Rng {
    uint64_t x;
    uint32_t next() {
        x = x * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t(x >> 33);
    }
    size_t below(size_t n) { return n ? next() % n : 0; }
};

void walk(Json& j, std::vector<Json*>& out) {
    out.push_back(&j);
    if (j.isArray()) for (auto& i : j.itemsMut()) walk(i, out);
    if (j.isObject()) for (auto& m : j.membersMut()) walk(m.second, out);
}

Json junk(Rng& r) {
    static const char* const numbers[] = {"0", "-1", "1", "2", "3", "4", "8", "9", "128", "256", "0.5", "0.05", "0.35", "1.5", "1e2", "-0.25", "100000",
        "1000001", "3.14159", "64", "65", "12.000001", "0.85", "0.15", "0.1234567890123", "+1", "-6.28", "-0.0"};
    static const char* const words[] = {"", "round", "pad", "stone", "concrete", "auto", "office", "beam", "wood", "strata", "lod2", "window", "front",
        "hull", "glass", "0123456789abcdef0123456789abcdef", "box", "zz\"q", "gable", "spire", "piles", "steel", "111"};
    switch (r.below(8)) {
    case 0: return Json::fromBool(r.below(2) != 0);
    case 1: return Json::array();
    case 2: return Json::object();
    case 3: {
        auto a = Json::array();
        for (size_t i = 1 + r.below(4); i > 0; --i) a.push(Json::numberText(numbers[r.below(std::size(numbers))]));
        return a;
    }
    case 4: return Json();
    case 5: return Json::string(words[r.below(std::size(words))]);
    default: return Json::numberText(numbers[r.below(std::size(numbers))]);
    }
}

void spoil(Json& j, Rng& r) {
    std::vector<Json*> all;
    walk(j, all);
    Json& at = *all[r.below(all.size())];
    const size_t how = r.below(10);
    if (at.isObject() && how < 3 && at.size() > 0) {
        const std::string key = at.members()[r.below(at.size())].first;
        if (how == 0) at.erase(key);
        else at.set(how == 1 ? "oops" : key, junk(r));
    } else if (at.isArray() && how < 3 && at.size() > 0) {
        if (how == 0) at.eraseAt(r.below(at.size()));
        else at.push(junk(r));
    } else if (at.isNumber() && how < 8) {
        const double by[] = {.5, .9, 1.1, 1.5, 2, 10, -1};
        const int digits = int(r.below(7));
        char text[64];
        std::snprintf(text, sizeof(text), "%.*f", digits, at.toDouble() * by[r.below(7)]);
        at = Json::numberText(text);
    } else {
        at = junk(r);
    }
}

int faults = 0, good = 0;

template <class Read> void one(Digest& d, const Json& file, int times, uint64_t seed, Read read) {
    Rng r{seed};
    for (int i = 0; i < times; ++i) {
        Json now = file;
        for (size_t n = i ? 1 + r.below(3) : 0; n > 0; --n) spoil(now, r);
        try {
            add(d, read(now));
            ++good;
        } catch (const std::invalid_argument& e) {
            d.add(std::string("word ") + e.what());
        } catch (const JsonError& e) {
            d.add(std::string("json ") + e.what());
        }
    }
}

std::vector<Json> files(const std::string& folder) {
    std::vector<std::filesystem::path> paths;
    for (const auto& e : std::filesystem::directory_iterator(folder))
        if (e.path().extension() == ".json") paths.push_back(e.path());
    std::sort(paths.begin(), paths.end());
    std::vector<Json> out;
    for (const auto& p : paths) {
        std::ifstream in(p);
        std::stringstream text;
        text << in.rdbuf();
        out.push_back(Json::parse(text.str()));
    }
    return out;
}

void check(const char* what, const Digest& d, uint64_t want) {
    if (d.h == want) return;
    ++faults;
    std::printf("%s: 0x%016llx, not 0x%016llx\n", what, static_cast<unsigned long long>(d.h), static_cast<unsigned long long>(want));
}

} // namespace

int main() {
    const std::string assets = NEMI_ASSETS;
    Digest styles, recipes, bridges, houses, dressed;
    const auto all = files(assets + "/building-styles");
    for (size_t i = 0; i < all.size(); ++i) one(styles, all[i], 60, 100 + i, [](const Json& j) { return readBuildingStyle(j); });
    const auto some = files(assets + "/building-recipes");
    for (size_t i = 0; i < some.size(); ++i) one(recipes, some[i], 60, 200 + i, [](const Json& j) { return readFunctionalBuildingRecipe(j); });
    one(recipes, Json::parse(R"({"footprint":["11"],"width":18,"height":9.5,"depth":14,"roofRise":2,"roofProfile":"gable","seed":77,"floors":2,"roomsX":2,
        "roomsZ":1,"interiorLighting":true,"interiorDecor":true,"interiorProfile":"mixed","furnitureDensity":3,"damageZones":[{"kind":"wall","minimum":[0,0,0],
        "maximum":[1,2,3]}],"roomUses":[{"floor":0,"x":1,"z":0,"use":"office","furnitureDensity":2,"lighting":false,"decor":true},{"floor":1,"x":0,"z":0,
        "use":"auto"}],"cornerChamfers":[0,0,0,0],"walkableSetbacks":false,"footingDepth":1,"detailMode":"strata","targetTriangles":5000,"facadeSign":"HOTEL",
        "roofParapet":false,"pgsExterior":true,"features":[{"kind":"personnel-door","side":"front","width":1.2},{"kind":"window","side":"left","count":2,
        "floor":1,"operable":false,"spacing":0.5},{"kind":"stairs","stairKind":"switchback","stairMaterial":"steel","position":8,"positionZ":3},
        {"kind":"window","side":"back"}]})"), 4000, 5, [](const Json& j) { return readFunctionalBuildingRecipe(j); });
    one(bridges, Json::parse(R"({"scheme":"truss-deck","material":"stone","length":80.5,"width":9,"deckHeight":7,"waterLevel":2,"footingDepth":1.5,"spans":3,
        "openFraction":0.25,"liftClearance":10,"sidewalks":false,"streetLamps":true,"seed":12345678901,"detail":"lod1","targetTriangles":20000})"),
        4000, 6, [](const Json& j) { return readBridgeSpec(j); });
    one(houses, Json::parse(R"({"width":12,"depth":10,"floors":2,"floorHeight":3.2,"wall":0.25,"slab":0.2,"door":[1.4,2.3],"window":[1.2,1.2,0.9,4],
        "stair":[1.4,0.3,0.25],"partition":true,"roof":true})"), 4000, 7, [](const Json& j) { return readBuildingDef(j); });
    std::vector<BuildingStyle> looks;
    for (const auto& j : all) looks.push_back(readBuildingStyle(j));
    Rng r{3};
    for (int i = 0; i < 4000; ++i) {
        BuildingDef b;
        b.width = Real::fromInt(6 + int(r.below(30)));
        b.depth = Real::fromInt(6 + int(r.below(20)));
        b.floors = uint32_t(1 + r.below(10));
        dressed.add(applyBuildingStyle(b, looks[r.below(looks.size())]));
        add(dressed, b);
    }
    check("styles", styles, kDeterministicSimulation ? 0xc222a3012faaa88e : 0xdcc8473523c74d2f);
    check("recipes", recipes, 0x4f8cdb65edde5013);
    check("bridges", bridges, 0x67b7dc8418c61528);
    check("houses", houses, kDeterministicSimulation ? 0xbe907b97fc07d9e2 : 0x885f7826d3849280);
    check("dressed", dressed, kDeterministicSimulation ? 0x5149b57ab612023a : 0x12180f8cdb212920);
    std::printf("%d files read, %d faults\n", good, faults);
    return faults ? 1 : 0;
}
