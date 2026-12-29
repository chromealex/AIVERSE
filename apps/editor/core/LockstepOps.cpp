// What the operations of apps/editor/fledge/net_ops.fdg ask: the multiplayer mode of a game.json, replays and desyncs (docs/lockstep.md).
// Files stay inside the project.
#include "LockstepOps.h"
#include <algorithm>
#include <filesystem>
#include "ReplayProject.h"
#include "engine/data/JsonCompose.h"
#include "engine/game/GameCore.h"
#include "engine/net/lockstep/Desync.h"
#include "engine/net/lockstep/ProjectMultiplayer.h"
#include "engine/net/LockstepMode.h"
#include "engine/sim/Simulation.h"

namespace nemi::editor {

namespace fs = std::filesystem;

// Shared with the time-travel ops (ReplayProject.h).
fs::path inProject(const Workspace& ws, const std::string& relative) {
    if (ws.project.dir.empty()) throw std::runtime_error("open a project first");
    const fs::path given(relative);   // rooted ("/x", "\\x") or drive-qualified ("C:x") paths are not project-relative on any OS
    if (relative.empty() || given.is_absolute() || given.has_root_name() || given.has_root_directory() || relative[0] == '/' || relative[0] == '\\') throw std::runtime_error("expected a project-relative path");
    const auto root = fs::weakly_canonical(ws.project.dir), target = fs::weakly_canonical(root / relative);
    const auto rel = target.lexically_relative(root);
    if (rel.empty() || *rel.begin() == "..") throw std::runtime_error("path escapes the project");
    return target;
}

// Replays name rules / map relative to the project (or absolute paths inside it). Only the game module is built here.
std::unique_ptr<Simulation> replaySim(const Workspace& ws, const Replay& rep) {
    if (rep.module != "game") throw std::runtime_error("replays of module '" + rep.module + "' are verified by their own host (nemi_headless)");
    auto resolve = [&](const std::string& p) {
        const fs::path path(p);
        return path.is_absolute() ? inProject(ws, fs::weakly_canonical(path).lexically_relative(fs::weakly_canonical(ws.project.dir)).string())
                                  : inProject(ws, p);
    };
    const auto rules = resolve(rep.rulesPath), map = resolve(rep.mapPath);
    if (hashGameData(rules.string(), map.string()) != rep.dataHash) throw std::runtime_error("the project's rules or map changed since the replay was recorded");
    SimConfig cfg; cfg.seed = rep.seed; cfg.tickRate = rep.tickRate; cfg.inputDelayTicks = rep.inputDelay;
    auto sim = std::make_unique<Simulation>(cfg, std::make_unique<game::GameCore>());
    sim->setup(readComposedJson(rules.string(), fileReader()), Json::parseFile(map.string()));
    return sim;
}

namespace {
using namespace nemi::net::lockstep;

// How a game.json with these parts plays together.
Json projectState(const Json& manifest) {
    const auto mp = checkProjectMultiplayer(manifest);
    Json j = Json::object();
    j.set("ok", Json::fromBool(mp.ok()));
    if (!mp.ok()) j.set("error", Json::string(mp.error));
    j.set("mode", Json::string(multiplayerModeName(mp.mode)));
    j.set("numericMode", Json::string(numericModeName(mp.numericMode)));
    j.set("numericModeSet", Json::fromBool(mp.numericModeSet));
    j.set("buildNumericMode", Json::string(numericModeName(kNumericMode)));
    j.set("lockstepInThisBuild", Json::fromBool(net::lockstepSupported()));
    return j;
}

Json sectionsJson(const DesyncDiff& d, size_t limit) {
    Json list = Json::array();
    for (size_t i = 0; i < d.sections.size() && i < limit; ++i) {
        const auto& s = d.sections[i];
        Json e = Json::object();
        e.set("kind", Json::string(s.kind == SectionDiff::Kind::Changed ? "changed" : s.kind == SectionDiff::Kind::OnlyA ? "onlyA" : "onlyB"));
        e.set("section", Json::string(s.name));
        if (s.id) e.set("id", Json::number(int64_t(s.id)));
        list.push(std::move(e));
    }
    return list;
}

Replay replayAt(const Workspace& ws, const std::string& path) {
    Replay rep;
    std::string error;
    if (!rep.load(inProject(ws, path).string(), &error)) throw std::runtime_error(error);
    return rep;
}

// Plays a replay again and compares every checksum in it.
Json verify(const Workspace& ws, const std::string& path) {
    const Replay rep = replayAt(ws, path);
    std::string error;
    if (!rep.playableHere(&error)) throw std::runtime_error(error);
    auto sim = replaySim(ws, rep);
    for (auto& c : rep.commands) sim->inject(c);
    size_t checked = 0;
    int64_t mismatch = -1;
    while (sim->tick() < rep.endTick && mismatch < 0) {
        sim->step();
        if (checked < rep.checksums.size() && rep.checksums[checked].first == sim->tick()) {
            if (sim->checksum() != rep.checksums[checked].second) mismatch = sim->tick();
            ++checked;
        }
    }
    Json r = Json::object();
    r.set("ok", Json::fromBool(mismatch < 0 && sim->checksum() == rep.finalChecksum));
    r.set("ticks", Json::number(int64_t(sim->tick())));
    r.set("endTick", Json::number(int64_t(rep.endTick)));
    r.set("commands", Json::number(int64_t(rep.commands.size())));
    r.set("checkpoints", Json::number(int64_t(checked)));
    r.set("numericMode", Json::string(numericModeName(rep.numericMode)));
    if (mismatch >= 0) r.set("firstMismatchTick", Json::number(mismatch));
    return r;
}

Json writeReport(const Workspace& ws, const Json& p) {
    const Replay rep = replayAt(ws, p.getStr("replay"));
    const auto out = inProject(ws, p.getStr("out"));
    const uint32_t tick = uint32_t(std::clamp<int64_t>(p.getInt("tick", int64_t(rep.endTick)), 0, int64_t(rep.endTick)));
    DesyncReport report;
    std::string error;
    if (!captureDesyncFromReplay(rep, tick, [&ws](const Replay& r) { return replaySim(ws, r); }, report, int(p.getInt("detail")), p.getBool("withState"), &error))
        throw std::runtime_error(error);
    report.label = p.getStr("label");
    fs::create_directories(out.parent_path());
    if (!report.save(out.string())) throw std::runtime_error("cannot write the report");
    Json r = Json::object();
    r.set("ok", Json::fromBool(true));
    r.set("tick", Json::number(int64_t(report.tick)));
    r.set("checksum", Json::string(std::to_string(report.checksum)));
    r.set("sections", Json::number(int64_t(report.sections.entries.size())));
    return r;
}

Json compare(const Workspace& ws, const Json& p) {
    DesyncReport a, b;
    std::string error;
    if (!a.load(inProject(ws, p.getStr("a")).string(), &error) || !b.load(inProject(ws, p.getStr("b")).string(), &error)) throw std::runtime_error(error);
    const auto d = diffDesync(a, b);
    Json r = Json::object();
    r.set("comparable", Json::fromBool(d.comparable));
    if (!d.comparable) r.set("problem", Json::string(d.problem));
    r.set("checksumsDiffer", Json::fromBool(d.checksumsDiffer));
    r.set("differingSections", Json::number(int64_t(d.sections.size())));
    r.set("sections", sectionsJson(d, size_t(p.getInt("limit"))));
    r.set("labelA", Json::string(a.label));
    r.set("labelB", Json::string(b.label));
    r.set("tick", Json::number(int64_t(a.tick)));
    return r;
}

} // namespace

std::optional<Json> netAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "net.state") return projectState(with);
    if (what == "net.verify") return verify(ws, with.str());
    if (what == "net.report") return writeReport(ws, with);
    if (what == "net.compare") return compare(ws, with);
    return std::nullopt;
}

} // namespace nemi::editor
