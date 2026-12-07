#include "engine/buildings/BuildingCirculationEcsScene.h"
#include <iostream>
#include <stdexcept>
using namespace aiverse;
using namespace aiverse::building;
struct TestBody{Vec3 pos{};};
void check(bool v,const char* why){if(!v)throw std::runtime_error(why);}
int main(int argc,char** argv){
    check(argc==2,"fixture");
    auto doc=Json::parseFile(argv[1]);
    BuildingLiftAuthoredCollision::Ids ids;
    uint32_t next=100;
    for(const auto& row:doc["boxes"].items()){
        auto& v=ids[row["id"].str()];
        for(size_t i=0;i<row["boundsMm"].size();++i)v.push_back(next++);
    }
    World ecs;auto actor=ecs.create();ecs.add<TestBody>(actor,TestBody{});
    world::SpatialWorld spatial;
    for(uint32_t i=10000;i<20000;++i)
        check(spatial.add({i,{{Fixed::fromInt(i),20_fx,0_fx},{Fixed::fromInt(i+1),21_fx,1_fx}}}),"background");
    auto unrelated=spatial.colliderGeneration(10000);
    BuildingCirculationEcsScene<TestBody> owner;
    bool blocked=true;unsigned checks=0;
    auto sensor=[&](uint32_t feature,uint32_t floor){check(feature==17&&floor==0,"probe identity");++checks;return blocked;};
    check(!owner.attachAuthored(ecs,spatial,nullptr,doc,17,ids,7,{}),"sensor required");
    check(owner.attachAuthored(ecs,spatial,nullptr,doc,17,ids,7,sensor),"authored ECS scene");
    check(owner.scene().authoredFrame()&&!owner.board(actor,17)&&!owner.scene().doorsOpenAt(17,0),"no unverified boarding");
    check(!owner.attachLandingDoors(spatial,nullptr,{}),"no generated duplicate");
    check(owner.callAuthored(1)&&owner.advance(spatial,nullptr,100).complete&&checks==1,"obstruction interrupts");
    check(owner.scene().host().lifts().at(17).readyAt(0),"still at lower floor");
    blocked=false;
    check(owner.callAuthored(1),"retry");
    for(int i=0;i<100&&!owner.scene().host().lifts().at(17).readyAt(1);++i)
        check(owner.advance(spatial,nullptr,100).complete,"publish tick");
    check(owner.scene().host().lifts().at(17).readyAt(1)&&owner.scene().authoredFrame()&&spatial.colliderGeneration(10000)==unrelated,"arrived with large world");
    BuildingCirculationCheckpoint saved;
    check(owner.captureCheckpoint(saved),"vacant checkpoint");
    std::vector<uint8_t> frame;
    check(!owner.captureServerSnapshot(1,frame),"no incompatible replica");
    owner.detach(spatial,nullptr);
    check(spatial.colliders().size()==10000,"detach preserves unrelated");
    check(owner.attachAuthored(ecs,spatial,nullptr,doc,17,ids,7,sensor,nullptr,&saved),"restore vacant checkpoint");
    check(owner.scene().host().lifts().at(17).readyAt(1),"restore upper");
    auto leaf=ids.at("c-opening-left").front();spatial.remove(leaf);
    check(!owner.advance(spatial,nullptr,100).complete&&!owner.scene().authoredFrame()&&!owner.callAuthored(0),"fault closes publication");
    owner.detach(spatial,nullptr);
    check(spatial.colliders().size()==10000&&ecs.alive(actor),"no unrelated mutation");
    // Restore lower-floor vacant state in a fresh scene, then introduce
    // external geometry intersecting a moving leaf. Failed publication
    // must not change any owned collider generations or foreign geometry.
    BuildingCirculationEcsScene<TestBody> sweptOwner;
    check(sweptOwner.attachAuthored(ecs,spatial,nullptr,doc,17,ids,8,sensor),"sweep scene");
    const auto bounds=spatial.colliders().at(leaf).bounds;
    check(spatial.add({42,bounds}),"foreign blocker");
    const auto foreign=spatial.colliderGeneration(42);
    std::map<uint32_t,uint64_t> generations;
    for(const auto& [node,colliderIds]:ids)
        for(auto id:colliderIds)generations.emplace(id,spatial.colliderGeneration(id));
    check(sweptOwner.callAuthored(1),"sweep trip");
    check(!sweptOwner.advance(spatial,nullptr,100).complete,"swept obstruction rejected");
    check(!sweptOwner.scene().authoredFrame(),"no rejected frame");
    for(const auto& [id,generation]:generations)
        check(spatial.colliderGeneration(id)==generation,"no partial collision publication");
    sweptOwner.detach(spatial,nullptr);
    check(spatial.colliderGeneration(42)==foreign,"foreign geometry preserved");
    spatial.remove(42);
    std::cout<<"PASS existing ECS authored vacant lift, obstruction, checkpoint and fault\n";
}
