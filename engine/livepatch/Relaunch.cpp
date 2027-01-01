#include "Relaunch.h"

#include "engine/fledge/Call.h"

namespace nemi::livepatch {
namespace {
using namespace fledge::detail;

std::span<const uint8_t> bytesOf(std::string_view s) { return {reinterpret_cast<const uint8_t*>(s.data()), s.size()}; }

// A trace as relaunch.fdg takes it.
struct Rows {
    std::vector<int64_t> numbers;
    std::vector<std::string> texts;
    GivenTexts given;
    explicit Rows(const ParityTrace& t) {
        numbers = {int64_t(t.tick), int64_t(t.state.size())};
        numbers.insert(numbers.end(), t.state.begin(), t.state.end());
        for (const auto& row : t.values)
            for (const auto& v : row) { numbers.push_back(v.has_value()); numbers.push_back(v.value_or(0)); }
        texts = {t.target, t.payloadSha256};
        texts.insert(texts.end(), t.probes.begin(), t.probes.end());
        given = GivenTexts(texts);
    }
    Rows() = default;
};
Rows rowsOf(const std::optional<ParityTrace>& t) { return t ? Rows(*t) : Rows(); }

ParityTrace traceOf(std::span<const int64_t> n, std::vector<std::string> texts) {
    ParityTrace t;
    t.tick = uint64_t(n[0]);
    const size_t ticks = size_t(n[1]), many = texts.size() - 2;
    t.target = std::move(texts[0]); t.payloadSha256 = std::move(texts[1]);
    t.state.assign(n.begin() + 2, n.begin() + 2 + int64_t(ticks));
    t.probes.assign(std::make_move_iterator(texts.begin() + 2), std::make_move_iterator(texts.end()));
    const int64_t* at = n.data() + 2 + ticks;
    for (size_t i = 0; i < ticks; ++i) {
        auto& row = t.values.emplace_back(many);
        for (auto& v : row) { if (at[0]) v = at[1]; at += 2; }
    }
    return t;
}

bool refused(int32_t failed, std::string* err) {
    if (!failed) return false;
    const char* why = nemi_fdg_error();
    if (err) *err = why ? why : "relaunch: stopped";
    return true;
}
} // namespace

std::string wrongParityProbes(uint32_t ticks, const std::vector<std::string>& names) {
    const ThreadMemory memory;
    return text(nemi_fdg_relaunch_wrong(ticks, GivenTexts(names)));
}

std::optional<ParityTrace> recordParityTrace(Simulation& sim, uint32_t ticks, const std::vector<ParityProbe>& probes,
                                             const std::function<bool(Simulation&, std::string*)>& prepare, std::string* err) {
    auto fail = [&](std::string why) { if (err) *err = std::move(why); return std::optional<ParityTrace>{}; };
    ParityTrace trace;
    trace.tick = sim.tick();
    for (const auto& p : probes) trace.probes.push_back(p.name);
    if (auto why = wrongParityProbes(ticks, trace.probes); !why.empty()) return fail(std::move(why));
    for (const auto& p : probes) if (!p.read) return fail("invalid parity probe");
    SimSnapshot before;
    sim.saveState(before);
    const uint64_t c0 = sim.checksum();
    bool ok = true;
    try {
        if (prepare && !prepare(sim, err)) ok = false;
        for (uint32_t i = 0; ok && i < ticks; ++i) {
            sim.step();
            trace.state.push_back(sim.stateChecksum());
            auto& row = trace.values.emplace_back();
            for (const auto& p : probes) row.push_back(p.read(sim));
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

std::function<bool(Simulation&, std::string*)> previewReload(std::string target, std::string payload) {
    return [target = std::move(target), payload = std::move(payload)](Simulation& sim, std::string* err) {
        return sim.applyLiveData(target, payload, err) == LiveEditResult::Ok;
    };
}

bool relaunchSnapshotPortable(const Simulation& sim, std::string* err) {
    for (const auto& owner : sim.liveDataOwners())
        if (owner.target.rfind("code:", 0) == 0 && sim.liveDataChanged(owner.target)) {
            if (err) *err = "snapshot holds a hot-swapped " + owner.target + "; swap it back to static first";
            return false;
        }
    return true;
}

std::optional<std::string> encodeRelaunch(const RelaunchBundle& b, std::string* err) {
    const ThreadMemory memory;
    Rows trace = rowsOf(b.preview);
    fl_arr_u8 head{};
    if (refused(nemi_fdg_relaunch_head(given(b.patchId), given(b.buildSha), given(b.projectHash), int64_t(b.tick), int64_t(b.checksum), int64_t(b.stateChecksum),
                                       items(std::span(trace.numbers)), trace.given, items(bytesOf(b.save)), &head), err)) return std::nullopt;
    std::string out;
    out.reserve(size_t(head.len) + b.save.size());
    out.append(reinterpret_cast<const char*>(head.ptr), size_t(head.len));
    return out += b.save;
}

std::optional<RelaunchBundle> decodeRelaunch(std::string_view bytes, std::string* err) {
    const ThreadMemory memory;
    std::vector<std::string> texts;
    fl_arr_long list{};
    if (refused(nemi_fdg_relaunch_open(items(bytesOf(bytes)), {[](void* user, fl_str s) { static_cast<std::vector<std::string>*>(user)->push_back(text(s)); }, &texts},
                                       &list), err)) return std::nullopt;
    const std::span<const int64_t> n(list.ptr, size_t(list.len));
    RelaunchBundle b{texts[0], texts[1], texts[2], uint64_t(n[0]), uint64_t(n[1]), uint64_t(n[2]), std::string(bytes.substr(size_t(n[3]))), {}};
    if (n.size() > 4) b.preview = traceOf(n.subspan(4), {std::make_move_iterator(texts.begin() + 3), std::make_move_iterator(texts.end())});
    return b;
}

bool relaunchRestored(Simulation& sim, const RelaunchBundle& b, std::string* err) {
    if (sim.tick() != b.tick) { if (err) *err = "restored tick differs"; return false; }
    if (sim.stateChecksum() != b.stateChecksum) { if (err) *err = "restored state hash differs"; return false; }
    return true;
}

Json relaunchParity(Simulation& sim, const RelaunchBundle& b, const std::vector<ParityProbe>& probes, std::string* err) {
    std::string why;
    std::optional<ParityTrace> trace;
    const bool restored = relaunchRestored(sim, b, &why);
    if (restored && b.preview) {
        std::vector<ParityProbe> ordered;
        for (const auto& name : b.preview->probes) {
            ParityProbe probe{name, [](Simulation&) { return std::optional<int64_t>{}; }};   // reported as absent
            for (const auto& p : probes) if (p.name == name) probe.read = p.read;
            ordered.push_back(std::move(probe));
        }
        trace = recordParityTrace(sim, uint32_t(b.preview->state.size()), ordered, nullptr, &why);
    }
    if (!trace && why.empty()) why = b.preview ? "parity trace refused" : "no preview trace";
    if (!trace && err && (b.preview || !restored)) *err = why;
    if (trace) why.clear();
    const ThreadMemory memory;
    Rows old = rowsOf(trace ? b.preview : std::nullopt), made = rowsOf(trace);
    return Json::parse(text(nemi_fdg_relaunch_report(given(b.patchId), given(b.buildSha), int64_t(b.tick), restored, given(why), items(std::span(old.numbers)), old.given,
                                                     items(std::span(made.numbers)), made.given)));
}

} // namespace nemi::livepatch
