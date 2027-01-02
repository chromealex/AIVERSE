// Reference for tests/fledge/modules/ecs_capture_test.fdg.
#include "engine/core/ECS.h"
#include <iostream>
#include <stdexcept>
using namespace nemi;
struct Row {
    static inline int copies=0, reject=-1;
    int n;
    explicit Row(int i):n(i) {}
    Row(const Row& r):n(r.n) {
        ++copies;
        if(n==reject) throw std::runtime_error("row");
    }
    Row(Row&&)=default;
    Row& operator=(const Row&)=default;
    Row& operator=(Row&&)=default;
};
int main() {
    World live;
    for(int i=0;i<513;++i) live.add<Row>(live.create(),i);
    live.enableCowSnapshots();
    World old=live;
    live.get<Row>({0,0}).n=1000;
    live.get<Row>({256,0}).n=1256;
    Row::copies=0;
    Row::reject=1256;
    try { World bad=live; return 1; } catch(const std::runtime_error&) {}
    std::cout << Row::copies << ' ' << live.sharedCowPageCount() << ' ' << live.sharedPoolCount()
              << ' ' << old.tryGetConst<Row>({0,0})->n << ' ' << old.tryGetConst<Row>({256,0})->n
              << ' ' << old.tryGetConst<Row>({512,0})->n << '\n';
    Row::reject=-1;
    Row::copies=0;
    World retry=live;
    std::cout << Row::copies << ' ' << retry.tryGetConst<Row>({256,0})->n;
    Row::copies=0;
    World again=live;
    std::cout << ' ' << Row::copies << ' ' << live.sharedCowPageCount() << '\n';
    World deep;
    deep.setResource<Row>(7);
    World before=deep;
    deep.resource<Row>()->n=8;
    Row::reject=8;
    try { World bad=deep; return 2; } catch(const std::runtime_error&) {}
    std::cout << before.resourceConst<Row>()->n << ' ' << deep.resourceConst<Row>()->n;
    Row::reject=-1;
    World after=deep;
    std::cout << ' ' << after.resourceConst<Row>()->n;
    deep.enableCowSnapshots();
    Row::reject=8;
    Row::copies=0;
    World shared=deep;
    std::cout << ' ' << Row::copies << ' ' << (shared.resourceConst<Row>()==deep.resourceConst<Row>()) << '\n';
}
