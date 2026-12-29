#include "GameWater.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace nemi::game::water {

namespace {

float num(const Json& j, const char* key, float def) { return j.has(key) ? float(j[key].toDouble(def)) : def; }
std::string str(const Json& j, const char* key, const std::string& def) { return j.has(key) ? j.getStr(key, def) : def; }
// [a, b] or a single number for both
void range(const Json& j, const char* key, float& lo, float& hi) {
    if (!j.has(key)) return;
    const Json& v = j[key];
    if (v.isArray() && v.size() >= 2) { lo = float(v[size_t(0)].toDouble(lo)); hi = float(v[size_t(1)].toDouble(hi)); }
    else if (v.isNumber()) lo = hi = float(v.toDouble(lo));
    if (hi < lo) std::swap(lo, hi);
}
Json rangeJson(float a, float b) { Json r = Json::array(); r.push(Json::number(double(a), 2)); r.push(Json::number(double(b), 2)); return r; }

ShoreKind parseKind(const std::string& s, const std::string& id) {
    if (s == "embankment") return ShoreKind::Embankment;
    if (s == "cliff") return ShoreKind::Cliff;
    if (s == "beach") return ShoreKind::Beach;
    if (s == "natural") return ShoreKind::Natural;
    throw std::runtime_error("shore type '" + id + "': unknown kind '" + s + "' (embankment | cliff | beach | natural)");
}

void readType(ShoreType& t, const Json& j) {
    if (j.has("name")) t.name = j.getStr("name");
    if (j.has("kind")) t.kind = parseKind(j.getStr("kind"), t.id);
    const Json& wall = j["wall"];
    t.wallHeight = num(wall, "height", t.wallHeight);
    t.wallSurface = str(wall, "surface", t.wallSurface);
    const Json& edge = j["edge"];
    t.parapet = str(edge, "parapet", t.parapet);
    if (t.parapet != "none" && t.parapet != "railing" && t.parapet != "stone")
        throw std::runtime_error("shore type '" + t.id + "': edge.parapet '" + t.parapet + "' (none | railing | stone)");
    t.parapetHeight = num(edge, "height", t.parapetHeight);
    t.postSpacing = std::max(0.5f, num(edge, "post", t.postSpacing));
    const Json& prom = j["promenade"];
    t.promenade = std::max(0.0f, num(prom, "width", t.promenade));
    t.promenadeSurface = str(prom, "surface", t.promenadeSurface);
    t.stairs = num(j, "stairs", t.stairs);
    range(j, "height", t.heightMin, t.heightMax);
    range(j, "slope", t.slopeMin, t.slopeMax);
    t.slopeMin = std::clamp(t.slopeMin, 20.0f, 89.0f); t.slopeMax = std::clamp(t.slopeMax, t.slopeMin, 89.0f);
    t.top = std::max(0.0f, num(j, "topWidth", t.top));
    if (t.kind == ShoreKind::Cliff) { t.rockSurface = str(j, "surface", t.rockSurface); t.topSurface = str(j, "top", t.topSurface); }
    t.rubble = j.has("rubble") ? j.getBool("rubble") : t.rubble;
    t.foam = j.has("foam") ? j.getBool("foam") : t.foam;
    range(j, "width", t.widthMin, t.widthMax);
    if (t.kind == ShoreKind::Beach || t.kind == ShoreKind::Natural) t.sandSurface = str(j, "surface", t.sandSurface);
    t.surf = j.has("surf") ? j.getBool("surf") : t.surf;
    if (j.has("props")) {
        if (!j["props"].isArray()) throw std::runtime_error("shore type '" + t.id + "': props must be an array");
        t.props.clear();
        for (auto& p : j["props"].items()) {
            ShoreProp sp;
            sp.shape = p.getStr("shape"); sp.model = p.getStr("model");
            if (sp.shape.empty() && sp.model.empty()) throw std::runtime_error("shore type '" + t.id + "': a prop needs \"shape\" or \"model\"");
            sp.spacing = std::max(1.0f, num(p, "spacing", sp.spacing));
            sp.phase = num(p, "phase", sp.phase); sp.offset = num(p, "offset", sp.offset); sp.scale = num(p, "scale", sp.scale);
            t.props.push_back(sp);
        }
    }
    if (j.has("textures")) for (auto& [k, v] : j["textures"].members()) if (v.isString()) t.textures[k] = v.str();
}

std::vector<ShoreType> builtins() {
    std::vector<ShoreType> out;
    ShoreType e; e.id = "embankment"; e.name = "Набережная"; e.kind = ShoreKind::Embankment;
    e.props = {{"lamp", "", 25, 4, -1, 1}, {"bench", "", 40, 12, -1, 1}, {"bollard", "", 30, 20, -1, 1}};
    out.push_back(e);
    ShoreType s = e; s.id = "embankment_stone"; s.name = "Набережная с каменным парапетом"; s.parapet = "stone"; s.parapetHeight = 0.8f;
    out.push_back(s);
    ShoreType c; c.id = "cliff"; c.name = "Отвесные скалы"; c.kind = ShoreKind::Cliff; c.props = {};
    out.push_back(c);
    ShoreType b; b.id = "beach"; b.name = "Пляж"; b.kind = ShoreKind::Beach;
    b.props = {{"umbrella", "", 16, 6, -1, 1}, {"lounger", "", 16, 7.5f, -1, 1}, {"lifeguard", "", 200, 60, -1, 1}};
    out.push_back(b);
    ShoreType n; n.id = "bank"; n.name = "Травяной берег"; n.kind = ShoreKind::Natural; n.widthMin = 6; n.widthMax = 10;
    n.sandSurface = "soil"; n.surf = false; n.props = {};
    out.push_back(n);
    for (auto& t : out) t.builtin = true;
    return out;
}

std::vector<render::float3> line(const Body& B) {
    std::vector<render::float3> out;
    for (auto& p : B.points) out.push_back({p[0], p[1], p[2]});
    return out;
}
fledge::BankSea sea(const Body& B) {
    using Sea = fledge::BankSea;
    if (B.kind != Kind::Sea) return Sea::No;
    return B.side == "south" ? Sea::South : B.side == "north" ? Sea::North : B.side == "east" ? Sea::East : Sea::West;
}

} // namespace

const char* kindName(Kind k) { return k == Kind::Strait ? "strait" : k == Kind::Sea ? "sea" : "river"; }
const char* shoreKindName(ShoreKind k) {
    switch (k) { case ShoreKind::Cliff: return "cliff"; case ShoreKind::Beach: return "beach"; case ShoreKind::Natural: return "natural"; default: return "embankment"; }
}

int ShoreTypes::find(const std::string& id) const {
    for (size_t i = 0; i < list.size(); ++i) if (list[i].id == id) return int(i);
    return -1;
}
int ShoreTypes::defaultOf(ShoreKind k) const {
    for (size_t i = 0; i < list.size(); ++i) if (list[i].kind == k) return int(i);
    return -1;
}

ShoreTypes loadShoreTypes(const Json& j) {
    if (!j.isNull() && !j.isObject()) throw std::runtime_error("shoreTypes: an object of shore type id -> definition");
    ShoreTypes T;
    if (j.isNull() || j.getBool("builtin", true)) T.list = builtins();
    if (j.isObject()) T.cellMeters = std::max(0.1f, num(j, "cellMeters", 4));
    if (j.isObject())
        for (auto& [id, v] : j.members()) {
            if (id == "cellMeters" || id == "builtin") continue;
            if (!v.isObject()) throw std::runtime_error("shore type '" + id + "': an object");
            int at = T.find(id);
            ShoreType t;
            if (at >= 0) t = T.list[size_t(at)];
            else if (v.has("extends")) {
                const int base = T.find(v.getStr("extends"));
                if (base < 0) throw std::runtime_error("shore type '" + id + "': unknown base '" + v.getStr("extends") + "'");
                t = T.list[size_t(base)];
            } else if (!v.has("kind")) throw std::runtime_error("shore type '" + id + "': needs \"kind\" or \"extends\"");
            t.id = id; t.builtin = false;
            if (t.name.empty()) t.name = id;
            readType(t, v);
            if (at >= 0) T.list[size_t(at)] = t; else T.list.push_back(t);
        }
    return T;
}

Json shoreTypeToJson(const ShoreType& t) {
    Json r = Json::object();
    r.set("id", Json::string(t.id)); r.set("name", Json::string(t.name)); r.set("kind", Json::string(shoreKindName(t.kind)));
    if (t.kind == ShoreKind::Embankment) {
        Json wall = Json::object(); wall.set("height", Json::number(double(t.wallHeight), 2)); wall.set("surface", Json::string(t.wallSurface)); r.set("wall", wall);
        Json e = Json::object(); e.set("parapet", Json::string(t.parapet)); e.set("height", Json::number(double(t.parapetHeight), 2)); e.set("post", Json::number(double(t.postSpacing), 2)); r.set("edge", e);
        Json p = Json::object(); p.set("width", Json::number(double(t.promenade), 2)); p.set("surface", Json::string(t.promenadeSurface)); r.set("promenade", p);
        r.set("stairs", Json::number(double(t.stairs), 1));
    } else if (t.kind == ShoreKind::Cliff) {
        r.set("height", rangeJson(t.heightMin, t.heightMax)); r.set("slope", rangeJson(t.slopeMin, t.slopeMax));
        r.set("topWidth", Json::number(double(t.top), 2)); r.set("surface", Json::string(t.rockSurface)); r.set("top", Json::string(t.topSurface));
        r.set("rubble", Json::fromBool(t.rubble)); r.set("foam", Json::fromBool(t.foam));
    } else {
        r.set("width", rangeJson(t.widthMin, t.widthMax)); r.set("surface", Json::string(t.sandSurface)); r.set("surf", Json::fromBool(t.surf));
    }
    Json props = Json::array();
    for (auto& p : t.props) {
        Json q = Json::object();
        if (!p.shape.empty()) q.set("shape", Json::string(p.shape));
        if (!p.model.empty()) q.set("model", Json::string(p.model));
        q.set("spacing", Json::number(double(p.spacing), 2));
        props.push(q);
    }
    r.set("props", props);
    r.set("builtin", Json::fromBool(t.builtin));
    return r;
}

int Network::index(int id) const {
    for (size_t i = 0; i < bodies.size(); ++i) if (bodies[i].id == id) return int(i);
    return -1;
}

Network parseNetwork(const Json& j, const ShoreTypes& T) {
    Network n;
    if (j.isNull()) return n;
    if (!j.isObject()) throw std::runtime_error("waterNetwork: an object with \"bodies\"");
    const Json& bodies = j["bodies"];
    if (!bodies.isNull() && !bodies.isArray()) throw std::runtime_error("waterNetwork.bodies: an array");
    for (auto& b : bodies.items()) {
        Body B;
        B.id = int(b.getInt("id", int64_t(n.bodies.size()) + 1));
        const std::string who = "water body " + std::to_string(B.id);
        if (n.index(B.id) >= 0) throw std::runtime_error(who + ": the id is used twice");
        const std::string k = b.getStr("kind", "river");
        if (k == "strait") B.kind = Kind::Strait; else if (k == "river") B.kind = Kind::River; else if (k == "sea") B.kind = Kind::Sea;
        else throw std::runtime_error(who + ": unknown kind '" + k + "' (strait | river | sea)");
        const Json& pts = B.kind == Kind::Sea ? (b.has("shore") ? b["shore"] : b["points"]) : b["points"];
        if (!pts.isArray() || pts.size() < 2) throw std::runtime_error(who + (B.kind == Kind::Sea ? ": \"shore\" needs at least two points [x, z]" : ": \"points\" needs at least two points [x, z, width]"));
        for (auto& p : pts.items()) {
            if (!p.isArray() || p.size() < 2) throw std::runtime_error(who + ": a point is [x, z" + std::string(B.kind == Kind::Sea ? "]" : ", width]"));
            std::array<float, 3> q{float(p[size_t(0)].toDouble()), float(p[size_t(1)].toDouble()), p.size() > 2 ? float(p[size_t(2)].toDouble()) : 30.0f};
            if (B.kind != Kind::Sea && q[2] <= 0) throw std::runtime_error(who + ": width must be over 0 metres");
            B.points.push_back(q);
        }
        if (B.kind == Kind::Sea) {
            B.side = b.getStr("side", "south");
            if (B.side != "north" && B.side != "south" && B.side != "east" && B.side != "west")
                throw std::runtime_error(who + ": side '" + B.side + "' (north | south | east | west)");
        }
        B.depth = std::max(0.5f, num(b, "depth", B.kind == Kind::Sea ? 6.0f : 3.0f));
        const Json& sh = b["shores"];
        B.autoShores = sh.isNull() || (sh.isString() && sh.str() == "auto");
        if (sh.isString() && sh.str() != "auto") throw std::runtime_error(who + ": shores is \"auto\" or a list of segments");
        if (sh.isArray()) {
            B.autoShores = true;   // a list: hand-drawn entries are kept, auto fills the gaps
            for (auto& s : sh.items()) {
                Segment g;
                g.side = int(s.getInt("side", 1)) < 0 ? -1 : 1;
                g.from = num(s, "from", 0); g.to = num(s, "to", 0);
                g.type = s.getStr("type");
                g.generated = s.getBool("auto", false);
                if (T.find(g.type) < 0) throw std::runtime_error(who + ": unknown shore type '" + g.type + "' (water_types lists them)");
                if (g.to <= g.from) throw std::runtime_error(who + ": a shore segment needs to > from");
                B.shores.push_back(g);
            }
        }
        n.bodies.push_back(std::move(B));
    }
    if (j.has("tiles")) for (auto& [k, v] : j["tiles"].members()) if (v.isString() && v.str().size() == 1) n.tiles[k] = v.str();
    n.baked = j["baked"];
    return n;
}

Json networkToJson(const Network& n) {
    Json r = Json::object();
    Json bodies = Json::array();
    for (auto& B : n.bodies) {
        Json b = Json::object();
        b.set("id", Json::number(int64_t(B.id)));
        b.set("kind", Json::string(kindName(B.kind)));
        if (B.kind == Kind::Sea) b.set("side", Json::string(B.side));
        Json pts = Json::array();
        for (auto& p : B.points) {
            Json q = Json::array(); q.push(Json::number(double(p[0]), 2)); q.push(Json::number(double(p[1]), 2));
            if (B.kind != Kind::Sea) q.push(Json::number(double(p[2]), 1));
            pts.push(q);
        }
        b.set(B.kind == Kind::Sea ? "shore" : "points", pts);
        b.set("depth", Json::number(double(B.depth), 1));
        if (B.shores.empty()) b.set("shores", Json::string("auto"));
        else {
            Json sh = Json::array();
            for (auto& s : B.shores) {
                Json q = Json::object();
                q.set("side", Json::number(int64_t(s.side)));
                q.set("from", Json::number(double(s.from), 1)); q.set("to", Json::number(double(s.to), 1));
                q.set("type", Json::string(s.type));
                if (s.generated) q.set("auto", Json::fromBool(true));
                sh.push(q);
            }
            b.set("shores", sh);
        }
        bodies.push(b);
    }
    r.set("bodies", bodies);
    if (!n.tiles.empty()) { Json t = Json::object(); for (auto& [k, v] : n.tiles) t.set(k, Json::string(v)); r.set("tiles", t); }
    if (!n.baked.isNull()) r.set("baked", n.baked);
    return r;
}

Geometry buildGeometry(const Network& n, int w, int h, float cm) {
    Geometry g;
    for (size_t bi = 0; bi < n.bodies.size(); ++bi) {
        const Body& B = n.bodies[bi];
        auto made = fledge::waterBanks(line(B), sea(B), {w, h, cm});
        if (made.empty()) g.issues.push_back("water body " + std::to_string(B.id) + ": too short");
        for (size_t k = 0; k < made.size(); ++k) {
            if (made[k].points.size() < 2) continue;
            Bank bank;
            bank.body = int(bi);
            bank.side = B.kind != Kind::Sea && k == 0 ? -1 : 1;
            bank.length = made[k].points.back().s;
            bank.openStart = made[k].first;
            bank.openEnd = made[k].last;
            bank.pts = std::move(made[k].points);
            g.banks.push_back(std::move(bank));
        }
    }
    return g;
}

const Bank* findBank(const Geometry& g, int bi, int side) {
    for (auto& b : g.banks) if (b.body == bi && b.side == side) return &b;
    return nullptr;
}

int shoreAt(const Network& n, const ShoreTypes& T, int bi, int side, float s) {
    if (bi < 0 || size_t(bi) >= n.bodies.size()) return -1;
    for (auto& g : n.bodies[size_t(bi)].shores) if (g.side == side && s >= g.from && s < g.to) return T.find(g.type);
    return -1;
}

std::vector<uint8_t> waterCells(const Network& n, const Geometry&, int w, int h, float cm) {
    std::vector<uint8_t> out(size_t(w) * size_t(h), 0);
    for (auto& B : n.bodies) fledge::waterCellsUnder(line(B), sea(B), {w, h, cm}, out);
    return out;
}

void markOpen(Geometry& g, const std::vector<uint8_t>& wet, int w, int h) {
    for (auto& b : g.banks) fledge::openBanks(b.pts, wet, w, h);
}

namespace {
fledge::BankLook sizes(const ShoreType& t) {
    fledge::BankLook r;
    r.wallHigh = t.wallHeight; r.parapetHigh = t.parapetHeight; r.posts = t.postSpacing; r.promenade = t.promenade; r.stairs = t.stairs;
    r.highMin = t.heightMin; r.highMax = t.heightMax; r.slopeMin = t.slopeMin; r.slopeMax = t.slopeMax; r.top = t.top;
    r.wideMin = t.widthMin; r.wideMax = t.widthMax;
    r.kind = fledge::BankKind(t.kind);
    return r;
}
} // namespace

fledge::BankLook shoreLook(const ShoreType& t) {
    fledge::BankLook r = sizes(t);
    r.parapet = t.parapet == "railing" ? 1 : t.parapet == "stone" ? 2 : 0;
    r.wall = fledge::shoreMaterial(t.wallSurface); r.paving = fledge::shoreMaterial(t.promenadeSurface);
    r.rock = fledge::shoreMaterial(t.rockSurface); r.grass = fledge::shoreMaterial(t.topSurface); r.sand = fledge::shoreMaterial(t.sandSurface);
    r.rubble = t.rubble; r.foam = t.foam; r.surf = t.surf;
    return r;
}

float cliffHeight(const ShoreType& t, int body, int side, float s, float from, float to, bool taperStart, bool taperEnd) {
    return fledge::bankCliff(sizes(t), body, side, s, from, to, taperStart, taperEnd);
}
float beachWidth(const ShoreType& t, int body, int side, float s) { return fledge::bankBeach(sizes(t), body, side, s); }
float footprintCells(const ShoreType& t, float cm) { return fledge::bankFootprint(sizes(t), cm); }

void classify(Network& n, const Geometry& g, const ShoreTypes& T, const std::function<bool(int, int)>& built, int w, int h) {
    for (size_t bi = 0; bi < n.bodies.size(); ++bi) {
        Body& B = n.bodies[bi];
        if (!B.autoShores) continue;
        std::erase_if(B.shores, [](const Segment& s) { return s.generated; });
        std::vector<Segment> made;
        for (int side : {-1, 1}) {
            const Bank* bank = findBank(g, int(bi), side);
            if (!bank || bank->length < 1) continue;
            std::vector<fledge::BankSpan> drawn;
            for (auto& s : B.shores) if (s.side == side) drawn.push_back({s.from, s.to, 0});
            const fledge::BankAuto how{B.kind == Kind::River, B.kind == Kind::Sea, bank->openStart, bank->openEnd, B.id, side, T.defaultOf(ShoreKind::Embankment),
                                       T.defaultOf(ShoreKind::Cliff), T.defaultOf(ShoreKind::Beach), T.defaultOf(ShoreKind::Natural)};
            for (auto& s : fledge::autoShores(bank->pts, built, {w, h, T.cellMeters}, how, drawn))
                made.push_back({side, s.from, s.to, T.list[size_t(s.kind)].id, true});
        }
        B.shores.insert(B.shores.end(), made.begin(), made.end());
        std::sort(B.shores.begin(), B.shores.end(), [](const Segment& a, const Segment& b) { return a.side != b.side ? a.side < b.side : a.from < b.from; });
    }
}

std::vector<uint8_t> cliffCells(const Network& n, const Geometry& g, const ShoreTypes& T, int w, int h) {
    std::vector<uint8_t> out(size_t(w) * size_t(h), 0);
    for (auto& bank : g.banks) {
        const Body& B = n.bodies[size_t(bank.body)];
        for (auto& seg : B.shores) {
            const int ti = seg.side == bank.side ? T.find(seg.type) : -1;
            if (ti < 0 || T.list[size_t(ti)].kind != ShoreKind::Cliff) continue;
            fledge::cellsUnderCliff(bank.pts, sizes(T.list[size_t(ti)]), B.id, bank.side, seg.from, seg.to, {w, h, T.cellMeters}, out);
        }
    }
    return out;
}

} // namespace nemi::game::water
