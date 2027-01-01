// Maps made from a seed (engine/fledge/map_noise.fdg, map_ground.fdg, map_shape.fdg) through generateMap: every kind of land, with and without
// symmetry, is compared with digests of the C++ that was here before, to the bit.
#include "engine/game/gen/MapGen.h"
#include <cstdio>

using namespace nemi;

namespace {
// Things to place: a base, workers, mines, trees and beasts.
const char* const kRules =
    R"r({"resources": {"gold": {"start": 500}, "wood": {"start": 200}, "ore": {"field": true, "cellMax": 100}}, "types": {"hall": {"struct)r"
    R"r(ure": {"footprint": [4, 4]}, "health": {"max": 1500}, "produces": ["worker"], "dropoff": ["gold", "wood", "ore"]}, "worker": {"mov)r"
    R"r(e": {"speed": 2.4, "radius": 0.35}, "gather": {"gold": {}, "wood": {}, "ore": {}}, "builds": ["hall"], "cost": {"gold": 50, "time")r"
    R"r(: 10}}, "mine": {"structure": {"footprint": [3, 3]}, "invulnerable": true, "resourceNode": {"resource": "gold", "amount": 10000}},)r"
    R"r( "tree": {"structure": {"footprint": [1, 1]}, "invulnerable": true, "resourceNode": {"resource": "wood", "amount": 80}}, "ogre": {)r"
    R"r("health": {"max": 300}, "move": {"speed": 2}, "neutral": {"leash": 8}, "weapons": [{"range": 1, "damage": 10, "cooldown": 1}]}, "s)r"
    R"r(pot": {"structure": {"footprint": [2, 2]}, "invulnerable": true}, "drill": {"structure": {"footprint": [2, 2], "on": "spot"}, "inc)r"
    R"r(ome": {"gold": 1}}}})r";
} // namespace

int main() {
    const struct {
        const char* preset;
        uint64_t expected;
    } kinds[] = {
        {"classic", 0x7d5cf1dc5b9b8d6aull}, {"continents", 0x23ffad663c4ad970ull},
        {"islands", 0xe7daacf8c35eaf54ull}, {"highlands", 0xd09c91c9fe3ba40eull},
        {"canyons", 0xfe23de5d0d183651ull}, {"metal", 0xd3597baab2d6142dull},
        {"caves", 0xe397979061852c4full}, {"lanes", 0xabe086117ca1d37aull},
        {"field", 0x9be69aea544bcfddull}, {"rocky", 0x335015359ea2d86cull},
        {"moon", 0x1d2731dff570308full}, {"ocean", 0xdebd173ea6b18e50ull}};
    const char* params[] = {"{}", R"({"shape":"island","scale":11,"octaves":7,"warp":1.5,"moisture":0.2,"temperature":0.8,"plateau":0.8,"levels":5,"rivers":0.9,"water":0.35})"};
    const Json rules = Json::parse(kRules);
    const game::Rules loaded = game::loadRules(rules);
    int bad = 0;
    for (const auto& kind : kinds) {
        const std::string name = kind.preset;
        const bool planet = name == "rocky" || name == "moon" || name == "ocean";
        uint64_t sum = 0;
        for (const char* param : params) {
            if (planet && param != params[0]) continue;
            for (const char* symmetry : {"auto", "none", "mirror", "rotational"}) {
                if (planet && std::string(symmetry) != "auto") continue;
                gen::GenRequest q;
                q.preset = name, q.players = symmetry[0] == 'r' ? 4 : 2, q.symmetry = symmetry, q.params = Json::parse(param);
                q.seed = 977 + uint64_t(symmetry[0]);
                Json map = Json::parse(R"({"name":"g","size":[48,48],"players":[]})");
                std::string error;
                const bool made = gen::generateMap(q, loaded, rules, map, &error);
                sum = (sum ^ (made ? gen::mapHash(map) : 1)) * 1099511628211ull;
                sum ^= sum >> 29;
            }
        }
        if (sum != kind.expected) std::printf("{\"%s\", 0x%016llxull}, ", kind.preset, static_cast<unsigned long long>(sum)), ++bad;
    }
    std::puts(bad ? "" : "ok");
    return bad != 0;
}
