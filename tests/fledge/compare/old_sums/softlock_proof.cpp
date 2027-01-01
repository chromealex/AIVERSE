// Link with engine/playtest/SoftlockCheck.cpp and the pinned nemi_fledge library.
// Hash the public C++ result after the native reader has reconstructed it.
#include "engine/playtest/SoftlockCheck.h"
#include <cstdio>
#include <cstdlib>

using namespace nemi::playtest;

struct Sum {
    uint64_t value = 14695981039346656037ull;
    void put(int64_t x) { value = (value ^ uint64_t(x)) * 1099511628211ull; }
    template<class T> void list(const std::vector<T>& xs) {
        put(xs.size());
        for (auto x : xs) put(x);
    }
    void way(const std::vector<SoftlockMove>& xs) {
        put(xs.size());
        for (const auto& m : xs) { put(int(m.kind)); put(m.index); put(m.cell); put(m.arrive); }
    }
    void record(const SoftlockResult& r) {
        if (!r.error.empty()) std::abort();
        put(int(r.status)); put(r.states); put(r.regions); put(r.returnOnly);
        way(r.solution); list(r.neverUsed); list(r.impossible); put(r.findings.size());
        for (const auto& f : r.findings) {
            put(f.start); way(f.way); list(f.area); list(f.vars); list(f.closedGates); list(f.missed);
        }
    }
};

int main() {
    using When = SoftlockAction::When;
    SoftlockMap m;
    m.cells = 5;
    m.walkable.assign(5,1);
    m.starts = {0,4};
    m.steps = [](int cell, std::vector<SoftlockStep>& out) {
        if (cell > 0) out.push_back({cell-1});
        if (cell < 4) out.push_back({cell+1});
    };
    m.vars = {{"keys",0,true}};
    m.links = {{"drop",{0},3,{}}};
    for (bool reduce : {false,true}) {
        Sum sum;
        int seen[4] = {};
        for (int mask=0; mask<256; ++mask) {
            m.gates = {{"door",{2},bool(mask&1)}};
            SoftlockAction key, open, pay, exit;
            key.name="key"; key.cells={1}; key.once=true; key.effects={{}};
            key.when=mask&2 ? When::Enter : When::Choice;
            key.possible=!(mask&4);
            open.name="open"; open.opens={0}; open.needs={{}};
            open.when=mask&8 ? When::Rise : When::Choice;
            pay.name="pay"; pay.cells={3}; pay.needs={{}}; pay.effects={{0,true,-1}};
            pay.closes={0}; pay.lose=bool(mask&16);
            exit.name="exit"; exit.cells={4}; exit.needs={{}}; exit.goal=!(mask&32);
            m.actions={key,open,pay,exit};
            SoftlockOptions o;
            o.reduce=reduce;
            if (mask&64) o.maxFindings=1;
            if (mask&128) o.budget=1;
            const auto r=checkSoftlock(m,o);
            sum.record(r);
            ++seen[int(r.status)];
        }
        auto keys=m;
        keys.starts={0};
        keys.gates.clear();
        keys.links.clear();
        keys.actions.clear();
        keys.vars.resize(8);
        SoftlockAction goal;
        goal.name="goal"; goal.cells={4}; goal.goal=true;
        for (int i=0; i<8; ++i) {
            SoftlockAction pickup;
            pickup.name="pick"; pickup.once=true; pickup.cells={1}; pickup.effects={{i}};
            keys.actions.push_back(pickup);
            goal.needs.push_back({i});
        }
        keys.actions.push_back(goal);
        SoftlockOptions o;
        o.budget=40; o.reduce=reduce;
        sum.record(checkSoftlock(keys,o));
        std::printf("reduce %d: %llu safe %d stuck %d no-goal %d budget %d\n",int(reduce),
                    static_cast<unsigned long long>(sum.value),seen[0],seen[1],seen[2],seen[3]);
    }
    m.actions[1].opens={1};
    const auto bad=checkSoftlock(m);
    if (bad.status!=SoftlockStatus::Invalid || bad.error!="action 'open': unknown gate" ||
        bad.states || bad.regions || bad.returnOnly || !bad.findings.empty() || !bad.solution.empty() ||
        !bad.neverUsed.empty() || !bad.impossible.empty()) return 1;
}
