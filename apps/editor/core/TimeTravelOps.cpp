#include "TimeTravelOps.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <map>
#include "ReplayProject.h"
#include "Workspace.h"
#include "engine/net/lockstep/TimeTravel.h"
#include "engine/sim/Simulation.h"

namespace nemi::editor {

namespace {
namespace fs = std::filesystem;
using namespace nemi::net::lockstep;

// One debugger per workspace: replay A (the one being inspected) and optionally replay B (the one compared with).
struct Debugger {
    std::string project;
    std::string pathA, pathB;
    ReplaySession a, b;
};

Debugger& debuggerOf(const Workspace& ws) {
    static std::map<const Workspace*, Debugger> all;
    auto& d = all[&ws];
    if (d.project != ws.project.dir) { d.a.close(); d.b.close(); d.pathA.clear(); d.pathB.clear(); d.project = ws.project.dir; }
    return d;
}

Replay loadReplay(const Workspace& ws, const std::string& path) {
    Replay rep; std::string err;
    if (!rep.load(inProject(ws, path).string(), &err)) throw std::runtime_error(err);
    return rep;
}

void openSession(const Workspace& ws, ReplaySession& s, const std::string& path, uint32_t keyInterval) {
    const Replay rep = loadReplay(ws, path);
    std::string err;
    if (!s.open(rep, [&ws](const Replay& r) { return replaySim(ws, r); }, &err, keyInterval, 64)) throw std::runtime_error(err);
}

ReplaySession& sessionA(Debugger& d) {
    if (!d.a.isOpen()) throw std::runtime_error("open a replay first (timetravel_open)");
    return d.a;
}

Json hex(uint64_t v) { char b[24]; std::snprintf(b, sizeof b, "%016llx", static_cast<unsigned long long>(v)); return Json::string(b); }

Json valueJson(const HashSections::Value& v, const std::vector<std::string>& labels) {
    Json j = Json::object();
    if (v.label && v.label < labels.size()) j.set("component", Json::string(labels[v.label]));
    j.set("kind", Json::string(std::string(1, v.kind)));
    j.set("value", Json::string(formatHashValue(v)));
    return j;
}

Json whole(uint64_t n) { return Json::number(int64_t(n)); }

Json sessionJson(ReplaySession& s, const std::string& path) {
    if (!s.isOpen()) return {};
    Json out = Json::object();
    out.set("replay", Json::string(path));
    out.set("tick", whole(s.tick()));
    out.set("endTick", whole(s.endTick()));
    out.set("tickRate", whole(s.replay().tickRate));
    out.set("checksum", hex(s.checksum()));
    if (const auto recorded = s.recordedChecksum()) out.set("recordedChecksum", hex(*recorded));
    out.set("keyframes", whole(s.keyframes()));
    out.set("commandsHere", whole(s.commandsIn(s.tick(), s.tick()).size()));
    out.set("numericMode", Json::string(numericModeName(s.replay().numericMode)));
    return out;
}

// Both replays; "line": the ticks of the recorded checksums and of all commands.
Json status(Debugger& d, bool withLine = false) {
    Json out = Json::object();
    out.set("a", sessionJson(d.a, d.pathA));
    out.set("b", sessionJson(d.b, d.pathB));
    if (!withLine || !d.a.isOpen()) return out;
    Json line = Json::object(), checks = Json::array(), commands = Json::array();
    for (const auto& [tick, sum] : d.a.replay().checksums) checks.push(whole(tick));
    for (const auto& command : d.a.replay().commands) commands.push(whole(command.tick));
    line.set("checks", checks);
    line.set("commands", commands);
    out.set("line", line);
    return out;
}

Json sectionJson(const SectionDiff& s) {
    using Kind = SectionDiff::Kind;
    Json out = Json::object();
    out.set("kind", Json::string(s.kind == Kind::Changed ? "changed" : s.kind == Kind::OnlyA ? "onlyA" : "onlyB"));
    out.set("section", Json::string(s.name));
    if (s.id) out.set("id", whole(s.id));
    if (!s.hasValue) return out;
    if (!s.label.empty()) out.set("component", Json::string(s.label));
    out.set("valueIndex", whole(s.valueIndex));
    out.set("valueA", Json::string(s.valueIndex < s.valuesA ? formatHashValue(s.valueA) : "(none)"));
    out.set("valueB", Json::string(s.valueIndex < s.valuesB ? formatHashValue(s.valueB) : "(none)"));
    return out;
}

Json partingJson(const Divergence& v) {
    Json out = Json::object();
    out.set("comparable", Json::fromBool(v.comparable));
    if (!v.comparable) {
        out.set("problem", Json::string(v.problem));
        return out;
    }
    out.set("diverged", Json::fromBool(v.diverged));
    out.set("tick", whole(v.tick));
    out.set("lastEqualTick", whole(v.lastEqualTick));
    out.set("comparedTicks", whole(v.comparedTicks));
    if (v.diverged) {
        out.set("checksumA", hex(v.checksumA));
        out.set("checksumB", hex(v.checksumB));
    }
    if (!v.hasDiff) return out;
    Json sections = Json::array();
    for (const auto& s : v.diff.sections) sections.push(sectionJson(s));
    out.set("sections", sections);
    out.set("summary", Json::string(formatDesyncDiff(v.diff, 12)));
    return out;
}

uint32_t tickOf(const Json& with, const char* key) { return uint32_t(with.getInt(key)); }

Json open(const Workspace& ws, Debugger& d, const Json& with) {
    const std::string first = with.getStr("replay"), second = with.getStr("compare");
    const uint32_t every = tickOf(with, "every");
    d.b.close();
    d.pathB.clear();
    openSession(ws, d.a, first, every);
    d.pathA = first;
    if (!second.empty()) {
        openSession(ws, d.b, second, every);
        d.pathB = second;
    }
    return status(d, true);
}

Json seek(Debugger& d, const Json& with) {
    auto& a = sessionA(d);
    if (with.has("tick")) a.seek(tickOf(with, "tick"));
    else a.step(with.getInt("delta"));
    if (d.b.isOpen()) d.b.seek(a.tick());
    return status(d);
}

Json close(Debugger& d) {
    d.a.close();
    d.b.close();
    d.pathA.clear();
    d.pathB.clear();
    return status(d);
}

// The sections of the checksum of a state with their values; a state has very many, so they are chosen here.
Json state(Debugger& d, const Json& with) {
    sessionA(d);
    auto& s = with.getBool("other") ? d.b : d.a;
    if (!s.isOpen()) throw std::runtime_error("no compared replay is open");
    const auto report = s.capture(int(with.getInt("detail")), true);
    const std::string filter = with.getStr("filter");
    const auto offset = size_t(with.getInt("offset")), limit = size_t(with.getInt("limit")), values = size_t(with.getInt("values"));
    Json list = Json::array();
    size_t matched = 0;
    for (const auto& e : report.sections.entries) {
        const auto has = [&filter](const std::string& text) { return text.find(filter) != std::string::npos; };
        if (!has(e.name) && (e.id == 0 || !has(std::to_string(e.id)))) continue;
        if (matched++ < offset || list.size() >= limit) continue;
        Json one = Json::object(), some = Json::array();
        one.set("section", Json::string(e.name));
        if (e.id || e.level >= 2) one.set("id", whole(e.id));
        one.set("hash", hex(e.hash));
        one.set("valueCount", whole(e.values.size()));
        for (size_t i = 0; i < std::min(e.values.size(), values); ++i) some.push(valueJson(e.values[i], report.sections.labels));
        one.set("values", some);
        list.push(std::move(one));
    }
    Json out = Json::object();
    out.set("tick", whole(report.tick));
    out.set("checksum", hex(report.checksum));
    out.set("total", whole(matched));
    out.set("offset", whole(offset));
    out.set("sections", list);
    return out;
}

Json commands(ReplaySession& a, const Json& with) {
    const uint32_t from = with.has("from") ? tickOf(with, "from") : a.tick();
    const uint32_t to = with.has("to") ? tickOf(with, "to") : with.has("from") ? from : a.tick();
    const auto all = a.commandsIn(from, to);
    Json list = Json::array();
    for (size_t i = 0; i < std::min(all.size(), size_t(with.getInt("limit"))); ++i) {
        const auto& c = all[i];
        Json one = Json::object();
        one.set("tick", whole(c.tick));
        one.set("player", whole(c.player));
        one.set("type", whole(c.type));
        one.set("seq", whole(c.seq));
        one.set("units", whole(c.units.size()));
        if (c.target != kNullEntity) one.set("target", whole(c.target.packed()));
        if (c.param) one.set("param", Json::number(c.param));
        if (!c.args.empty()) one.set("args", whole(c.args.size()));
        list.push(std::move(one));
    }
    Json out = Json::object();
    out.set("from", whole(from));
    out.set("to", whole(to));
    out.set("total", whole(all.size()));
    out.set("commands", list);
    return out;
}

Json findParting(Debugger& d, const Json& with) {
    auto& a = sessionA(d);
    if (!d.b.isOpen()) throw std::runtime_error("open a second replay with timetravel_open 'compare' first");
    const auto found = findFirstDivergence(a, d.b, tickOf(with, "from"), tickOf(with, "to"), tickOf(with, "stride"), int(with.getInt("detail")));
    Json out = status(d);
    out.set("found", partingJson(found));
    return out;
}

template <typename File> void save(const Workspace& ws, const File& file, const std::string& to, const char* failure) {
    const auto path = inProject(ws, to);
    fs::create_directories(path.parent_path());
    if (!file.save(path.string())) throw std::runtime_error(failure);
}

Json writeTrace(const Workspace& ws, Debugger& d, const Json& with) {
    auto& a = sessionA(d);
    (void)inProject(ws, with.getStr("out")); // before the long work
    auto trace = traceReplay(a, tickOf(with, "from"), tickOf(with, "to"));
    trace.label = with.getStr("label", d.pathA);
    save(ws, trace, with.getStr("out"), "cannot write the trace");
    Json out = status(d);
    out.set("start", whole(trace.startTick));
    out.set("ticks", whole(trace.checksums.size()));
    return out;
}

Json compareWithTrace(const Workspace& ws, Debugger& d, const Json& with) {
    auto& a = sessionA(d);
    ChecksumTrace trace;
    std::string error;
    if (!trace.load(inProject(ws, with.getStr("trace")).string(), &error)) throw std::runtime_error(error);
    const auto found = compareTrace(a, trace);
    const std::string to = with.getStr("report");
    const bool reports = found.diverged && !to.empty();
    if (reports) {
        auto report = a.capture(2, true);
        report.label = d.pathA;
        save(ws, report, to, "cannot write the report");
    }
    Json out = status(d);
    out.set("found", partingJson(found));
    out.set("traceLabel", Json::string(trace.label));
    out.set("traceBuild", Json::string(trace.buildId));
    if (reports) out.set("report", Json::string(to));
    return out;
}

Json checkRestores(const Workspace& ws, const Json& with) {
    const Replay replay = loadReplay(ws, with.getStr("replay"));
    const auto c = checkRestore(replay, [&ws](const Replay& r) { return replaySim(ws, r); }, with.getBool("saves") ? RestoreKind::Save : RestoreKind::Snapshot,
                                tickOf(with, "every"), tickOf(with, "window"), tickOf(with, "to"));
    Json out = Json::object();
    out.set("ok", Json::fromBool(c.ok));
    out.set("restores", whole(c.restores));
    if (!c.problem.empty()) out.set("problem", Json::string(c.problem));
    out.set("restoredAt", whole(c.restoredAt));
    out.set("checked", whole(c.divergence.comparedTicks));
    Json found = partingJson(c.divergence);
    found.set("diverged", Json::fromBool(c.divergence.diverged));
    out.set("found", found);
    return out;
}

} // namespace

std::optional<Json> timeAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("time.")) return {};
    const std::string name = what.substr(5);
    auto& d = debuggerOf(ws);
    if (name == "open") return open(ws, d, with);
    if (name == "status") return status(d, with.boolean());
    if (name == "seek") return seek(d, with);
    if (name == "close") return close(d);
    if (name == "state") return state(d, with);
    if (name == "commands") return commands(sessionA(d), with);
    if (name == "part") return findParting(d, with);
    if (name == "trace") return writeTrace(ws, d, with);
    if (name == "compare") return compareWithTrace(ws, d, with);
    if (name == "restore") return checkRestores(ws, with);
    return {};
}

} // namespace nemi::editor
