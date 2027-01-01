// Maps from a seed: engine/fledge/map_maker.fdg makes them. This file hands it the types of the rules, and answers from the engine how far bases are
// from each other: on a grid of the cells of a flat map, or in a match that starts on a new world.
#include "MapGen.h"
#include "GenNoise.h"
#include "GenSeed.h"
#include "engine/core/Hash.h"
#include "engine/fledge/RulesDoc.h"
#include "engine/game/GameCore.h"
#include "engine/nav/MapGrid.h"
#include "engine/sim/Simulation.h"

namespace nemi::gen {

namespace {
using fledge::detail::given;
using fledge::detail::GivenTexts;
using fledge::detail::items;
using fledge::detail::ThreadMemory;

// What a maker of maps gives, or the error. Numbers that cannot be read are thrown, as Json does it.
template <class Call> bool called(std::string& out, std::string* err, Call&& call) {
    fl_str made{};
    if (!call(&made)) {
        out = fledge::detail::text(made);
        return true;
    }
    const std::string wrong = nemi_fdg_error();
    if (wrong.starts_with("number '") || wrong.starts_with("integer '") || wrong.find("keep one of them") != std::string::npos) throw JsonError(wrong);
    if (err) *err = wrong;
    return false;
}

// Questions of map_build.fdg.
enum Ask : int32_t { Grid, Cell, Corner, Ready, Block, Way };

struct Host {
    const game::Rules& rules;
    const Json& rulesJson;
    game::MapGrid grid;
    std::unique_ptr<Simulation> match;
    std::vector<Vec3> starts;
    std::string wrong;

    static int64_t way(game::MapGrid& g, int ax, int ay, int bx, int by, bool flat) {
        g.nearestPassable(ax, ay, game::kLayerGround, 8);
        g.nearestPassable(bx, by, game::kLayerGround, 8);
        const Vec3 from = g.cellCenter(ax, ay);
        std::vector<Vec3> path;
        if (!g.findPath(from, g.cellCenter(bx, by), game::kLayerGround, path, g.w * g.h * 2)) return -1;
        if (!path.empty() && g.cellOf(path.back()) != g.index(bx, by)) return -1;
        int64_t length = 0;
        Vec3 last = from;
        for (const Vec3& p : path) {
            length += q16(flat ? (p - last).xz().length() : (p - last).length());
            last = p;
        }
        return length;
    }

    int64_t ask(int32_t what, int64_t a, int64_t b, int64_t c, int64_t d) {
        const auto i = size_t(a);
        switch (what) {
            case Grid:
                match.reset();
                grid = {};
                grid.init(int(a), int(b));
                if (rules.terrain.model == game::TerrainModel::Heightfield) grid.corner.resize(size_t(a + 1) * size_t(b + 1));
                return 0;
            case Cell: {
                const int dug = rules.findDiggable(char(b));
                grid.flags[i] = dug >= 0 ? 0 : game::cellFlagsFromChar(char(b));
                if (dug >= 0) grid.dig[i] = uint8_t(dug + 1);
                grid.level[i] = int8_t(c);
                return 0;
            }
            case Corner: grid.corner[i] = int16_t(b); return 0;
            case Ready: {
                if (rules.terrain.model != game::TerrainModel::Heightfield) return 0;
                const game::TerrainRules& t = rules.terrain;
                grid.slopeLimit[0] = game::MapGrid::slopeUnits(t.maxSlopeGround);
                grid.sandLimit = game::MapGrid::slopeUnits(t.maxSlopeSand < Real{} ? t.maxSlopeGround : t.maxSlopeSand);
                grid.buildLimit = game::MapGrid::slopeUnits(t.buildSlope);
                for (size_t k = 0; k < t.slopeClasses.size() && k < 15; ++k) grid.slopeLimit[k + 1] = game::MapGrid::slopeUnits(t.slopeClasses[k]);
                grid.enableHeightfield(rules.levelHeight);
                return 0;
            }
            case Block: grid.block(int(a), int(b), int(c), int(d), 1); return 0;
            case Way: {
                if (!match) return way(grid, int(a), int(b), int(c), int(d), true);
                game::MapGrid& g = match->module().getIf<game::GameCore>()->state(*match).grid;
                const int from = g.cellOf(starts[i]), to = g.cellOf(starts[size_t(b)]);
                return way(g, from % g.w, from / g.w, to % g.w, to / g.w, false);
            }
        }
        return 0;
    }

    // Starts a match on a new world.
    fl_str start(const std::string& text) {
        wrong.clear();
        try {
            const Json map = Json::parse(text);
            match = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
            match->setup(rulesJson, map);
            const game::Surface* ground = match->module().getIf<game::GameCore>()->surface(*match);
            starts.clear();
            for (const Json& p : map["players"].items()) {
                const Json& at = p["start"];
                const int body = ground->findBody(at.getStr("body"));
                starts.push_back(game::Surface::anchor(body) + ground->facePoint(body, int(at.getInt("face")), at.getFx("x"), at.getFx("y")));
            }
        } catch (const std::exception& e) { wrong = *e.what() ? e.what() : "error"; }
        return given(wrong);
    }
};

// The rules as the makers of maps see them.
struct Facts {
    ::MapFacts all{};
    std::vector<::MapThing> things;
    GivenTexts names, resources, tags;
    std::vector<uint8_t> fields, letters;

    explicit Facts(const game::Rules& r) : tags(r.tagNames) {
        for (const auto& d : r.diggables) {
            letters.push_back(uint8_t(d.ch));
            int32_t& letter = d.yields.empty() ? all.plain : d.infinite && !all.gem ? all.gem : all.gold;
            if (!letter) letter = d.ch;
        }
        for (const auto& x : r.resources) {
            resources.list.push_back(given(x.id));
            fields.push_back(x.field);
        }
        const game::TerrainRules& t = r.terrain;
        all.walk = q16(t.maxSlopeGround);
        all.build = q16(t.buildSlope);
        all.walk_units = game::MapGrid::slopeUnits(t.maxSlopeGround);
        all.build_units = game::MapGrid::slopeUnits(t.buildSlope);
        all.levels = t.model == game::TerrainModel::Levels;
        all.smooth = t.model == game::TerrainModel::Heightfield;
        all.kits = std::any_of(r.factions.begin(), r.factions.end(), [](const auto& f) { return !f.start.empty(); });
        all.exact = std::is_same_v<Real, Fixed>;
        for (const game::UnitType& u : r.types) {
            names.list.push_back(given(u.id));
            ::MapThing x{.tags = int64_t(u.tags), .amount = q16(u.resourceAmount), .wide = u.footprintW, .high = u.footprintH, .resource = u.resourceNode,
                         .field = u.fieldSpawnRes, .garrison = u.garrisonMax, .worker = -1, .building = u.structure, .key = u.key, .below = false,
                         .wanders = u.wanders, .yard = u.garrisonMax > 0 || u.portalInterval > Real{} || u.claimedByTerritory,
                         .neutral = u.captureTime > Real{} || u.garrisonMax > 0 || u.capturable || u.claimedByTerritory || u.portalInterval > Real{},
                         .rock = u.terrainReq == game::TerrainReq::Rock, .orbit = (u.layer & game::kLayerOrbit) != 0};
            for (uint16_t p : u.produces)
                if (x.worker < 0 && r.types[p].worker && !r.types[p].structure) x.worker = p;
            things.push_back(x);
        }
        for (const game::UnitType& u : r.types)
            if (u.placeOn < things.size()) things[u.placeOn].below = true;
    }
};

// Calls a maker; `more` are the arguments behind those that all have.
template <class Fn, class... More> bool make(Fn&& fn, const fledge::RulesDoc& doc, const game::Rules& rules, const Json& rulesJson, std::string& out, std::string* err,
                                             const More&... more) {
    Host host{rules, rulesJson, {}, {}, {}, {}};
    Facts facts(rules);
    fl_fn_int_long_long_long_long__long ask{};
    ask.ctx = &host;
    ask.fn = [](void* user, int32_t what, int64_t a, int64_t b, int64_t c, int64_t d) { return static_cast<Host*>(user)->ask(what, a, b, c, d); };
    fl_fn_str__str start{};
    start.ctx = &host;
    start.fn = [](void* user, fl_str map) { return static_cast<Host*>(user)->start(fledge::detail::text(map)); };
    return called(out, err, [&](fl_str* made) {
        return fn(doc.texts(), doc.spots(), doc.hears(), doc.tell(), facts.all, items(std::span(facts.things)), facts.names, facts.resources, items(std::span(facts.fields)),
                  facts.tags, items(std::span(facts.letters)), ask, start, more..., made);
    });
}
} // namespace

Json presetList(const Json& rulesJson) {
    const ThreadMemory memory;
    const fledge::RulesDoc doc(rulesJson);
    return Json::parse(fledge::detail::text(nemi_fdg_map_presets(doc.texts(), doc.spots())));
}

bool presetParams(const std::string& id, const Json& rulesJson, Json& out, std::string* err) {
    const ThreadMemory memory;
    const fledge::RulesDoc doc(rulesJson);
    std::string text;
    if (!called(text, err, [&](fl_str* made) { return nemi_fdg_map_preset(doc.texts(), doc.spots(), given(id), made); })) return false;
    out = Json::parse(text);
    return true;
}

bool parseRequest(const Json& block, uint64_t matchSeed, int defaultPlayers, GenRequest& r, std::string* err) {
    const ThreadMemory memory;
    const fledge::RulesDoc doc(block);
    int64_t numbers[2]{};
    fl_arr_str words{};
    if (nemi_fdg_map_request(doc.texts(), doc.spots(), matchSeed, defaultPlayers, items(std::span(numbers)), &words)) {
        std::string none;
        return called(none, err, [](fl_str*) { return 1; });
    }
    r.preset = fledge::detail::text(words.ptr[0]);
    r.symmetry = fledge::detail::text(words.ptr[1]);
    r.seed = uint64_t(numbers[0]);
    r.players = int(numbers[1]);
    r.params = block["params"].isObject() ? block["params"] : Json::object();
    return true;
}

uint64_t mapHash(const Json& map) {
    Hasher h;
    const std::string s = map.dump(-1);
    h.bytes(s.data(), s.size());
    return h.value();
}

bool generateMap(const GenRequest& q, const game::Rules& rules, const Json& rulesJson, Json& map, std::string* err, const Json* visual) {
    const ThreadMemory memory;
    const Json none;
    const fledge::RulesDoc doc({&rulesJson, &map, &q.params, visual ? visual : &none});
    std::string text;
    if (!make(fledge::detail::pick<Real>(nemi_fdg_map_generate, nemi_fdg_map_generate_float), doc, rules, rulesJson, text, err, given(q.preset), given(q.symmetry), q.seed, q.players))
        return false;
    map = Json::parse(text);
    return true;
}

bool applyGenerate(Json& map, const game::Rules& rules, const Json& rulesJson, uint64_t matchSeed, int players, std::string* err) {
    bool wanted = map["generate"].isObject();
    for (const Json& b : map["world"]["bodies"].items()) wanted = wanted || b["generate"].isObject();
    if (!wanted) return true;
    const ThreadMemory memory;
    const fledge::RulesDoc doc({&rulesJson, &map});
    std::string text;
    if (!make(fledge::detail::pick<Real>(nemi_fdg_map_apply, nemi_fdg_map_apply_float), doc, rules, rulesJson, text, err, matchSeed, players)) return false;
    if (!text.empty()) map = Json::parse(text);
    return true;
}

bool prepareGenerate(Json& map, const std::function<bool(const std::string&, std::string&)>& read, std::string* err) {
    if (!map["generate"].isObject()) return true;
    const ThreadMemory memory;
    const fledge::RulesDoc doc(map);
    struct Files {
        const std::function<bool(const std::string&, std::string&)>& read;
        std::string text;
    } files{read, {}};
    fl_fn_str__str file{};
    file.ctx = &files;
    file.fn = [](void* user, fl_str name) {
        Files& all = *static_cast<Files*>(user);
        std::string got;
        all.text = all.read(fledge::detail::text(name), got) ? " " + got : "";
        return given(all.text);
    };
    std::string text;
    if (!called(text, err, [&](fl_str* made) { return nemi_fdg_map_prepared(doc.texts(), doc.spots(), file, made); })) return false;
    if (!text.empty()) map = Json::parse(text);
    return true;
}

} // namespace nemi::gen
