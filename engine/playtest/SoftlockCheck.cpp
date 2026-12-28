// The calls of engine/fledge/softlock.fdg, which does the proof (docs/softlock-check.md).
// GPU-TWIN: exempt — an on-demand authoring check: explicit-state search over a hash table, run by an editor operation or a
// test, never in a frame or a tick (row playtest.softlock in ComputeTwinCatalog.h).
#include "SoftlockCheck.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::playtest {

const char* softlockStatusName(SoftlockStatus s) {
    switch (s) {
        case SoftlockStatus::Safe: return "safe";
        case SoftlockStatus::Stuck: return "stuck";
        case SoftlockStatus::NoGoal: return "no-goal";
        case SoftlockStatus::BudgetExceeded: return "budget-exceeded";
        case SoftlockStatus::Invalid: return "invalid";
    }
    return "?";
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
    std::vector<SoftlockStep> room = std::vector<SoftlockStep>(64), all;
    int cell = -1;

    explicit Steps(const SoftlockMap& m) : map(m) {}

    static int32_t of(void* self, int32_t cell, int32_t from) {
        Steps& s = *static_cast<Steps*>(self);
        if (from == 0 || s.cell != cell) {
            s.all.clear();
            s.map.steps(cell, s.all);
            s.cell = cell;
        }
        const size_t first = std::min(size_t(from), s.all.size());
        std::copy_n(s.all.begin() + ptrdiff_t(first), std::min(s.all.size() - first, s.room.size()), s.room.begin());
        return int32_t(s.all.size());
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
    if (map.cells <= 0 || map.walkable.size() != size_t(map.cells) || !map.steps) r.error = "the map has no cells";
    else if (options.budget == 0) r.error = "budget must be positive";
    if (!r.error.empty()) return r;
    Written model(map);
    Steps steps(map);
    static_assert(sizeof(SoftlockStep) == 3 * sizeof(int32_t));
    const ThreadMemory memory;
    fl_arr_long made{};
    if (nemi_fdg_softlock({model.row.data(), int64_t(model.row.size())}, {model.names.data(), int64_t(model.names.size())},
                          {const_cast<uint8_t*>(map.walkable.data()), int64_t(map.walkable.size())},
                          {reinterpret_cast<int32_t*>(steps.room.data()), int64_t(steps.room.size() * 3)}, {&Steps::of, &steps},
                          int64_t(std::min(options.budget, kMost)), int32_t(std::min(options.maxFindings, kMost)), options.reduce, &made)) {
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
