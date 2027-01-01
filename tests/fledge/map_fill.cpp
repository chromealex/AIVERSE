// What stands on maps made from a seed: cities (engine/fledge/city_plan.fdg, city_fill.fdg) and planets with their moons (planet_land.fdg, planet_fill.fdg)
// through generateMap, compared with digests of the C++ that was here before, to the bit.
#include "engine/game/gen/MapGen.h"
#include <cstdio>

using namespace nemi;

namespace {
std::string type(const char* id, const char* tags, int w = 0, int h = 0) {
    std::string body = w ? "\"structure\":{\"footprint\":[" + std::to_string(w) + "," + std::to_string(h) + "]}," : "";
    return std::string("\"") + id + "\":{" + body + "\"tags\":[" + tags + "],\"health\":{\"max\":100}}";
}
std::string cityRules() {
    return R"({"terrain":{"layers":[{"id":"grass"},{"id":"asphalt"},{"id":"pavement"},{"id":"lot"}]},"driving":{"metersPerCell":4,"vehicles":)"
           R"({"bus":{"length":2.5,"width":0.7},"sedan":{"length":1.2,"width":0.5}}},"types":{)" +
           type("h1", "\"building\",\"residential\"", 3, 3) + "," + type("h2", "\"building\",\"residential\"", 2, 3) + "," +
           type("s1", "\"building\",\"commercial\"", 4, 4) + "," + type("w1", "\"building\",\"industrial\"", 6, 4) + "," + type("oak", "\"tree\"") + "," +
           type("shrub", "\"bush\"") + "," + type("lamp", "\"lamp\",\"prop\"") + "," + type("bench", "\"prop\"") + "," + type("man", "\"pedestrian\"") + "," +
           type("sedan", "") + "," + type("bus", "") + "," + type("taxi", "\"vehicle\"") + "}}";
}
const char* const kPlanetRules =
    R"({"resources":{"gold":{"start":500}},"types":{"hall":{"structure":{"footprint":[4,4]},"health":{"max":1500},"produces":["worker"],"dropoff":["gold"]},)"
    R"("worker":{"move":{"speed":2.4,"radius":0.35},"gather":{"gold":{}},"builds":["hall"],"cost":{"gold":50,"time":10}},"mine":{"structure":)"
    R"({"footprint":[3,3]},"invulnerable":true,"resourceNode":{"resource":"gold","amount":10000}},"tree":{"structure":{"footprint":[1,1]},"invulnerable":true},)"
    R"("wolf":{"health":{"max":300},"move":{"speed":2},"neutral":{"leash":8},"weapons":[{"range":1,"damage":10,"cooldown":1}]}}})";

uint64_t digest(const std::string& rulesText, const char* preset, const std::vector<std::string>& params, int seeds) {
    const Json rules = Json::parse(rulesText);
    const game::Rules loaded = game::loadRules(rules);
    uint64_t sum = 0;
    for (const auto& param : params) for (int seed = 0; seed < seeds; ++seed) {
        gen::GenRequest q;
        q.preset = preset, q.players = 1 + seed % 3, q.seed = 977 + uint64_t(seed) * 31, q.params = Json::parse(param);
        Json map = Json::parse(R"({"name":"g","players":[]})");
        std::string error;
        sum = (sum ^ (gen::generateMap(q, loaded, rules, map, &error) ? gen::mapHash(map) : 1)) * 1099511628211ull;
        sum ^= sum >> 29;
    }
    return sum;
}
} // namespace

int main() {
    const std::vector<std::string> city = {
        R"({"size":[96,72]})", R"({"size":[61,150],"relief":12,"roundabouts":0.9,"parking":0.6,"cars":0.8,"people":0.5})",
        R"({"size":[256,256],"river":false,"arterialSpacing":17,"blockWidth":9,"blockDepth":20,"trees":true,"props":0.7})",
        R"({"size":[128,96],"relief":40,"blockWidth":40,"arterialSpacing":60,"parks":0,"parking":0,"downtown":0.6,"riverWidth":3})"};
    const std::vector<std::string> organic = {
        R"({"layout":"organic","size":[128,128]})", R"({"layout":"organic","size":[160,224],"river":0.5,"downtown":0.2,"radials":0.4,"parks":0.7,"roundabouts":1})"};
    const std::vector<std::string> planet = {
        "{}", R"({"heights":"fbm","water":0.5,"craters":5,"faceSize":20,"connect":"ground"})", R"({"peaks":0.4,"water":0.6,"relief":30,"scale":7,"warp":2,"ridged":0.9,"moon":false})",
        R"({"layout":"separate","moonResources":4,"moonParams":{"craters":9,"scale":10},"objects":[{"type":"mine","near":3,"far":5,"pole":2},{"type":"wolf","far":2}]})"};
    const struct { const char* name; uint64_t is, expected; } all[] = {
        {"city", digest(cityRules(), "city", city, 3), 0x13bbffdf3af27341ull},
        {"metropolis", digest(cityRules(), "metropolis", organic, 2), 0xa2b5001621fad847ull},
        {"rocky", digest(kPlanetRules, "rocky", planet, 5), 0x4de1147efd60773cull},
        {"moon", digest(kPlanetRules, "moon", planet, 5), 0xf946f9ecc7478f25ull},
        {"ocean", digest(kPlanetRules, "ocean", planet, 5), 0x6242be84190ec3a8ull},
    };
    int bad = 0;
    for (const auto& one : all) if (one.is != one.expected) std::printf("%s: 0x%016llxull\n", one.name, static_cast<unsigned long long>(one.is)), ++bad;
    std::puts(bad ? "" : "ok");
    return bad != 0;
}
