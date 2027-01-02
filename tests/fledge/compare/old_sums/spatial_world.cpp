// Standalone native trace for tests/fledge/modules/spatial_world_test.fdg.
#include "engine/mechanics/world/SpatialWorld.h"
#include <algorithm>
#include <cassert>
#include <thread>
#include <cstdio>
using namespace nemi;
using namespace nemi::world;

static Vec3 p(int x, int y = 0, int z = 0) {
    return {Real::fromInt(x), Real::fromInt(y), Real::fromInt(z)};
}
static Bounds box(int x) { return {p(x), p(x+1, 1, 1)}; }
int main() {
    SpatialWorld live(0), other(1);
    auto step = [&](uint64_t version) {
        assert(live.mutationVersion()==version);
        std::printf(" %llu", (unsigned long long)version);
    };
    step(0);
    assert(live.add({9, box(0), 400}));
    step(1);
    assert(!live.add({0, box(0)}));
    assert(!live.removeIfGeneration(9, 0));
    live.remove(11);
    step(1);
    assert(other.add({9, box(0)}) && other.colliderGeneration(9)==3);
    const Triangle tri{p(3),p(3,1),p(3,0,1)};
    assert(SpatialWorld::validTriangle(tri) && live.addTriangle(7,tri));
    step(4);
    const auto old=live.colliders().at(9);
    assert(!live.applyBoxBatch({{9,1,box(1)}, {7,4,box(2)}}));
    assert(live.colliders().at(9).bounds.min.x==Real::fromInt(0));
    step(4);
    assert(live.applyBoxBatch({}) && !live.applyBoxBatch(std::vector<BoxUpdate>(4097)));
    assert(live.applyBoxBatch({{9,1,box(1),5}, {5,0,box(4),5}}));
    step(8);
    assert(live.colliderGeneration(5)==7 && live.colliderGeneration(9)==8);
    assert(!live.removeIfGeneration(9,old.generation));
    assert(old.bounds.min.x==Real::fromInt(0) && old.generation==1);
    auto rows=live.colliders();
    assert(rows.size()==3 && rows.begin()->first==5 && rows.lower_bound(6)->first==7);
    assert(rows.lower_bound(10)==rows.end() && !rows.contains(6));
    auto copy=live;
    assert(copy.removeIfGeneration(9,8));
    assert(live.isBoxCollider(9) && !copy.isBoxCollider(9));
    assert(!live.publishCopyIfCurrent(std::move(copy),4));
    assert(!live.publishCopyIfCurrent(std::move(other),8));
    assert(!live.publishCopyIfCurrent(std::move(live),8));
    assert(live.publishCopyIfCurrent(std::move(copy),8));
    step(10);
    assert(copy.colliders().empty() && live.colliderGeneration(7)==4);
    assert(!live.isBoxCollider(7) && live.castCollider(7,p(2),p(2)).hit);
    assert(live.cast(p(2),p(4)).id==7 && live.blocked(box(4)));
    assert(live.query(box(4))==std::vector<uint32_t>{5});
    assert(live.cell(p(-33,0,32))==(Cell{-2,0,1}));
    assert(relativeTo(p(-33),{-2,0,0},32).x==Real::fromInt(31));
    live.clear();
    step(11);
    live.clear();
    step(12);
    assert(live.add({5,box(1)}) && live.add({5,box(0)}));
    step(14);
    assert(live.colliders().size()==1 && !live.removeIfGeneration(5,13));
    Streamer stream;
    bool fail=true;
    auto load=[&](Cell at){std::printf(" L%d",at.x);return at.x!=1 || !std::exchange(fail,false);};
    auto unload=[&](Cell at){assert(stream.resident(at));std::printf(" U%d",at.x);};
    stream.desire({{7},{-1}});
    stream.pump(2,load,unload);
    stream.desire({{3},{1},{1}});
    stream.pump(1,load,unload);
    assert(!stream.ready() && stream.loaded().size()==2);
    stream.pump(1,load,unload);
    assert(!stream.ready() && stream.loaded().size()==3);
    stream.pump(2,load,unload);
    assert(stream.ready() && stream.loaded().size()==2);
    stream.desire({});
    stream.pump(0,load,unload);
    assert(stream.ready() && stream.loaded().empty());
    std::puts("");
    uint64_t versions[256]{};
    std::vector<std::thread> writers;
    for (int lane=0; lane<4; ++lane) {
        writers.emplace_back([&,lane] {
            for (int i=lane; i<256; i+=4) {
                SpatialWorld distinct;
                assert(distinct.applyBoxBatch({{3,0,box(1)}, {2,0,box(0)}}));
                versions[i]=distinct.colliderGeneration(2);
                assert(distinct.colliderGeneration(3)==versions[i]+1);
                assert(distinct.publishCopyIfCurrent(SpatialWorld(distinct),versions[i]+1));
            }
        });
    }
    for (auto& writer:writers) writer.join();
    // Batch reservations are contiguous even across simultaneous publications.
    std::sort(versions,versions+256);
    for (int i=1;i<256;++i) assert(versions[i]>versions[i-1]+1);
    live.clear();
    assert(live.mutationVersion()==783);
    std::printf("256 pairs %llu\n", (unsigned long long)live.mutationVersion());
}
