// RootSupportRegistry on the same 500-tree population as tests/fledge/forest.cpp.
#include "engine/world/TerraWeavePersistence.h"
#include <cassert>
#include <chrono>
#include <cstdio>
using namespace nemi;
using namespace nemi::terraweave;

static void show(PlantSupportUpdate& out) {
    std::string bytes;
    Archive a(&bytes);
    for(auto& c:out.changed) a(c.id.speciesId,c.id.key,c.support,c.fallen);
    for(auto& f:out.fell) a(f.id.speciesId,f.id.key,f.habit,f.xCm,f.zCm,
        f.plantedHeightCm,f.fallDirectionXPermille,f.fallDirectionZPermille,
        f.supportPermille,f.exposedCm,f.sourceSoilRevision,f.tick);
    assert(a.ok());
    std::printf("%zu %zu %zu %llu\n",out.changed.size(),out.fell.size(),bytes.size(),
        (unsigned long long)fnv1a64(bytes,kFnv64Offset));
}
int main() {
    RootSupportRegistry registry;
    for(int i=499;i>=0;--i) {
        RootAnchor a;
        a.plantKey=i+1;
        a.speciesId=1+i%3;
        a.xCm=i*100;
        a.plantedHeightCm=30;
        registry.upsert(a);
    }
    const SoilHeightSampler ground=[](int64_t x,int64_t)->std::optional<int32_t>{return x%700<350?-470:30;};
    auto first=registry.initialize(ground,3,4);
    show(first);
    auto retry=registry.initialize(ground,4,5);
    assert(retry.changed.empty() && retry.fell.empty());
    const AnchoredPlantId id{1,1};
    assert(registry.find(id)->fallen);
    registry.upsert(registry.find(id)->anchor);
    assert(registry.find(id)->fallen);
    registry.resetFall(id);
    EarthworkChange change;
    change.dirty={180,-1,420,1};
    change.revision=7;
    change.vertices.push_back({});
    auto changed=registry.applyGroundChange([](int64_t,int64_t){return -500;},change,8);
    show(changed);
    auto original=registry.snapshot();
    try {
        registry.applySelectedSupport([](const AnchoredPlant& p) {
            auto state=p.support;
            state.supportPermille=p.anchor.plantKey==499?1001:101;
            return std::optional{state};
        },9,10);
        return 2;
    } catch(const std::invalid_argument&) {}
    assert(registry.find(id)->support==original[0].support);
    try {
        auto corrections=first.changed;
        corrections.push_back(corrections[0]);
        registry.applyAuthoritativeSupportChanges(corrections);
        return 3;
    } catch(const std::invalid_argument&) {}
    registry.applyAuthoritativeSupportChanges(first.changed);
    assert(registry.initialize(ground,10,11).changed.empty());
    // The native v1 root state archive omits the support height.
    auto restored=registry.snapshot();
    std::string bytes;
    Archive out(&bytes);
    for(auto& p:restored) out(p);
    Archive in{bytes};
    for(auto& p:restored) {p={};in(p);}
    assert(in.ok() && restored[0].support.plantedHeightCm==0);
    registry.setSnapshot(restored);
    auto reloaded=registry.initialize(ground,12,13);
    show(reloaded);
    std::vector<long long> elapsed;
    size_t count=0;
    for(int k=0;k<8;++k) {
        const auto start=std::chrono::steady_clock::now();
        for(int i=0;i<32;++i) {
            auto batch=registry.initialize([i](int64_t,int64_t){return i%2?30:-500;},i+1,14+i);
            count+=batch.changed.size();
        }
        auto duration=std::chrono::steady_clock::now()-start;
        if(k)elapsed.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count());
    }
    std::sort(elapsed.begin(),elapsed.end());
    std::printf("%zu changes, 32 passes %lld ns\n",count,elapsed[3]);
    auto live=registry.snapshot();
    elapsed.clear();
    count=0;
    for(int k=0;k<8;++k) {
        const auto start=std::chrono::steady_clock::now();
        for(int i=0;i<32;++i) {
            RootSupportRegistry staged;
            staged.setSnapshot(live,true);
            auto batch=staged.initialize([i](int64_t,int64_t){return i%2?30:-500;},i+1,14+i);
            count+=batch.changed.size();
            if(!batch.changed.empty()) live=staged.snapshot();
        }
        auto duration=std::chrono::steady_clock::now()-start;
        if(k)elapsed.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count());
    }
    std::sort(elapsed.begin(),elapsed.end());
    assert(count==128000 && live.size()==500);
    std::printf("%zu changes, 32 staged %lld ns\n",count,elapsed[3]);
}
