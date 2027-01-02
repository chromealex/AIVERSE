// Build with -std=c++20. Counterpart of modules/ecs_registry_test.fdg.
#include "engine/core/ECS.h"
#include <iostream>

using namespace nemi;
struct State { std::vector<int> data; };
struct Empty {};
struct Mutable {
    static inline int copies=0;
    std::vector<int> data;
    explicit Mutable(int value):data{value} {}
    Mutable(const Mutable& x):data(x.data) { ++copies; }
    Mutable& operator=(const Mutable& x) { data=x.data; ++copies; return *this; }
};

int main() {
    World w;
    const auto i=detail::componentTypeId<int>();
    const auto s=detail::componentTypeId<State>();
    const auto x=detail::componentTypeId<Empty>();
    const auto l=detail::componentTypeId<long>();
    w.pool<Empty>();
    auto a=w.create(), b=w.create(), c=w.create();
    w.add<int>(c,30); w.add<int>(a,10); w.add<int>(b,20);
    w.add<long>(b,2); w.add<long>(c,3);
    w.setResource<State>(State{{7}});
    w.setResource<int>(4);
    std::cout << i << s << x << l << ' ' << w.poolCount() << ' ';
    for(auto id:w.activeComponentTypes()) std::cout << id;
    std::cout << ' ';
    for(auto id:w.activeResourceTypes()) std::cout << id;
    std::cout << '\n';
    w.trackComponentChanges<int>();
    w.trackComponentChanges<long>();
    w.each<int,long>([&](Entity e,int& first,long& second) {
        std::cout << e.index << ' ';
        first+=int(second);
        if(e==c) {
            Entity d=w.create();
            w.add<int>(d,40);
            w.add<long>(d,4);
        }
    });
    std::cout << w.get<int>(c) << ' ' << w.get<int>(b) << ' ' << w.peekComponentChanges<int>().entities.size() << '\n';
    w.destroyLater(a);
    const World deep=w;
    w.flush();
    w.resource<State>()->data[0]=8;
    w.eraseResource<int>();
    w.drainComponentChanges<int>();
    w=deep;
    std::cout << w.alive(a) << ' ' << *w.resourceConst<int>() << ' ' << w.resourceConst<State>()->data[0] << ' '
              << w.peekComponentChanges<int>().entities.size() << '\n';
    w.flush();
    std::cout << w.alive(a) << ' ' << w.create().gen << '\n';
    w.enableCowSnapshots();
    const World first=w;
    std::cout << w.sharedResourceCount() << ' ';
    w.resource<State>()->data[0]=9;
    std::cout << w.sharedResourceCount() << ' ' << first.resourceConst<State>()->data[0] << ' ';
    w.eraseResource<int>();
    std::cout << w.sharedResourceCount() << '\n';
    w=first;
    w.enableCowSnapshots(false);
    w.resource<State>()->data[0]=10;
    std::cout << w.sharedResourceCount() << ' ' << first.resourceConst<State>()->data[0] << '\n';
    World lanes;
    for(int n=0;n<600;++n) lanes.add<int>(lanes.create(),n);
    lanes.trackComponentChanges<int>();
    lanes.enableCowSnapshots();
    const World before=lanes;
    std::cout << lanes.sharedCowPageCount() << ' ';
    lanes.prepareExistingWriteIds({x,i,i,999});
    std::cout << lanes.sharedCowPageCount() << ' ' << lanes.poolCount() << ' ';
    auto write=[&](size_t begin,size_t end) {
        lanes.eachExistingRange<int>(begin,end,[](Entity,int& n){ ++n; });
    };
    std::thread worker(write,0,7);
    write(7,601);
    worker.join();
    const World after=lanes;
    std::cout << lanes.peekComponentChanges<int>().entities.size() << ' ' << lanes.sharedCowPageCount() << ' '
              << *before.tryGetConst<int>({599,0}) << ' ' << *after.tryGetConst<int>({599,0}) << '\n';

    World nested;
    for(int n=0;n<257;++n) nested.add<Mutable>(nested.create(),n);
    nested.enableCowSnapshots();
    Mutable::copies=0;
    const World original=nested;
    std::cout << Mutable::copies << ' ';
    nested.setResource<State>(State{{12}});
    nested.get<Mutable>({256,0}).data[0]=900;
    const World edited=nested;
    std::cout << Mutable::copies << ' ';
    nested=original;
    std::cout << Mutable::copies << ' ' << nested.tryGetConst<Mutable>({256,0})->data[0] << ' '
              << (nested.resourceConst<State>()==nullptr) << ' ';
    nested=edited;
    std::cout << Mutable::copies << ' ' << nested.tryGetConst<Mutable>({256,0})->data[0] << ' '
              << nested.resourceConst<State>()->data[0] << '\n';
}
