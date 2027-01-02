// Reference for tests/fledge/modules/ecs_threads_test.fdg.
#include "engine/core/ECS.h"
#include <iostream>
#include <atomic>
#include <thread>
using namespace nemi;
struct Row {
    static inline std::atomic<int> copies=0;
    int n;
    explicit Row(int i):n(i) {}
    Row(const Row& r):n(r.n) { ++copies; }
    Row(Row&&)=default;
    Row& operator=(const Row&)=default;
    Row& operator=(Row&&)=default;
};
int main() {
    World live;
    WorldAccessAudit audit;
    for(int i=0;i<513;++i) live.add<Row>(live.create(),i);
    live.setResource<int>(4);
    live.enableCowSnapshots();
    live.setAccessAudit(&audit);
    std::thread worker([&]{
        live.get<Row>({0,0}).n=15;
        (void)live.tryGetConst<Row>({256,0});
        ++*live.resource<int>();
        (void)live.resourceConst<int>();
        live.destroy(live.create());
    });
    worker.join();
    std::cout << audit.components.size() << audit.reads.size() << audit.resources.size()
              << audit.resourceReads.size() << audit.structural << audit.names.size() << '\n';
    Row::copies=0;
    World copies[4];
    std::thread jobs[4];
    std::atomic<int> ready=0;
    for(int i=0;i<4;++i) jobs[i]=std::thread([&,i]{
        ++ready;
        while(ready!=4) std::this_thread::yield();
        copies[i]=live;
    });
    for(auto& job:jobs) job.join();
    std::cout << Row::copies << ' ' << live.sharedCowPageCount() << ' '
              << live.tryGetConst<Row>({0,0})->n << ' ' << *live.resourceConst<int>() << ' '
              << audit.reads.size() << audit.resourceReads.size() << audit.names.size() << '\n';
    live.get<Row>({256,0}).n=-1;
    for(auto& c:copies) std::cout << c.tryGetConst<Row>({256,0})->n << ' ';
    std::cout << live.tryGetConst<Row>({256,0})->n << '\n';
}
