#include "Desync.h"
// Capturing a world and files; how a report is written, read, compared and told is Fledge (engine/fledge/desync.fdg).
#include <algorithm>
#include <bit>
#include <fstream>
#include <iterator>
#include "../../fledge/Call.h"
#include "../../sim/Simulation.h"

namespace nemi::net::lockstep {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }

DesyncValue given(const HashSections::Value& v) { return {v.bits, std::bit_cast<uint64_t>(v.num), v.label, uint8_t(v.kind)}; }

// The parts of a report as rows, their names one after the other in `text`.
struct Rows {
    std::string text;
    std::vector<DesyncPart> parts;
    std::vector<DesyncLabel> labels;
    std::vector<DesyncValue> values;

    std::pair<int32_t, int32_t> put(const std::string& s) {
        text += s;
        return {int32_t(text.size() - s.size()), int32_t(s.size())};
    }
    Rows(const HashSections& s, bool withValues) {
        parts.reserve(s.entries.size());
        for (const auto& e : s.entries) {
            const auto [at, size] = put(e.name);
            parts.push_back({e.id, e.hash, at, size, int32_t(values.size()), withValues ? int32_t(e.values.size()) : 0, e.level});
            if (withValues) for (const auto& v : e.values) values.push_back(given(v));
        }
        if (!withValues) return;
        for (const auto& l : s.labels) {
            const auto [at, size] = put(l);
            labels.push_back({at, size});
        }
    }
};

HashSections::Value taken(DesyncValue v) {
    return {char(v.kind), uint16_t(v.label), v.bits, std::bit_cast<double>(v.number)};
}
} // namespace

std::string DesyncReport::encode() const {
    Rows rows(sections, sections.captureValues);
    const auto [build, buildSize] = rows.put(buildId);
    const auto [who, whoSize] = rows.put(label);
    const DesyncHead head{checksum, dataHash, seed, tick, 0, sections.detail, build, buildSize, who, whoSize, 0, int32_t(state.size()),
                          int32_t(rows.parts.size()), int32_t(rows.labels.size()), int32_t(rows.values.size()), sections.captureValues};
    const ThreadMemory memory;
    std::string out(size_t(nemi_fdg_desync_size(head, all(rows.parts), all(rows.labels))), '\0');
    nemi_fdg_desync_write(head, items(std::span(rows.text)), all(rows.parts), all(rows.labels), all(rows.values), items(std::span(state)),
                          items(std::span(out)));
    return out;
}

bool DesyncReport::decode(const std::string& bytes, std::string* err) {
    std::vector<DesyncPart> parts;
    std::vector<DesyncLabel> labels;
    std::unique_ptr<DesyncValue[]> values;
    const ThreadMemory memory;
    DesyncHead head = nemi_fdg_desync_read(items(std::span(bytes)), true, all(parts), all(labels), Items{nullptr, 0, 0});
    if (head.fate == 0 || head.fate > 2) {    // a damaged one again, for the right reason
        parts.resize(size_t(head.entries));
        labels.resize(size_t(head.labels));
        const auto count = size_t(head.values);
        values = std::make_unique_for_overwrite<DesyncValue[]>(count);
        head = nemi_fdg_desync_read(items(std::span(bytes)), false, all(parts), all(labels), items(std::span(values.get(), count)));
    }
    if (head.fate != 0) {
        if (err) *err = text(nemi_fdg_desync_read_problem(head.fate));
        return false;
    }
    const auto textAt = [&](int32_t at, int32_t size) { return bytes.substr(size_t(at), size_t(size)); };
    tick = uint32_t(head.tick);
    checksum = head.checksum;
    dataHash = head.data_hash;
    seed = head.seed;
    buildId = textAt(head.build, head.build_size);
    label = textAt(head.label, head.label_size);
    state = textAt(head.state, head.state_size);
    sections = HashSections{};
    sections.detail = head.detail;
    sections.captureValues = head.has_values;
    sections.entries.reserve(size_t(head.entries));
    for (const DesyncPart& p : std::span(parts).first(size_t(head.entries))) {
        auto& e = sections.entries.emplace_back(HashSections::Entry{textAt(p.name, p.size), p.id, p.hash, {}, uint8_t(p.level)});
        e.values.reserve(size_t(p.count));
        for (const DesyncValue& v : std::span(values.get() + p.first, size_t(p.count)))
            e.values.push_back(taken(v));
    }
    if (head.has_values) sections.labels.clear();
    for (const DesyncLabel& l : std::span(labels).first(size_t(head.labels))) sections.labels.push_back(textAt(l.at, l.size));
    return true;
}

bool DesyncReport::save(const std::string& path) const {
    const auto bytes = encode();
    std::ofstream f(path, std::ios::binary);
    if (!f) return false;
    f.write(bytes.data(), std::streamsize(bytes.size()));
    return bool(f);
}

bool DesyncReport::load(const std::string& path, std::string* err) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { if (err) *err = "cannot open desync report"; return false; }
    return decode(std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()), err);
}

DesyncReport captureDesync(Simulation& sim, int detail, bool keepState, bool withValues) {
    DesyncReport r;
    r.tick = sim.tick();
    r.checksum = sim.checksum();
    r.seed = sim.config().seed;
    r.sections = sim.checksumSections(detail, withValues);
    if (keepState) r.state = sim.serialize();
    return r;
}

bool captureDesyncFromReplay(const Replay& rep, uint32_t tick, const SimFactory& make, DesyncReport& out, int detail,
                             bool keepState, std::string* err, bool withValues) {
    if (!rep.playableHere(err)) return false;
    std::unique_ptr<Simulation> sim;
    try { sim = make(rep); } catch (const std::exception& e) { if (err) *err = e.what(); return false; }
    if (!sim) { if (err) *err = "cannot build the simulation for this replay"; return false; }
    for (auto& c : rep.commands) sim->submit(c);
    const uint32_t target = std::min(tick, rep.endTick);
    while (sim->tick() < target) sim->step();
    out = captureDesync(*sim, detail, keepState, withValues);
    out.dataHash = rep.dataHash;
    out.seed = rep.seed;
    return true;
}

std::string formatHashValue(const HashSections::Value& v) {
    const ThreadMemory memory;
    return text(nemi_fdg_desync_value_text(given(v)));
}

DesyncDiff diffDesync(const DesyncReport& a, const DesyncReport& b) {
    DesyncDiff d;
    const ThreadMemory memory;
    d.problem = text(nemi_fdg_desync_problem(a.tick, b.tick, a.dataHash, b.dataHash, a.seed, b.seed));
    d.comparable = d.problem.empty();
    d.checksumsDiffer = a.checksum != b.checksum;
    const bool values = a.sections.captureValues && b.sections.captureValues;
    const Rows ra(a.sections, values), rb(b.sections, values);
    const auto changes = nemi_fdg_desync_changes(items(std::span(ra.text)), all(ra.parts), all(ra.labels), all(ra.values),
        items(std::span(rb.text)), all(rb.parts), all(rb.labels), all(rb.values), values);
    d.sections.reserve(size_t(changes.len));
    for (const auto& c : std::span(changes.ptr, size_t(changes.len))) {
        const auto& x = c.line;
        d.sections.push_back({SectionDiff::Kind(x.kind), (c.name_b ? rb : ra).text.substr(c.name, c.size),
            x.id, c.hash_a, c.hash_b, x.has_value, uint32_t(x.index), uint32_t(x.count_a), uint32_t(x.count_b),
            (c.label_b ? rb : ra).text.substr(c.label, c.label_size),
            x.has_value && x.index < x.count_a ? taken(x.a) : HashSections::Value{},
            x.has_value && x.index < x.count_b ? taken(x.b) : HashSections::Value{}});
    }
    return d;
}

std::string formatDesyncDiff(const DesyncDiff& d, size_t limit) {
    // Only lend the requested prefix, including for user-built SectionDiff rows.
    auto rows = std::span(d.sections);
    auto line = [](void* p, int32_t i) noexcept {
        const auto& x = (*static_cast<decltype(rows)*>(p))[size_t(i)];
        return DesyncLine{given(x.valueA), given(x.valueB), x.id, int(x.kind), int32_t(x.valueIndex),
                          int32_t(x.valuesA), int32_t(x.valuesB), x.hasValue};
    };
    auto name = [](void* p, int32_t i, bool label) noexcept {
        const auto& x = (*static_cast<decltype(rows)*>(p))[size_t(i)];
        return nemi::fledge::detail::given(label ? x.label : x.name);
    };
    const ThreadMemory memory;
    return text(nemi_fdg_desync_format(d.comparable, nemi::fledge::detail::given(d.problem), d.checksumsDiffer,
        int32_t(rows.size()), int32_t(std::min(rows.size(), limit)), {line, &rows}, {name, &rows}));
}

} // namespace nemi::net::lockstep
