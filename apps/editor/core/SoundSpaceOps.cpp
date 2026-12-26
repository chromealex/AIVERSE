// audio_sound_paths, audio_sound_walls: how sound travels through the open map (docs/sound-propagation.md). The map is set up like
// in a match and asked with the same class the game uses (engine/view/game/GameAcoustics.h).
#include "SimTools.h"
#include "SoundGenOps.h"
#include "engine/audio/Audio.h"
#include "engine/game/GameCore.h"
#include "engine/view/game/GameAcoustics.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <stdexcept>

namespace aiverse::editor {
namespace {
audio::SoundPoint point(const Json& j, const std::string& where) {
    audio::SoundPoint p{};
    if (!j.isArray() || j.size() != 3) throw std::runtime_error(where + ": expected [x, y, z] in metres, y up");
    for (size_t i = 0; i < 3; ++i) {
        if (!j[i].isNumber() || !std::isfinite(j[i].toDouble())) throw std::runtime_error(where + ": expected three numbers");
        p[i] = float(j[i].toDouble());
    }
    return p;
}
Json list(const audio::SoundPoint& p) {
    Json a = Json::array();
    for (float v : p) a.push(Json::number(double(v), 2));
    return a;
}
struct Loaded {
    audio::AudioEngine audio;
    std::unique_ptr<Simulation> sim;
    std::unique_ptr<game::GameAcoustics> walls;
};
std::unique_ptr<Loaded> load(Workspace& ws, const Json& bank, const audio::SoundPoint& ear) {
    auto l = std::make_unique<Loaded>();
    audio::AudioConfig cfg;
    cfg.openDevice = false;
    l->audio.init(cfg);
    const Json map = mapForSim(ws.map.toJson(), ws.project.dir);
    l->sim = std::make_unique<Simulation>(SimConfig{}, std::make_unique<game::GameCore>());
    l->sim->setup(ws.project.simRules(map), map);
    l->walls = game::GameAcoustics::make(bank, l->sim->module().getIf<game::GameCore>()->rules());
    if (!l->walls) return l;
    l->audio.setListener(audio::ListenerPose{{ear[0], ear[1], ear[2]}, {0, 0, 1}, {0, 1, 0}, 1});
    l->walls->attach(l->audio, *l->sim, std::filesystem::path(ws.map.path).stem().string());
    return l;
}
} // namespace

void registerSoundSpaceOps(Workspace& ws) {
    ws.registerOp({"audio_sound_paths",
        "How sounds of the open map reach a listener: for every source the length of the way around walls and through openings, "
        "how much quieter (dB, on top of the fall with distance) and duller (low-pass Hz, 0 = open) it gets, where it seems to come "
        "from and the corners of the way; plus the reverberation of the place where the listener stands. Uses 'propagation' of "
        "audio.json, or the block given here to try one without saving.",
        Json::parse(R"({"type":"object","properties":{
            "listener":{"type":"array","description":"[x, y, z] in metres, y up"},
            "sources":{"type":"array","description":"up to 64 points [x, y, z]"},
            "propagation":{"type":"object","description":"a block to try, see audio_sound_walls"}},"required":["listener","sources"],"additionalProperties":false})"),
        [&ws](const Json& p) {
            if (ws.project.dir.empty()) throw std::runtime_error("no game is open: call open_game first");
            const auto ear = point(p["listener"], "listener");
            if (!p["sources"].isArray() || p["sources"].size() == 0 || p["sources"].size() > 64) throw std::runtime_error("sources: 1 to 64 points");
            Json bank = readAudioBank(ws);
            if (p.has("propagation")) bank.set("propagation", p["propagation"]);
            const auto l = load(ws, bank, ear);
            if (!l->walls) throw std::runtime_error("audio.json has no \"propagation\": sounds travel in straight lines. Add it with audio_sound_walls or pass 'propagation' here");
            const auto field = l->audio.soundField();
            Json paths = Json::array();
            int hidden = 0, i = 0;
            for (const Json& s : p["sources"].items()) {
                const auto from = point(s, "sources[" + std::to_string(i++) + "]");
                const auto path = field->path(from);
                Json o = Json::object(), way = Json::array();
                o.set("source", list(from));
                o.set("metres", Json::number(double(path.distance), 2));
                o.set("decibels", Json::number(20 * std::log10(std::max(1e-6, double(path.gain))), 1));
                o.set("cutoff", Json::number(double(path.cutoff), 0));
                o.set("hidden", Json::number(double(path.hidden), 2));
                o.set("from", list(path.from));
                for (const auto& c : field->way(from)) way.push(list(c));
                o.set("way", way);
                hidden += path.hidden > 0;
                paths.push(std::move(o));
            }
            const auto& room = field->room();
            Json r = Json::object(), place = Json::object();
            place.set("seconds", Json::number(double(room.seconds), 2));
            place.set("enclosed", Json::number(double(room.enclosed), 2));
            place.set("size", Json::number(double(room.size), 1));
            char line[160];
            std::snprintf(line, sizeof line, "%d of %d sources hidden by walls; the place of the listener is %.0f %% closed and rings for %.1f s", hidden, i, double(room.enclosed) * 100, double(room.seconds));
            r.set("summary", Json::string(line));
            r.set("paths", paths);
            r.set("room", place);
            const auto& space = l->walls->propagation()->space();
            r.set("cell", Json::number(double(space.cell()), 3));
            r.set("cells", Json::number(int64_t(space.cells())));
            return r;
        }});
    ws.registerOp({"audio_sound_walls",
        "Set or remove 'propagation' of the open game's audio.json: which objects are walls for sound and what they are made of. "
        "With it sounds bend around corners, come through openings, get duller behind walls and ring in rooms; a wall that is "
        "destroyed opens the way at once. The block is checked against the rules and the open map before it is saved. Omit "
        "'propagation' to remove it.",
        Json::parse(R"({"type":"object","properties":{"propagation":{"type":"object","description":"{cell: metres (1), height: metres of air above the ground (6), reach: longest way in metres (60), ground: surface (earth), structures: surface of every structure, types: {type id: surface | false | {surface, height}}, maps: {map file name without extension: {boxes: [{at, size, yaw, surface}], openings: [{at, size, yaw}]}}}. Surfaces: docs/sound-propagation.md"}},"additionalProperties":false})"),
        [&ws](const Json& p) {
            if (ws.project.dir.empty()) throw std::runtime_error("no game is open: call open_game first");
            Json bank = readAudioBank(ws);
            const bool had = bank.has("propagation");
            Json r = Json::object();
            if (p.has("propagation")) {
                bank.set("propagation", p["propagation"]);
                const auto l = load(ws, bank, {0, 1, 0});
                const auto& space = l->walls->propagation()->space();
                size_t solid = 0;
                const auto n = space.size();
                for (int z = 0; z < n[2]; ++z) for (int y = 1; y < n[1]; ++y) for (int x = 0; x < n[0]; ++x) solid += space.at(x, y, z) != 0;
                r.set("solidCells", Json::number(int64_t(solid)));
                r.set("cell", Json::number(double(space.cell()), 3));
                r.set("summary", Json::string(solid ? "audio.json: sounds travel around " + std::to_string(solid) + " solid cells of this map"
                                                    : "audio.json: saved, but this map has no walls for sound yet; name 'structures' or 'types'"));
            } else {
                bank.erase("propagation");
                r.set("summary", Json::string(had ? "audio.json: sounds travel in straight lines again" : "audio.json had no 'propagation'"));
            }
            saveAudioBank(ws, bank, "Стены для звука");
            r.set("ok", Json::fromBool(true));
            return r;
        }});
}

} // namespace aiverse::editor
