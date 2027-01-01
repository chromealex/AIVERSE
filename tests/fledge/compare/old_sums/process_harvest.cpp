// Standalone native trace and median for process_harvest_test.fdg.
#include "engine/world/TerraWeaveForestHarvestEcs.h"
#include <cassert>
#include <chrono>
#include <cstdio>
using namespace nemi;
using namespace nemi::terraweave;
using Harvest = ForestHarvestResource;
using Authority = TerraWeaveAuthorityResource;
using Lives = ForestEcologyResource;
using Wood = ForestDeadwoodResource;

static void show(const World& world) {
    auto h=*world.resourceConst<Harvest>();
    auto w=*world.resourceConst<Wood>();
    auto e=*world.resourceConst<Lives>();
    std::string bytes;
    Archive a(&bytes);
    a(h,w,e);
    assert(a.ok());
    std::printf("%zu %llu\n",bytes.size(),(unsigned long long)fnv1a64(bytes,kFnv64Offset));
}
int main() {
    World world;
    const AnchoredPlantId tree{9,27}, cosmetic{1,88};
    AnchoredPlant plant;
    plant.anchor.speciesId=tree.speciesId;
    plant.anchor.plantKey=tree.key;
    Authority land;
    land.rooted.push_back(plant);
    Lives e;
    e.lastStepTick=8;
    e.plants.push_back({tree,3,1,1,1,1,false,true});
    Wood w;
    w.logs.push_back({tree,0,0,1,4,50,53,40,300,33,22,true});
    w.totalInitialUnits=53;
    w.microWater.push_back({7,1,-1,3});
    world.setResource<Authority>(land);
    world.setResource<Harvest>(Harvest{});
    world.setResource<Lives>(e);
    world.setResource<Wood>(w);
    show(world);
    const auto cut=harvestNativeForestTree(world,tree,11);
    assert(cut.changed && cut.removedRoot && cut.uprooted && cut.removedEcology && cut.wasRecruited);
    assert(cut.exportedDeadwoodUnits==50 && cut.authoritativeStateRevision==1);
    assert(!harvestNativeForestTree(world,tree,12).changed);
    assert(harvestNativeForestTree(world,cosmetic,13).changed);
    show(world);
    try { restoreHarvestedForestTree(world,tree); return 1; } catch(const std::invalid_argument&) {}
    assert(restoreHarvestedForestTree(world,tree,plant));
    assert(!restoreHarvestedForestTree(world,tree,plant));
    assert(restoreHarvestedForestTree(world,cosmetic));
    assert(world.resourceConst<Authority>()->stateRevision==4);
    assert(world.resourceConst<Wood>()->totalExportedUnits==50 && world.resourceConst<Wood>()->logs.empty());
    show(world);

    World bench;
    bench.setResource<Authority>(Authority{});
    bench.setResource<Harvest>(Harvest{});
    std::vector<long long> elapsed;
    for(int k=0;k<8;++k) {
        const auto start=std::chrono::steady_clock::now();
        for(int i=1;i<=1024;++i) {
            assert(harvestNativeForestTree(bench,cosmetic,i).changed);
            assert(restoreHarvestedForestTree(bench,cosmetic));
        }
        auto duration=std::chrono::steady_clock::now()-start;
        if(k)elapsed.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count());
    }
    std::sort(elapsed.begin(),elapsed.end());
    assert(bench.resourceConst<Authority>()->stateRevision==16384);
    std::printf("1024 pairs %lld ns\n",elapsed[3]);
}
