// Changes of a road network in the editor (engine/fledge/road_edit.fdg) through the operations of the editor.
#include "by_order.h"
#include "apps/editor/core/Workspace.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <string>

using namespace nemi;

namespace {

struct Dice {
    uint64_t state;
    int roll(int n) {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        return int((state >> 33) % uint64_t(n));
    }
    int from(int low, int high) { return low + roll(high - low + 1); }
};

Json place(Dice& dice, int size) {
    Json p = Json::array();
    for (int k = 0; k < 2; ++k) p.push(Json::numberText(std::to_string(dice.roll(size)) + "." + std::to_string(dice.roll(10))));
    if (dice.roll(4) == 0) p.push(Json::number(int64_t(dice.from(-4, 6))));
    return p;
}

Json id(Dice& dice, int most) { return Json::number(int64_t(dice.from(1, most))); }

// Lanes of an edge for the end of a road, and the end on it.
Json lanes(Dice& dice, const Json& edges) {
    Json out = Json::object();
    out.set("edge", edges[size_t(dice.roll(int(edges.size())))]["id"]);
    if (dice.roll(3) == 0) out.set("lanes", Json::number(int64_t(dice.roll(5) / 4)));
    else {
        const int first = dice.roll(8) / 5;
        Json list = Json::array();
        list.push(Json::number(int64_t(first)));
        if (dice.roll(2)) list.push(Json::number(int64_t(first + dice.roll(5) / 4)));
        out.set("lanes", list);
    }
    out.set("dir", Json::number(int64_t(dice.roll(2) ? 1 : -1)));
    return out;
}

void water(editor::MapDoc& map, Dice& dice, int size) {
    map.data.w = map.data.h = size;
    map.data.cells.assign(size_t(size * size), '.');
    for (int rivers = dice.roll(3); rivers > 0; --rivers) {
        const int at = dice.roll(size), wide = dice.from(1, 5), across = dice.roll(2);
        for (int a = 0; a < size; ++a)
            for (int b = at; b < std::min(size, at + wide); ++b) map.data.cells[size_t(across ? a * size + b : b * size + a)] = '~';
    }
}

} // namespace

int main(int count, char** words) {
    const int first = count > 1 ? std::stoi(words[1]) : 0, last = count > 2 ? std::stoi(words[2]) : 60;
    const bool aloud = count > 3;
    static const char* kinds[] = {"street_2", "street_2_parking", "avenue_6", "dirt_road", "gravel_road", "farm_track", "highway_4", "highway_ramp", "one_way_2", "rural_2", "cobble_street"};
    uint64_t digest = 14695981039346656037ull;
    int done = 0, refused = 0;
    editor::Workspace ws;
    ws.project.dir = ".";
    for (int run = first; run < last; ++run) {
        Dice dice{uint64_t(run) * 7919 + 17};
        const int size = dice.from(24, 90);
        ws.map = {};
        water(ws.map, dice, size);
        Json types = ws.call("road_types", Json::object(), "test")["types"];
        for (int step = 0; step < 14; ++step) {
            const Json now = ws.call("road_network", Json::object(), "test");
            const Json &edges = now["edges"], &nodes = now["nodes"];
            const int most = int(nodes.size()) + 1;
            Json p = Json::object();
            const char* op = "road_add";
            const int what = step < 3 ? 0 : dice.roll(10);
            if (what < 6) {
                const int way = dice.roll(3);
                p.set("curve", Json::string(way == 0 ? "straight" : way == 1 ? "smooth" : "bezier"));
                p.set("type", dice.roll(3) ? types[size_t(dice.roll(int(types.size())))]["id"] : Json::string(kinds[dice.roll(11)]));
                Json points = Json::array();
                for (int n = way == 2 ? 4 : dice.from(2, 5), i = 0; i < n; ++i)
                    points.push(dice.roll(8) == 0 && !(way == 2 && (i == 1 || i == 2)) ? id(dice, most) : place(dice, size));
                p.set("points", points);
                if (dice.roll(3) == 0) p.set("snap", Json::number(int64_t(dice.roll(6))));
                if (dice.roll(4) == 0) p.set("reversed", Json::fromBool(true));
                if (edges.size() && dice.roll(4) == 0) p.set("fromLanes", lanes(dice, edges));
                if (edges.size() && dice.roll(5) == 0) p.set("toLanes", lanes(dice, edges));
            } else if (what == 6) {
                op = "road_split";
                p.set("edge", id(dice, most));
                if (dice.roll(2)) p.set("at", place(dice, size));
                else if (dice.roll(3)) p.set("t", Json::numberText("0." + std::to_string(dice.from(10, 99))));
            } else if (what == 7) {
                op = "road_node_set";
                p.set("node", id(dice, most));
                for (const char* axis : {"x", "z", "y"})
                    if (dice.roll(3)) p.set(axis, Json::numberText(std::to_string(dice.roll(*axis == 'y' ? 6 : size)) + ".25"));
            } else if (what == 8) {
                op = "road_delete";
                for (const char* list : {"edges", "nodes"}) {
                    if (dice.roll(2)) continue;
                    Json ids = Json::array();
                    for (int n = dice.from(1, 2); n > 0; --n) ids.push(id(dice, most));
                    p.set(list, ids);
                }
                if (dice.roll(8) == 0) p.set("all", Json::fromBool(true));
            } else {
                op = dice.roll(2) ? "road_stop_set" : "road_driveway_set";
                p.set("edge", id(dice, most));
                p.set("at", Json::numberText("0." + std::to_string(dice.from(10, 90))));
            }
            const Json result = ws.call(op, p, "test");
            const std::string said = result.dump();
            result.has("error") ? ++refused : ++done;
            uint64_t own = 14695981039346656037ull;
            for (const char c : said) own = (own ^ uint8_t(c)) * 1099511628211ull;
            digest = (digest ^ own) * 1099511628211ull;
            if (aloud) std::printf("%d %d %s %016llx %s\n", run, step, op, (unsigned long long)own, result.has("error") ? result.dump().c_str() : "");
        }
    }
    std::printf("roads %d changed, %d refused, %016llx\n", done, refused, (unsigned long long)digest);
    std::fflush(stdout);
    if (count <= 1) NEMI_TEST_CHECK(digest == BY_ORDER(0x2905be167814fea3ull, 0x8db98b8ef059213full));
    return 0;
}
