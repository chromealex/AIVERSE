// Whole maps from a seed: the documents and the refusals are those that the C++ maker gave before it moved to Fledge (map_maker.fdg).
#include "engine/game/gen/MapGen.h"
#include <cstdio>
#include <string>
#include <type_traits>
using namespace nemi;

namespace {
Json rules(int kind) {
    std::string s = R"({"resources": {"gold": {"start": 500}, "wood": {"start": 200}, "ore": {"field": true, "cellMax": 100}}, "types": {
        "hall": {"structure": {"footprint": [4, 4]}, "health": {"max": 1500}, "tags": ["building", "residential"], "produces": ["worker"], "dropoff": ["gold", "wood"]},
        "worker": {"move": {"speed": 2.4, "radius": 0.35}, "tags": ["pedestrian"], "gather": {"gold": {}, "wood": {}}, "builds": ["hall"], "cost": {"gold": 50, "time": 10}},
        "mine": {"structure": {"footprint": [3, 3]}, "invulnerable": true, "resourceNode": {"resource": "gold", "amount": 10000}},
        "tree": {"structure": {"footprint": [1, 1]}, "tags": ["tree"], "invulnerable": true, "resourceNode": {"resource": "wood", "amount": 80}},
        "ogre": {"health": {"max": 300}, "move": {"speed": 2}, "neutral": {"leash": 8}, "weapons": [{"range": 1, "damage": 10, "cooldown": 1}]},
        "shop": {"structure": {"footprint": [4, 3]}, "tags": ["building", "commercial"], "health": {"max": 100}},
        "lamp": {"tags": ["lamp", "prop"], "health": {"max": 1}}, "sedan": {"move": {"speed": 3}, "health": {"max": 10}}}, "terrain": {"model": )";
    s += kind == 1 ? R"("heightfield", "maxSlope": 0.8)" : R"("levels")";
    s += kind == 2 ? R"(}, "diggable": {"D": {"hardness": 3}, "G": {"hardness": 5, "yields": {"gold": 100}}}})" : "}}";
    return Json::parse(s);
}

uint64_t digest = 1469598103934665603ull;
int made = 0;
void add(bool ok, const Json& map, const std::string& err) {
    made += ok;
    for (const unsigned char c : ok ? map.dump(-1) : err) digest = (digest ^ c) * 1099511628211ull;
}
} // namespace

int main() {
    const char* const presets[] = {"classic", "continents", "islands", "highlands", "canyons", "metal", "caves", "lanes", "field", "city", "rocky", "ocean"};
    const char* const symmetries[] = {"auto", "none", "mirror", "bad"};
    const char* const params[] = {"{}", R"({"water": 0.3, "trees": 1.5, "roads": true, "snapKit": true, "faceSize": 12})", R"({"shape": "highlands", "levels": 3, "kit": [{"type": "ogre", "offset": [2, 1]}], "faceSize": 10})"};
    for (int kind = 0; kind < 3; ++kind) {
        const Json j = rules(kind);
        const game::Rules r = game::loadRules(j);
        int at = kind;
        for (const char* preset : presets) {
            const char* const symmetry = symmetries[at % 4];
            const std::string settings = params[at % 3];
            const int players = 2 + at % 3;
            ++at;
            Json map = Json::parse(R"({"name": "a \"map\"", "size": [40, 40], "victory": {"mode": "score"}})");
            std::string err;
            const bool ok = gen::generateMap({preset, uint64_t(100 + at), players, symmetry, Json::parse(settings)}, r, j, map, &err);
            add(ok, map, err);
            map = Json::parse(R"({"size": [36, 36], "generate": {"preset": ")" + std::string(preset) + R"(", "players": 2, "params": )" + settings +
                              R"(, "templateData": {"entities": [{"type": "ogre", "owner": -1, "pos": [9, 9.5]}], "fields": [{"resource": "ore", "center": [12, 7]}]}}})");
            err.clear();
            const bool applied = gen::applyGenerate(map, r, j, 77, 2, &err);
            add(applied, map, err);
        }
    }
    std::printf("%d made, digest %llx\n", made, static_cast<unsigned long long>(digest));
    if (std::is_same_v<Real, Fixed> && digest != 0xfdc29bd4fceb4f70ull) return 1;
    std::puts("ok");
}
