// C++20 reference for tests/fledge/modules/ecs_journal_test.fdg.
#include "engine/core/ECS.h"
#include <iostream>

using namespace nemi;
static void show(const World::ComponentChangeBatch& b) {
    std::cout << b.overflow << ':';
    for (auto v : b.entities) std::cout << ' ' << v;
    std::cout << '\n';
}
int main() {
    World w;
    const auto a=w.create(), b=w.create(), c=w.create();
    w.add<int>(a,1);
    w.add<int>(b,2);
    w.trackComponentChanges<int>();
    w.add<int>(c,3);
    w.add<int>(b,4);
    w.trackComponentChanges<int>();
    (void)w.tryGetConst<int>(a);
    show(w.drainComponentChanges<int>());
    w.remove<int>(a);
    w.remove<int>(a);
    w.destroyLater(b);
    w.destroyLater(b);
    w.flush();
    const auto again=w.create();
    w.add<int>(again,5);
    (void)w.tryGet<int>(b);
    show(w.drainComponentChanges<int>());
    w.enableCowSnapshots();
    const World copy=w;
    auto values=w.writeColumn<int>()->values();
    values[0]=42;
    const int32_t rows[]{0,0};
    w.columnTouched<int>(rows);
    show(w.drainComponentChanges<int>());
    std::cout << *copy.tryGetConst<int>(c) << ' ' << *w.tryGetConst<int>(c) << '\n';
    (void)w.tryGet<int>(again);
    World::ComponentChangeBatch batch;
    batch.record({7,0xffffffffu});
    batch.record({0xfffffffeu,0});
    batch.record({9,0x80000000u});
    batch.record(kNullEntity);
    w.mergeComponentChanges<int>(batch);
    show(w.drainComponentChanges<int>());
    World::ComponentChangeBatch full;
    for (uint32_t i=0;i<65536;++i) full.record({i,0});
    full.record({2,0});
    std::cout << full.entities.size() << '\n';
    full.record({65536,0});
    w.mergeComponentChanges<int>(full);
    try { (void)w.takeComponentChanges<int>(); }
    catch (const std::overflow_error& e) { std::cout << e.what() << '\n'; }
    show(w.drainComponentChanges<int>());
    w.resetComponentChanges<int>();
    w.add<int>(c,6);
    show(w.peekComponentChanges<int>());
}
