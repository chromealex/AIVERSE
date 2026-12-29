// The documents of a road network and of the kinds of roads (docs/roads.md), good and broken ones. The recorded results are those of the C++
// that engine/fledge/road_data.fdg and road_types.fdg took the place of: they must not change with the platform.
#include "engine/roads/RoadNet.h"
#include <cstdio>
#include <random>
#include <sstream>
#include <stdexcept>
using namespace nemi;
using namespace nemi::roads;

static uint64_t hash = 1469598103934665603u;
static void add(uint64_t value) { hash = (hash ^ value) * 1099511628211u; }
static void add(const std::string& text) {
    for (char c : text) add(uint64_t(uint8_t(c)));
    add(uint64_t(text.size()));
}
static void add(Real value) { add(uint64_t(value.bits())); }
static void add(Vec2 p) {
    add(p.x);
    add(p.y);
}
static void count(int64_t value) { add(uint64_t(value)); }

static void add(const RoadSideDef& s) {
    for (Real v : {s.curbHeight, s.shoulder, s.sidewalk, s.barrierHeight}) add(v);
    for (int v : {int(s.curb), int(s.shoulderSurface), int(s.sidewalkSurface), int(s.barrier)}) count(v);
}
static void add(const RoadTypeDef& t) {
    for (const std::string& text : {t.id, t.name, t.category, t.look.dump(-1)}) add(text);
    for (const auto* lanes : {&t.forward, &t.backward}) {
        count(int64_t(lanes->size()));
        for (const RoadLaneDef& l : *lanes) {
            count(int(l.use));
            add(l.width);
        }
    }
    add(t.median);
    add(t.left);
    add(t.right);
    for (int v : {int(t.medianSurface), int(t.medianBarrier), int(t.surface), int(t.centre), int(t.laneLines), int(t.crossings), int(t.builtin)}) count(v);
    add(t.speed);
    for (const auto& p : t.props) {
        for (const std::string& text : {p.shape, p.model, p.type}) add(text);
        count(p.side);
        for (Real v : {p.spacing, p.phase, p.offset, p.scale}) add(v);
        count(p.onBridges);
    }
}
static void add(const RoadNetwork& net) {
    count(net.signals);
    add(net.extra.dump(-1));
    for (const auto& n : net.nodes) {
        count(n.id);
        add(n.p);
        add(n.y);
    }
    for (const RoadEdge& e : net.edges) {
        for (int v : {e.id, e.a, e.b, e.typeIndex, int(e.curved), int(e.reversed)}) count(v);
        add(e.type);
        add(e.c1);
        add(e.c2);
        add(e.y1);
        add(e.y2);
        for (const auto& a : e.attach)
            for (int v : {int(a.edge), int(a.dir), int(a.lane0), int(a.lane1)}) count(v);
        for (const auto& b : e.bays) {
            for (Real v : {b.at, b.length, b.taper, b.width, b.stall}) add(v);
            for (int v : {int(b.side), int(b.shelter), int(b.parking), int(b.inside)}) count(v);
        }
        for (const auto& d : e.driveways) {
            for (Real v : {d.at, d.width, d.depth}) add(v);
            count(d.side);
        }
        add(e.bridge.scheme);
        add(e.bridge.material);
        count(e.bridge.spans);
        add(e.bridge.openFraction);
        add(e.bridge.waterLevel);
    }
}

// Texts of documents. Everything goes out with <<, whose sides have an order.
static std::mt19937 random_numbers(5);
static int below(int n) { return int(random_numbers() % unsigned(n)); }
static const char* one_of(std::initializer_list<const char*> list) { return list.begin()[below(int(list.size()))]; }
static std::string number() {
    const int kind = below(5);
    const std::string whole = std::to_string(below(40));
    if (kind == 3) return "-" + whole + ".3333333333";
    return whole + (kind == 0 ? "" : kind == 1 ? ".5" : kind == 2 ? ".125" : ".0000071");
}
static std::string wrong() { return one_of({"null", "\"a\"", "1e3", "-1", "[]", "{}", "true", "[1,2]", "99999999999999999999", "0", "12345678901"}); }
static std::string number_or_wrong() { return below(60) ? number() : wrong(); }
static std::string small_or_wrong() { return below(60) ? std::to_string(below(12)) : wrong(); }
static std::string surface() { return below(60) ? one_of({"\"grass\"", "\"dirt\"", "\"paving\""}) : wrong(); }

static std::string network(bool good) {
    const int nodes = 2 + below(5), edges = 1 + below(5);
    std::ostringstream s;
    const auto real = [&] { return good ? number() : number_or_wrong(); };
    const auto small = [&](const char* right) { return good ? std::string(right) : small_or_wrong(); };
    s << "{\"signals\":" << (below(2) ? "true" : "false");
    if (below(2)) s << ",\"replaces\":[\"a\\\"b\",1.50]";
    s << ",\"nodes\":[";
    for (int i = 0; i < nodes; ++i) {
        s << (i ? ",{\"id\":" : "{\"id\":") << (good || below(80) ? i + 1 : below(5)) << ",\"x\":" << real() << ",\"z\":" << real();
        if (below(2)) s << ",\"y\":" << real();
        s << "}";
    }
    s << "],\"edges\":[";
    for (int i = 0; i < edges; ++i) {
        const int a = below(nodes) + 1, b = !good && !below(90) ? a : a % nodes + 1;
        s << (i ? ",{\"id\":" : "{\"id\":") << i + 1 << ",\"a\":" << a << ",\"b\":" << b;
        s << ",\"type\":\"" << one_of({"street_2", "avenue_6", "highway_4", "trail", "one_way_2"}) << "\"";
        if (below(2))
            for (const char* name : {"c1", "c2"}) {
                s << ",\"" << name << "\":[" << real() << "," << real();
                if (below(2)) s << "," << real();
                s << "]";
            }
        if (!below(4)) s << ",\"y1\":" << real();
        if (!below(4)) s << ",\"y2\":" << real();
        if (!below(5)) s << ",\"reversed\":true";
        if (!good && !below(9))
            s << ",\"attachA\":{\"edge\":" << below(edges) + 1 << ",\"dir\":" << one_of({"1", "-1", "2"}) << ",\"lanes\":" << one_of({"0", "1", "[0,1]", "[1,0]", "[0]", "9"}) << "}";
        if (!below(3)) {
            s << ",\"driveways\":[{\"at\":0.25";
            if (below(2)) s << ",\"side\":-1";
            if (below(2)) s << ",\"width\":4";
            if (below(2)) s << ",\"depth\":" << (good ? "3" : number_or_wrong());
            s << "}]";
        }
        if (!below(3))
            s << ",\"" << one_of({"stops", "parking"}) << "\":[{\"at\":" << real() << ",\"length\":" << small("20") << ",\"width\":" << small("2.5")
              << ",\"stall\":5,\"inside\":true,\"shelter\":false},{}]";
        if (!below(5)) {
            s << ",\"bridge\":{\"scheme\":\"" << one_of({"beam", "", "truss-deck"}) << "\",\"spans\":" << small("4") << ",\"open\":0.5,\"material\":\"" << one_of({"steel", "stone"}) << "\"";
            if (below(2)) s << ",\"waterLevel\":" << real();
            s << "}";
        }
        s << "}";
    }
    s << "]}";
    return s.str();
}

static std::string kinds() {
    std::ostringstream s;
    s << "{";
    if (below(2)) s << "\"cellMeters\":" << one_of({"4", "2.5", "3", "4", "2", "1.5", "7", "0", "\"x\""}) << ",";
    if (!below(5)) s << "\"builtin\":false,";
    for (int i = 0; i < 3; ++i) {
        s << "\"" << one_of({"mine", "street_2", "_city", "trail", "other"}) << "\":{";
        if (below(3)) s << "\"extends\":\"" << one_of({"_city", "avenue_4", "street_2", "_highway", "rural_2", "trail", "mine"}) << "\",";
        if (below(2))
            s << "\"lanes\":{\"forward\":"
              << one_of({"2", "[\"car\",\"parking\"]", "[{\"use\":\"bus\",\"width\":3},\"tram\"]", "1", "3", "0", "2", "9", "[\"parking\",\"car\"]", "[1]", "0"})
              << ",\"width\":" << number_or_wrong() << "},";
        if (below(2)) {
            if (below(2)) s << "\"median\":" << number() << ",";
            else s << "\"median\":{\"width\":2,\"curb\":true,\"surface\":" << surface() << "},";
        }
        if (below(2)) s << "\"sides\":{\"curbHeight\":" << number_or_wrong() << ",\"sidewalk\":" << small_or_wrong() << ",\"barrier\":\"wall\"},";
        if (below(2)) s << "\"left\":{\"shoulder\":" << small_or_wrong() << ",\"shoulderSurface\":" << surface() << "},";
        if (!below(3)) s << "\"look\":{\"median\":{\"a\":1.50},\"b\":[]},";
        if (!below(3)) s << "\"speed\":" << small_or_wrong() << ",";
        if (!below(4)) s << "\"abstract\":true,";
        if (below(2)) s << "\"props\":[{\"shape\":\"tree\",\"spacing\":" << small_or_wrong() << ",\"side\":2,\"offset\":" << number_or_wrong() << "},{\"model\":\"m\",\"phase\":3}],";
        s << "\"name\":\"n\"}" << (i < 2 ? "," : "");
    }
    s << "}";
    return s.str();
}

static int failures = 0;
static void check(const char* what, int good, int good_before, uint64_t recorded) {
    std::printf("%s: %d good, %016llx\n", what, good, static_cast<unsigned long long>(hash));
    if (good != good_before || hash != recorded) ++failures;
}

template <class Work> static int run(int times, Work work) {
    int good = 0;
    for (int i = 0; i < times; ++i) {
        try {
            work(i);
            ++good;
        } catch (const std::exception& e) {
            add(std::string(e.what()));
        }
    }
    return good;
}

int main() {
    const std::vector<RoadTypeDef> library = loadRoadTypes(Json());
    for (const RoadTypeDef& t : library) add(t);
    check("kinds that come with the engine", int(library.size()), 28, NEMI_NUMERIC_FLOAT ? 0xbdf3d150f48c3eddu : 0xac493541744fefcdu);
    int good = run(1500, [](int) {
        const Json rules = Json::parse(kinds());
        for (const RoadTypeDef& t : loadRoadTypes(rules)) add(t);
        add(roadCellMeters(rules));
    });
    check("kinds of a game", good, NEMI_NUMERIC_FLOAT ? 316 : 312, NEMI_NUMERIC_FLOAT ? 0xd27a87222eb813b6u : 0x5d66d561e10d505au);
    good = run(3000, [&](int i) {
        const RoadNetwork net = parseRoadNetwork(Json::parse(network(i % 3 == 0)), library);
        add(net);
        add(roadNetworkToJson(net).dump(-1));
    });
    check("networks", good, NEMI_NUMERIC_FLOAT ? 2106 : 2070, NEMI_NUMERIC_FLOAT ? 0x64f36f83b9542aa0u : 0x7f00b302a8e143c3u);
    std::printf("%d failures\n", failures);
    return failures ? 1 : 0;
}
