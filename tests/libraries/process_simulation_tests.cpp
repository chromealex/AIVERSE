#include <aiverselib/process/ProcessSimulation.h>
#include <iostream>
using namespace aiverse::lib::process;
#define CHECK(x) do { if (!(x)) { std::cerr << "check failed at " << __LINE__ << '\n'; return 1; } } while (false)
int main() {
    Scenario s{20, {{1,1},{2,1}}, {{2,0,{{1,5},{2,3}}},{1,0,{{1,5},{2,3}}},{3,2,{{1,5},{2,3}}}}};
    const auto r = run(s);
    CHECK(r.completed == 3 && r.queued == 0 && r.inService == 0);
    CHECK(r.jobs[0].id == 1 && r.jobs[0].completedAt == 8 && r.jobs[0].observedWait == 0);
    CHECK(r.jobs[1].completedAt == 13 && r.jobs[1].observedWait == 5);
    CHECK(r.jobs[2].completedAt == 18 && r.jobs[2].observedWait == 8);
    CHECK(r.meanObservedWait == 4 && r.pools[0].busyTime == 15 && r.pools[0].maxQueue == 2);
    std::reverse(s.jobs.begin(), s.jobs.end());
    std::reverse(s.pools.begin(), s.pools.end());
    CHECK(run(s) == r);
    Scenario shortRun{6, {{1,1}}, {{1,0,{{1,5}}},{2,0,{{1,5}}},{3,0,{{1,5}}}}};
    const auto c = run(shortRun);
    CHECK(c.completed == 1 && c.inService == 1 && c.queued == 1);
    CHECK(c.jobs[2].observedWait == 6 && c.pools[0].busyTime == 6 && c.pools[0].queuedAtEnd == 1);
    Scenario boundary{5, {{1,1}}, {{1,0,{{1,5},{1,1}}},{2,0,{{1,1}}}}};
    const auto edge = run(boundary);
    CHECK(edge.completed == 0 && edge.inService == 0 && edge.queued == 2);
    Scenario base{100, {{1,1}}, {{1,0,{{1,10,3}}},{2,0,{{1,10,3}}},{3,0,{{1,10,3}}}}};
    auto variant = base;
    variant.pools[0].capacity = 3;
    const auto paired = compare(base, variant, 32, 99);
    CHECK(paired == compare(base, variant, 32, 99));
    CHECK(paired.meanWaitDelta < 0 && paired.p95WaitDelta < 0);
    for (const auto& p : paired.runs) CHECK(p.variantWait == 0 && p.baselineCompleted == 3 && p.variantCompleted == 3);
    const auto same = compare(base, base, 32, 99);
    CHECK(same.meanWaitDelta == 0 && same.p05WaitDelta == 0 && same.p95WaitDelta == 0);
    bool rejected = false;
    variant.jobs[0].arrival = 1;
    try { (void)compare(base, variant, 1, 0); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    rejected = false;
    base.jobs[0].steps[0].duration = 0;
    try { (void)run(base); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    std::cout << "process simulation deterministic contention, horizon and paired scenarios PASS\n";
}
