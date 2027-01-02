// Reference for tests/fledge/modules/ecs_copy_test.fdg. Build as C++20.
#include "engine/core/ECS.h"
#include <iostream>

using namespace nemi;
struct Row { std::vector<int> values; };
struct Singleton { std::vector<int> values; };
struct Late { int n; };
struct Other { int n; };

static void probe(bool cow) {
    World src;
    auto first = src.create();
    src.add<Row>(first,Row{{1}});
    src.setResource<Singleton>(Singleton{{2}});
    src.enableCowSnapshots(cow);
    const World before = src;
    src.trackComponentChanges<Late>();
    src.add<Late>(first,3);
    src.setResource<Late>(Late{4});
    auto second = src.create();
    src.add<Row>(second,Row{{5}});
    src.destroyLater(first);
    const World after = src;
    src = before;
    std::cout << cow << ' ' << src.poolCount() << ' ' << src.activeResourceTypes().size() << ' '
              << src.alive(second) << ' ' << src.componentChangesTracked<Late>() << '\n';
    src.add<Late>(first,33);
    src.setResource<Late>(Late{44});
    const World replaced = src;
    src = after;
    std::cout << src.tryGetConst<Late>(first)->n << ' ' << src.resourceConst<Late>()->n << ' '
              << src.peekComponentChanges<Late>().entities.size() << '\n';
    World dst;
    auto old = dst.create();
    dst.add<Other>(old,Other{9});
    dst.setResource<Other>(Other{8});
    const World prior = dst;
    dst = src;
    dst = dst;
    std::cout << dst.poolCount() << ' ' << dst.activeResourceTypes().size() << ' '
              << dst.has<Other>(old) << ' ' << dst.sharedResourceCount() << ' '
              << dst.peekComponentChanges<Late>().entities.size() << '\n';
    dst.get<Row>(second).values[0]=50;
    dst.resource<Singleton>()->values[0]=20;
    dst.flush();
    std::cout << dst.alive(first) << ' ' << dst.tryGetConst<Row>(second)->values[0] << ' '
              << dst.create().gen << ' ' << src.alive(first) << ' '
              << src.tryGetConst<Row>(second)->values[0] << ' ' << src.resourceConst<Singleton>()->values[0] << '\n';
    dst = prior;
    std::cout << dst.tryGetConst<Other>(old)->n << ' ' << dst.resourceConst<Other>()->n << '\n';
    src = replaced;
    std::cout << src.tryGetConst<Late>(first)->n << ' ' << src.resourceConst<Late>()->n << '\n';
    src.clear();
    std::cout << src.poolCount() << ' ' << src.activeResourceTypes().size() << ' '
              << src.cowSnapshotsEnabled() << '\n';
}
static void diverge() {
    World a, b;
    a.setResource<Singleton>(Singleton{{7}});
    for(int n=0;n<600;++n) a.add<int>(a.create(),n);
    a.enableCowSnapshots();
    b=a;
    std::cout << a.sharedResourceCount() << ' ' << b.sharedResourceCount() << ' ';
    {
        const World first=b;
        a.get<int>({0,0})=100;
        b.get<int>({0,0})=200;
        const World second=b;
        b=first;
        std::cout << *b.tryGetConst<int>({0,0}) << ' ' << *a.tryGetConst<int>({0,0}) << ' ';
        b=second;
        std::cout << *b.tryGetConst<int>({0,0}) << ' ' << *b.tryGetConst<int>({599,0}) << ' ';
        b.clear();
    }
    std::cout << a.sharedResourceCount() << ' ' << a.sharedCowPageCount() << ' '
              << a.resourceConst<Singleton>()->values[0] << '\n';
}
int main() { probe(false); probe(true); diverge(); }
