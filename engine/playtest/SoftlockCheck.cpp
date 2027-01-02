// The calls of engine/fledge/softlock.fdg, which does the proof (docs/softlock-check.md).
// GPU-TWIN: exempt — an on-demand authoring check: explicit-state search over a hash table, run by an editor operation or a
// test, never in a frame or a tick (row playtest.softlock in ComputeTwinCatalog.h).
#include "SoftlockCheck.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::playtest {

const char* softlockStatusName(SoftlockStatus s) {
    static const auto names = [] {
        const fledge::detail::ThreadMemory memory;
        return fledge::detail::texts(nemi_fdg_softlock_statuses());
    }();
    return names[std::min(size_t(s), names.size() - 1)].c_str();
}

namespace {
using namespace fledge::detail;

// The model as softlock.fdg reads it.
struct Written {
    std::vector<int64_t> row;
    std::vector<fl_str> names;

    void put(int64_t x) { row.push_back(x); }
    void ints(const std::vector<int>& list) {
        put(int64_t(list.size()));
        row.insert(row.end(), list.begin(), list.end());
    }
    void need(const SoftlockNeed& n) { put(n.var); put(int64_t(n.cmp)); put(n.value); }
    void needs(const std::vector<SoftlockNeed>& list) {
        put(int64_t(list.size()));
        for (const SoftlockNeed& n : list) need(n);
    }

    explicit Written(const SoftlockMap& m) {
        ints(m.starts);
        put(int64_t(m.vars.size()));
        for (const SoftlockVar& v : m.vars) { put(v.initial); put(v.floorZero); }
        put(int64_t(m.gates.size()));
        for (const SoftlockGate& g : m.gates) {
            names.push_back(given(g.name));
            ints(g.cells);
            put(g.open);
        }
        put(int64_t(m.actions.size()));
        for (const SoftlockAction& a : m.actions) {
            names.push_back(given(a.name));
            put(int64_t(a.when));
            ints(a.cells);
            needs(a.needs);
            need(a.rise);
            put(int64_t(a.effects.size()));
            for (const SoftlockEffect& e : a.effects) { put(e.var); put(e.add); put(e.value); }
            ints(a.opens);
            ints(a.closes);
            for (bool x : {a.once, a.goal, a.lose, a.possible}) put(x);
        }
        put(int64_t(m.links.size()));
        for (const SoftlockLink& l : m.links) {
            names.push_back(given(l.name));
            ints(l.from);
            put(l.to);
            needs(l.needs);
        }
    }
};

struct Steps {
    const SoftlockMap& map;
    std::vector<SoftlockStep> row;

    static fl_arr_int of(void* self, int32_t cell) {
        auto& s = *static_cast<Steps*>(self);
        s.row.clear();
        s.map.steps(cell, s.row);
        return {reinterpret_cast<int32_t*>(s.row.data()), int64_t(s.row.size() * 3)};
    }
};

struct Read {
    const int64_t* at;

    int next() { return int(*at++); }
    template <class T> std::vector<T> list() {
        const int64_t count = *at++;
        std::vector<T> out(at, at + count);
        at += count;
        return out;
    }
    std::vector<SoftlockMove> way() {
        std::vector<SoftlockMove> out(size_t(*at++));
        for (SoftlockMove& m : out) {
            m.kind = SoftlockMove::Kind(next());
            m.index = next();
            m.cell = next();
            m.arrive = next();
        }
        return out;
    }
};
} // namespace

SoftlockResult checkSoftlock(const SoftlockMap& map, const SoftlockOptions& options) {
    SoftlockResult r;
    Written model(map);
    Steps steps{map, {}};
    static_assert(sizeof(SoftlockStep) == 3 * sizeof(int32_t));
    const ThreadMemory memory;
    fl_arr_long made{};
    if (nemi_fdg_softlock(items(std::span(model.row)), items(std::span(model.names)), items(std::span(map.walkable)),
                          map.cells, bool(map.steps), {&Steps::of, &steps}, options.budget, options.maxFindings, options.reduce, &made)) {
        r.error = nemi_fdg_error();
        return r;
    }
    Read in{made.ptr};
    r.status = SoftlockStatus(in.next());
    r.states = size_t(*in.at++);
    r.regions = in.next();
    r.returnOnly = in.next() != 0;
    r.solution = in.way();
    r.neverUsed = in.list<int>();
    r.impossible = in.list<int>();
    r.findings.resize(size_t(in.next()));
    for (SoftlockFinding& f : r.findings) {
        f.start = in.next();
        f.way = in.way();
        f.area = in.list<int>();
        f.vars = in.list<int64_t>();
        f.closedGates = in.list<int>();
        f.missed = in.list<int>();
    }
    return r;
}

} // namespace nemi::playtest
