// Reference for tests/fledge/modules/ecs_audit_test.fdg. C++20.
#include "engine/core/ECS.h"
#include <iostream>

using namespace nemi;
struct Missing {};

static void show(const WorldAccessAudit& a) {
    for (auto list : {&a.components, &a.reads, &a.resources, &a.resourceReads}) {
        for (auto id : *list) std::cout << id;
        std::cout << '/';
    }
    std::cout << a.structural << '/' << a.names.size() << '\n';
}

int main() {
    World a, b;
    WorldAccessAudit first, second;
    const auto i = detail::componentTypeId<int>();
    const auto l = detail::componentTypeId<long>();
    const auto m = detail::componentTypeId<Missing>();
    a.setAccessAudit(&first);
    auto e = a.create();
    a.add<long>(e,11);
    a.add<int>(e,22);
    (void)a.get<int>(e);
    (void)a.tryGetConst<long>(e);
    (void)a.has<long>(e);
    (void)a.readColumn<Missing>();
    (void)a.writeColumn<Missing>();
    (void)a.prepareExistingWrite<Missing>();
    (void)a.prepareExistingWrite<long>();
    a.prepareExistingWriteIds({i,m});
    (void)a.resourceConst<long>();
    (void)a.resource<long>();
    a.setResource<int>(4);
    (void)a.resource<int>();
    (void)a.resourceConst<int>();
    a.eraseResource<long>();
    a.setResource<int>(5);
    show(first);
    first.clear();
    a.trackComponentChanges<int>();
    a.trackComponentChanges<long>();
    a.destroyLater(e);
    a.flush();
    a.destroy(e);
    show(first);
    first.clear();
    e=a.create();
    a.add<int>(e,44);
    a.enableCowSnapshots();
    first.clear();
    const World saved=a;
    b.setAccessAudit(&second);
    b=a;
    (void)b.tryGetConst<int>(e);
    (void)b.resource<int>();
    show(first);
    show(second);
    second.clear();
    b.eraseResource<int>();
    b.destroyLater(e);
    second.clear();
    swap(a,b);
    a.flush();
    (void)a.resourceConst<int>();
    (void)b.tryGet<int>(e);
    (void)b.resourceConst<int>();
    show(first);
    show(second);
    std::cout << a.alive(e) << b.alive(e) << ' ' << *b.resourceConst<int>() << '\n';
    first.clear();
    b=saved;
    show(first);
    b.remove<long>(e);
    b.remove<int>(e);
    show(first);
    first.clear();
    b.add<int>(e,20);
    b.add<long>(e,30);
    first.clear();
    b.eachExistingConst<long>([](Entity,const long&){});
    auto* out = b.prepareExistingWrite<int>();
    std::thread worker([&]{
        first.noteComponent(m);
        first.noteRead(m);
        first.noteResource(l);
        first.noteStructural();
        out->values()[0]++;
    });
    worker.join();
    (void)b.writeColumn<long>();
    const int32_t changed[]{0,0};
    b.columnTouched<int>(changed);
    show(first);
    std::cout << *b.tryGetConst<int>(e) << '\n';
    a.setAccessAudit(nullptr);
    second.clear();
    (void)a.create();
    a.setResource<long>(7);
    show(second);
    return i==0&&l==1&&m==2 ? 0 : 1;
}
