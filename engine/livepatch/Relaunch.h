#pragma once
// LivePatch Stage 36 — mobile hot relaunch and preview parity (Android, iOS; also Web until Stage 37 decides).
//
// A mobile build never loads code. When a logic edit targets such a session the owner chooses per proposal:
//   "preview"  — check now: the data equivalent of the edit (a Stage 33 Logic target: rules tuning, native:<id>
//                config) is applied through the normal Session transaction. It is a preview only: the project patch
//                that is carried over is the C++ module, never the preview.
//   "relaunch" — rebuild and check from the same tick: the device writes a relaunch bundle (this file) at the
//                paused tick, uploads it through the bridge, the Stage 34 carry-over builds the commit with the C++
//                module, the build is redeployed and restores the bundle through the existing save-state load path,
//                paused at the same tick. The rebuilt build then runs the same number of ticks and compares them
//                with the preview trace recorded by the old build from the same snapshot (parity report).
//
// Bundle wire form: "LPRLN1\n", u32 little-endian header length, exact UTF-8 JSON header, then the host's save bytes
// (opaque here; GameClient stores a MatchFiles save slot). No code, paths or URLs are carried. A snapshot holding a
// desktop code swap (Stage 35 code:<id> differing from its base) is refused: the rebuilt build contains the code
// statically, so such a snapshot must first be swapped back to "static".
#include "engine/data/Json.h"
#include "engine/pack/Sha256.h"
#include "engine/sim/Simulation.h"
#include <cstdint>
#include <cstdio>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace aiverse::livepatch {

inline constexpr std::string_view kRelaunchMagic = "LPRLN1\n";
inline constexpr std::size_t kRelaunchMaxSave = 15u * 1024u * 1024u;
inline constexpr std::size_t kRelaunchMaxHeader = 512u * 1024u;
inline constexpr uint32_t kParityMaxTicks = 300;
inline constexpr std::size_t kParityMaxProbes = 32;

namespace relaunch_detail {
inline bool hex(std::string_view s, std::size_t n) {
    if (s.size() != n) return false;
    for (char c : s) if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
    return true;
}
inline std::string hex64(uint64_t v) { char b[17]; std::snprintf(b, sizeof b, "%016llx", (unsigned long long)v); return b; }
inline std::optional<uint64_t> parseHex64(const Json& j) {
    if (!j.isString() || !hex(j.str(), 16)) return std::nullopt;
    return uint64_t(std::stoull(j.str(), nullptr, 16));
}
inline bool probeName(std::string_view s) {
    if (s.empty() || s.size() > 96) return false;
    for (char c : s) if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
                           c == '_' || c == '.' || c == ':' || c == '/' || c == '-')) return false;
    return true;
}
inline bool exactKeys(const Json& j, std::initializer_list<std::string_view> keys) {
    if (!j.isObject() || j.members().size() != keys.size()) return false;
    for (auto k : keys) if (!j.has(std::string(k))) return false;
    return true;
}
inline std::optional<uint64_t> count(const Json& j, uint64_t max) {
    if (!j.isNumber()) return std::nullopt;
    const int64_t v = j.integer(-1);
    if (Json::number(v).dump(-1) != j.dump(-1)) return std::nullopt;
    if (v < 0 || uint64_t(v) > max) return std::nullopt;
    return uint64_t(v);
}
} // namespace relaunch_detail

// One watched value per tick ("touched fields"): a NativeState value, a component field, a resource count.
// An absent value (entity gone, key missing) reads as std::nullopt.
struct ParityProbe {
    std::string name;
    std::function<std::optional<int64_t>(Simulation&)> read;
};

// N ticks from one snapshot: the state hash without live data marks (Simulation::stateChecksum) and every probe.
struct ParityTrace {
    uint64_t tick = 0;                                         // snapshot tick (first recorded tick is tick + 1)
    std::string target, payloadSha256;                         // the preview's Logic target and payload hash ("" = none)
    std::vector<uint64_t> state;                               // state[i] after tick + i + 1
    std::vector<std::string> probes;
    std::vector<std::vector<std::optional<int64_t>>> values;   // values[i][p]
};

// Records `ticks` ticks from the current state, optionally after `prepare` (the preview: a Logic reload), then
// restores the exact pre-trace state with loadState (which also drops the preview's recorded reload, so the preview
// is never persisted) and verifies the checksum. The host must be paused, local and not in playback.
inline std::optional<ParityTrace> recordParityTrace(Simulation& sim, uint32_t ticks, const std::vector<ParityProbe>& probes,
                                                    const std::function<bool(Simulation&, std::string*)>& prepare,
                                                    std::string* err = nullptr) {
    auto fail = [&](const char* why) { if (err) *err = why; return std::optional<ParityTrace>{}; };
    if (ticks == 0 || ticks > kParityMaxTicks) return fail("parity tick count out of range");
    if (probes.size() > kParityMaxProbes) return fail("too many parity probes");
    for (std::size_t i = 0; i < probes.size(); ++i) {
        if (!relaunch_detail::probeName(probes[i].name) || !probes[i].read) return fail("invalid parity probe");
        for (std::size_t k = 0; k < i; ++k) if (probes[k].name == probes[i].name) return fail("duplicate parity probe");
    }
    ParityTrace trace;
    trace.tick = sim.tick();
    for (const auto& p : probes) trace.probes.push_back(p.name);
    SimSnapshot before;
    sim.saveState(before);
    const uint64_t c0 = sim.checksum();
    bool ok = true;
    try {
        if (prepare && !prepare(sim, err)) ok = false;
        for (uint32_t i = 0; ok && i < ticks; ++i) {
            sim.step();
            trace.state.push_back(sim.stateChecksum());
            std::vector<std::optional<int64_t>> row;
            for (const auto& p : probes) row.push_back(p.read(sim));
            trace.values.push_back(std::move(row));
        }
    } catch (const std::exception& e) {
        if (err) *err = e.what();
        ok = false;
    }
    sim.loadState(before);
    if (sim.checksum() != c0) return fail("parity trace did not restore the snapshot");
    if (!ok) { if (err && err->empty()) *err = "preview refused"; return std::nullopt; }
    return trace;
}

// The data equivalent of a Logic proposal as a parity `prepare` step.
inline std::function<bool(Simulation&, std::string*)> previewReload(std::string target, std::string payload) {
    return [target = std::move(target), payload = std::move(payload)](Simulation& sim, std::string* err) {
        return sim.applyLiveData(target, payload, err) == LiveEditResult::Ok;
    };
}

struct ParityDifference { std::string probe; uint64_t tick = 0; std::optional<int64_t> preview, build; };

struct ParityReport {
    bool comparable = false;               // same snapshot tick, tick count and probe list
    bool stateEqual = false;
    std::optional<uint64_t> firstStateDivergence;    // tick
    std::vector<ParityDifference> differences;       // first divergence of each differing probe
    std::vector<std::string> equalProbes;
    bool equal() const { return comparable && stateEqual && differences.empty(); }
    Json toJson() const {
        Json j = Json::object();
        j.set("comparable", Json::fromBool(comparable));
        j.set("equal", Json::fromBool(equal()));
        j.set("stateEqual", Json::fromBool(stateEqual));
        j.set("firstStateDivergence", firstStateDivergence ? Json::number(int64_t(*firstStateDivergence)) : Json());
        Json diffs = Json::array();
        for (const auto& d : differences) {
            Json o = Json::object();
            o.set("probe", Json::string(d.probe));
            o.set("tick", Json::number(int64_t(d.tick)));
            o.set("preview", d.preview ? Json::number(*d.preview) : Json());
            o.set("build", d.build ? Json::number(*d.build) : Json());
            diffs.push(std::move(o));
        }
        j.set("differences", std::move(diffs));
        Json same = Json::array();
        for (const auto& p : equalProbes) same.push(Json::string(p));
        j.set("equalProbes", std::move(same));
        return j;
    }
};

inline ParityReport compareParity(const ParityTrace& preview, const ParityTrace& build) {
    ParityReport r;
    r.comparable = preview.tick == build.tick && preview.probes == build.probes &&
                   preview.state.size() == build.state.size() && preview.values.size() == build.values.size() &&
                   preview.values.size() == preview.state.size();
    if (!r.comparable) return r;
    r.stateEqual = true;
    for (std::size_t i = 0; i < preview.state.size(); ++i)
        if (preview.state[i] != build.state[i]) { r.stateEqual = false; r.firstStateDivergence = preview.tick + i + 1; break; }
    for (std::size_t p = 0; p < preview.probes.size(); ++p) {
        bool same = true;
        for (std::size_t i = 0; same && i < preview.values.size(); ++i)
            if (preview.values[i][p] != build.values[i][p]) {
                same = false;
                r.differences.push_back({preview.probes[p], preview.tick + i + 1, preview.values[i][p], build.values[i][p]});
            }
        if (same) r.equalProbes.push_back(preview.probes[p]);
    }
    return r;
}

inline Json parityTraceJson(const ParityTrace& t) {
    Json j = Json::object();
    j.set("tick", Json::number(int64_t(t.tick)));
    j.set("target", Json::string(t.target));
    j.set("payloadSha256", Json::string(t.payloadSha256));
    Json state = Json::array();
    for (auto v : t.state) state.push(Json::string(relaunch_detail::hex64(v)));
    j.set("state", std::move(state));
    Json probes = Json::array();
    for (const auto& p : t.probes) probes.push(Json::string(p));
    j.set("probes", std::move(probes));
    Json values = Json::array();
    for (const auto& row : t.values) {
        Json r = Json::array();
        for (const auto& v : row) r.push(v ? Json::number(*v) : Json());
        values.push(std::move(r));
    }
    j.set("values", std::move(values));
    return j;
}

inline std::optional<ParityTrace> parseParityTrace(const Json& j) {
    using namespace relaunch_detail;
    if (!exactKeys(j, {"tick", "target", "payloadSha256", "state", "probes", "values"})) return std::nullopt;
    ParityTrace t;
    const auto tick = count(j["tick"], uint64_t(UINT32_MAX));
    if (!tick || !j["target"].isString() || !j["payloadSha256"].isString() || !j["state"].isArray() ||
        !j["probes"].isArray() || !j["values"].isArray()) return std::nullopt;
    t.tick = *tick; t.target = j["target"].str(); t.payloadSha256 = j["payloadSha256"].str();
    if (t.target.size() > 192 || !(t.payloadSha256.empty() || hex(t.payloadSha256, 64))) return std::nullopt;
    const auto& state = j["state"].items();
    if (state.empty() || state.size() > kParityMaxTicks || j["probes"].size() > kParityMaxProbes ||
        j["values"].size() != state.size()) return std::nullopt;
    for (const auto& s : state) { auto v = parseHex64(s); if (!v) return std::nullopt; t.state.push_back(*v); }
    for (const auto& p : j["probes"].items()) {
        if (!p.isString() || !probeName(p.str())) return std::nullopt;
        for (const auto& q : t.probes) if (q == p.str()) return std::nullopt;
        t.probes.push_back(p.str());
    }
    for (const auto& row : j["values"].items()) {
        if (!row.isArray() || row.size() != t.probes.size()) return std::nullopt;
        std::vector<std::optional<int64_t>> r;
        for (const auto& v : row.items()) {
            if (v.isNull()) { r.push_back(std::nullopt); continue; }
            if (!v.isNumber()) return std::nullopt;
            const int64_t n = v.integer();
            if (Json::number(n).dump(-1) != v.dump(-1)) return std::nullopt;   // plain integers only
            r.push_back(n);
        }
        t.values.push_back(std::move(r));
    }
    return t;
}

struct RelaunchBundle {
    std::string patchId, buildSha, projectHash;   // hex 32 / 40 / 64: the proposal and the build that wrote it
    uint64_t tick = 0, checksum = 0, stateChecksum = 0;
    std::string save;                             // host save bytes (Simulation::serialize inside)
    std::optional<ParityTrace> preview;           // preview trace from the same snapshot, if the old build ran one
};

// Refuses a snapshot that holds an active desktop code swap (code:<id> differing from its base).
inline bool relaunchSnapshotPortable(const Simulation& sim, std::string* err = nullptr) {
    for (const auto& owner : sim.liveDataOwners())
        if (owner.target.rfind("code:", 0) == 0 && sim.liveDataChanged(owner.target)) {
            if (err) *err = "snapshot holds a hot-swapped " + owner.target + "; swap it back to static first";
            return false;
        }
    return true;
}

inline std::optional<std::string> encodeRelaunch(const RelaunchBundle& b, std::string* err = nullptr) {
    using namespace relaunch_detail;
    auto fail = [&](const char* why) { if (err) *err = why; return std::optional<std::string>{}; };
    if (!hex(b.patchId, 32) || !hex(b.buildSha, 40) || !hex(b.projectHash, 64) || b.tick > UINT32_MAX)
        return fail("invalid relaunch identity");
    if (b.save.empty() || b.save.size() > kRelaunchMaxSave) return fail("relaunch save size out of range");
    if (b.preview && b.preview->tick != b.tick) return fail("preview trace is not from the bundle tick");
    const auto digest = pack::sha256(b.save.data(), b.save.size());
    Json h = Json::object();
    h.set("version", Json::number(int64_t(1)));
    h.set("patchId", Json::string(b.patchId));
    h.set("buildSha", Json::string(b.buildSha));
    h.set("projectHash", Json::string(b.projectHash));
    h.set("tick", Json::number(int64_t(b.tick)));
    h.set("checksum", Json::string(hex64(b.checksum)));
    h.set("stateChecksum", Json::string(hex64(b.stateChecksum)));
    h.set("saveBytes", Json::number(int64_t(b.save.size())));
    h.set("saveSha256", Json::string(pack::toHex(digest.data(), digest.size())));
    h.set("preview", b.preview ? parityTraceJson(*b.preview) : Json());
    const std::string header = h.dump(-1);
    if (header.size() > kRelaunchMaxHeader) return fail("relaunch header too large");
    std::string out(kRelaunchMagic);
    const uint32_t n = uint32_t(header.size());
    for (int i = 0; i < 4; ++i) out.push_back(char((n >> (8 * i)) & 0xff));
    out += header;
    out += b.save;
    return out;
}

inline std::optional<RelaunchBundle> decodeRelaunch(std::string_view bytes, std::string* err = nullptr) {
    using namespace relaunch_detail;
    auto fail = [&](const char* why) { if (err) *err = why; return std::optional<RelaunchBundle>{}; };
    if (bytes.size() < kRelaunchMagic.size() + 4 || bytes.substr(0, kRelaunchMagic.size()) != kRelaunchMagic)
        return fail("not a relaunch bundle");
    uint32_t n = 0;
    for (int i = 0; i < 4; ++i) n |= uint32_t(uint8_t(bytes[kRelaunchMagic.size() + i])) << (8 * i);
    const std::size_t at = kRelaunchMagic.size() + 4;
    if (n == 0 || n > kRelaunchMaxHeader || bytes.size() - at < n) return fail("invalid relaunch header size");
    Json h;
    try { h = Json::parse(std::string(bytes.substr(at, n))); } catch (...) { return fail("invalid relaunch header"); }
    if (!exactKeys(h, {"version", "patchId", "buildSha", "projectHash", "tick", "checksum", "stateChecksum",
                       "saveBytes", "saveSha256", "preview"}) || h["version"].integer(0) != 1)
        return fail("unsupported relaunch header");
    RelaunchBundle b;
    b.patchId = h["patchId"].str(); b.buildSha = h["buildSha"].str(); b.projectHash = h["projectHash"].str();
    const auto tick = count(h["tick"], uint64_t(UINT32_MAX));
    const auto size = count(h["saveBytes"], kRelaunchMaxSave);
    const auto c = parseHex64(h["checksum"]), s = parseHex64(h["stateChecksum"]);
    if (!hex(b.patchId, 32) || !hex(b.buildSha, 40) || !hex(b.projectHash, 64) || !tick || !size || !*size || !c || !s ||
        !h["saveSha256"].isString() || !hex(h["saveSha256"].str(), 64))
        return fail("invalid relaunch identity");
    if (bytes.size() - at - n != *size) return fail("relaunch save size mismatch");
    b.tick = *tick; b.checksum = *c; b.stateChecksum = *s;
    b.save = std::string(bytes.substr(at + n));
    const auto digest = pack::sha256(b.save.data(), b.save.size());
    if (pack::toHex(digest.data(), digest.size()) != h["saveSha256"].str()) return fail("relaunch save hash mismatch");
    if (!h["preview"].isNull()) {
        b.preview = parseParityTrace(h["preview"]);
        if (!b.preview || b.preview->tick != b.tick) return fail("invalid preview trace");
    }
    return b;
}

// After the rebuilt build restored the save: the same tick and the same state hash. The full checksum may differ
// only by live data marks of the old build (none for a portable snapshot without reloads).
inline bool relaunchRestored(Simulation& sim, const RelaunchBundle& b, std::string* err = nullptr) {
    if (sim.tick() != b.tick) { if (err) *err = "restored tick differs"; return false; }
    if (sim.stateChecksum() != b.stateChecksum) { if (err) *err = "restored state hash differs"; return false; }
    return true;
}

// Parity of the rebuilt build against the bundle's preview: records the same ticks and probes from the restored
// snapshot (no preview step; the C++ code is compiled in) and compares. Without a preview in the bundle the report
// is not comparable and only says so.
inline Json relaunchParity(Simulation& sim, const RelaunchBundle& b, const std::vector<ParityProbe>& probes,
                           std::string* err = nullptr) {
    Json j = Json::object();
    j.set("patchId", Json::string(b.patchId));
    j.set("tick", Json::number(int64_t(b.tick)));
    j.set("fromBuild", Json::string(b.buildSha));
    std::string why;
    const bool restored = relaunchRestored(sim, b, &why);
    j.set("restored", Json::fromBool(restored));
    if (!restored) { j.set("error", Json::string(why)); if (err) *err = why; return j; }
    if (!b.preview) { j.set("comparable", Json::fromBool(false)); j.set("error", Json::string("no preview trace")); return j; }
    std::vector<ParityProbe> ordered;
    for (const auto& name : b.preview->probes) {
        ParityProbe probe{name, nullptr};
        for (const auto& p : probes) if (p.name == name) probe.read = p.read;
        if (!probe.read) probe.read = [](Simulation&) { return std::optional<int64_t>{}; };   // reported as absent
        ordered.push_back(std::move(probe));
    }
    auto trace = recordParityTrace(sim, uint32_t(b.preview->state.size()), ordered, nullptr, &why);
    if (!trace) { j.set("comparable", Json::fromBool(false)); j.set("error", Json::string(why)); if (err) *err = why; return j; }
    const auto report = compareParity(*b.preview, *trace).toJson();
    for (const auto& [k, v] : report.members()) j.set(k, v);
    j.set("target", Json::string(b.preview->target));
    j.set("ticks", Json::number(int64_t(trace->state.size())));
    return j;
}

} // namespace aiverse::livepatch
