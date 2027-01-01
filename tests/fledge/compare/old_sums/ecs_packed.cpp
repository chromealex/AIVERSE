// Reference for tests/fledge/modules/ecs_packed_test.fdg.
#include "engine/sim/PersistentEcs.h"
#include <iostream>

using namespace nemi;
struct Row {
    static inline int copies=0;
    std::vector<int> data;
    explicit Row(int n):data{n} {}
    Row(const Row& r):data(r.data) { ++copies; }
    Row(Row&&)=default;
    Row& operator=(const Row& r) { data=r.data; ++copies; return *this; }
    Row& operator=(Row&&)=default;
};

int main() {
    World live;
    for(int i=0;i<513;++i) live.add<Row>(live.create(),i);
    auto empty=live.create();
    live.enableCowSnapshots();
    Row::copies=0;
    World frozen=live;
    World other=frozen;
    auto e=Entity{256,0};
    auto* p=frozen.readPool<Row>();
    long sum=0;
    frozen.eachExistingConst<Row>([&](Entity, const Row& r){sum+=r.data[0];});
    std::cout << Row::copies << ' ' << p->packed() << ' ' << (p->contiguousData()==nullptr)
              << ' ' << p->size() << ' ' << p->entityAt(256).index << ' '
              << frozen.tryGetConst<Row>(e)->data[0] << ' ' << sum << '\n';
    other.destroy(empty);
    std::cout << Row::copies << ' ' << other.readPool<Row>()->packed() << ' '
              << frozen.sharedPoolCount() << '\n';
    frozen.get<Row>(e).data[0]=42;
    std::cout << Row::copies << ' ' << frozen.readPool<Row>()->packed() << ' '
              << frozen.tryGetConst<Row>(e)->data[0] << ' ' << live.tryGetConst<Row>(e)->data[0]
              << ' ' << other.tryGetConst<Row>(e)->data[0] << '\n';
    const auto* column=other.readColumn<Row>();
    std::cout << Row::copies << ' ' << column->packed() << ' ' << column->values().size()
              << ' ' << live.sharedPoolCount() << '\n';
    other.readColumn<Row>();
    std::cout << Row::copies << '\n';
    World erased=live;
    erased.destroy(e);
    std::cout << Row::copies << ' ' << erased.count<Row>() << ' ' << erased.readPool<Row>()->entityAt(256).index
              << ' ' << live.count<Row>() << '\n';
    World assigned=live;
    World holder=assigned;
    holder=assigned;
    std::cout << Row::copies << ' ' << holder.readPool<Row>()->packed() << ' ';
    holder.enableCowSnapshots(false);
    std::cout << Row::copies << ' ' << holder.readPool<Row>()->packed() << ' '
              << holder.tryGetConst<Row>(e)->data[0] << '\n';

    World source;
    PersistentEcsRegistry schemas;
    schemas.registerComponent<int32_t>(source,"numbers");
    auto a=source.create();
    source.add<int32_t>(source.create(),-2);
    source.destroy(a);
    source.add<int32_t>(source.create(),0x12345678);
    source.enableCowSnapshots();
    World copy=source;
    std::string bytes;
    Archive out(&bytes);
    if(!schemas.serialize(out,copy)||!copy.readPool<int32_t>()->packed()||bytes.size()<28) return 1;
    for(unsigned char v : bytes.substr(bytes.size()-28)) std::cout << int(v) << ' ';
    std::cout << '\n';
}
