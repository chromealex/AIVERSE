// How sound travels through the open map, for audio_sound_paths and audio_sound_walls of apps/editor/fledge/sound_ops.fdg. The map is set up
// like in a match and asked with the same class the game uses (engine/view/game/GameAcoustics.h).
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

namespace nemi::editor {
namespace {
audio::SoundPoint point(const Json& j) { return {float(j[0].toDouble()), float(j[1].toDouble()), float(j[2].toDouble())}; }
Json list(const audio::SoundPoint& p) {
    Json a = Json::array();
    for (float v : p) a.push(exactNumber(v));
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
Json paths(Workspace& ws, const Json& with) {
    const auto l = load(ws, with["bank"], point(with["listener"]));
    Json r = Json::object();
    if (!l->walls) return r;
    const auto field = l->audio.soundField();
    Json paths = Json::array();
    for (const Json& s : with["sources"].items()) {
        const auto from = point(s);
        const auto path = field->path(from);
        Json o = Json::object(), way = Json::array();
        o.set("distance", exactNumber(path.distance));
        o.set("gain", exactNumber(path.gain));
        o.set("cutoff", exactNumber(path.cutoff));
        o.set("hidden", exactNumber(path.hidden));
        o.set("from", list(path.from));
        for (const auto& c : field->way(from)) way.push(list(c));
        o.set("way", std::move(way));
        paths.push(std::move(o));
    }
    const auto& room = field->room();
    const auto& space = l->walls->propagation()->space();
    r.set("paths", std::move(paths));
    r.set("seconds", exactNumber(room.seconds));
    r.set("enclosed", exactNumber(room.enclosed));
    r.set("size", exactNumber(room.size));
    r.set("cell", exactNumber(space.cell()));
    r.set("cells", Json::number(int64_t(space.cells())));
    return r;
}
Json solidSpace(Workspace& ws, const Json& bank) {
    const auto l = load(ws, bank, {0, 1, 0});
    if (!l->walls) throw std::runtime_error("propagation: expected an object");
    const auto& space = l->walls->propagation()->space();
    size_t solid = 0;
    const auto n = space.size();
    for (int z = 0; z < n[2]; ++z) for (int y = 1; y < n[1]; ++y) for (int x = 0; x < n[0]; ++x) solid += space.at(x, y, z) != 0;
    Json r = Json::object();
    r.set("solid", Json::number(int64_t(solid)));
    r.set("cell", exactNumber(space.cell()));
    return r;
}
} // namespace

std::optional<Json> soundSpaceAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "sound.paths") return paths(ws, with);
    if (what == "sound.space") return solidSpace(ws, with["bank"]);
    return {};
}

} // namespace nemi::editor
