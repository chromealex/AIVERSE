#include "engine/view/game/DeformationMesh.h"
#include "engine/game/GameCore.h"
#include "engine/game/ObjectDeformation.h"
#include "engine/game/Components.h"
#include "engine/sim/CommonComponents.h"
#include <cstdio>

using namespace aiverse;
using namespace aiverse::game;

namespace {
void require(bool ok,const char* message){if(!ok)throw std::runtime_error(message);}
void exercise(bool sprite){
    auto rules=Json::parse(R"({"types":{"plate":{"health":{"max":10}}}})");
    auto& t=rules.member("types").member("plate");
    if(sprite)t.set("sprite",Json::parse(R"({"sheet":"plate.png","size":[2,2],"anchor":[0.5,0.5],"deformation":{"box3dMesh":true,"strength":0}})"));
    else t.set("view",Json::parse(R"({"model":"plate.obj","forward":"+x","center":false,"deformation":{"box3dMesh":true,"points":[]}})"));
    const auto map=Json::parse(R"({"size":[8,8],"players":[{"name":"A","team":1}],
        "terrain":{"rows":["........","........","........","........","........","........","........","........"]},
        "entities":[{"type":"plate","owner":1,"pos":[3,3]},{"type":"plate","owner":1,"pos":[6,3]}]})");
    SimConfig cfg;cfg.singleAuthorityPhysics=true;
    Simulation sim(cfg,std::make_unique<GameCore>());
    sim.setup(rules,map);
    auto& w=sim.world();
    Entity e;
    w.each<Unit,Transform>([&](Entity id,Unit& u,Transform& tr){
        u.facing={Real::fromInt(1),Real{},Real{}};
        if(tr.pos.x<Real::fromInt(4))e=id;
    });
    const auto read=[](const std::string&,std::string& data){
        data="v -1 -1 0\nv 1 -1 0\nv 1 1 0\nv -1 1 0\nv 0 0 0\nf 1 2 5\nf 2 3 5\nf 3 4 5\nf 4 1 5\n";
        return true;
    };
    auto existing=sprite?std::make_shared<physics::Scene>():nullptr;
    require(installDeformationMeshes(sim,read,existing),"installation");
    require(!installDeformationMeshes(sim,read),"no duplicate owner");
    auto host=[&]()->const DeformationMeshes&{return *sim.world().resourceConst<DeformationMeshes>();};
    auto scene=host().scene;
    if(existing)require(existing==scene,"existing scene retained");
    auto h=host().body(e);
    require(scene->valid(h)&&scene->bodyCount()==2,"created two separate bodies");
    auto cast=[&](float x,float y){return scene->raycast({x,y,5},{0,0,-4});};
    float y=sprite?.90f:.04f;
    require(cast(3,y).body==h,"original ray");
    sim.step();
    require(host().rebuilds==2,"no rebuild on clean tick");
    DeformationShape shape;shape.columns=10;shape.rows=6;
    DeformationPoint p;
    const auto one=Real::fromInt(1);
    p.x=sprite?one/2:Real{};p.radius=one/2;
    p.dy=sprite?one:Real{};p.dz=sprite?Real{}:-one/2;
    shape.points.push_back(p);
    require(setObjectDeformation(w,e,shape,sprite),"publish");
    sim.step();
    require(host().error.empty()&&host().body(e)==h&&host().rebuilds==3,"stable replacement");
    b3ShapeId id=b3_nullShapeId;
    require(b3Body_GetShapes(scene->native(h),&id,1)==1,"one mesh shape");
    auto mesh=b3Shape_GetMesh(id);
    require(mesh.data->triangleCount==(sprite?120:4),"exact triangle count");
    auto hit=cast(3,y);
    require(sprite?hit.body==physics::kNoBody:hit.body==h&&std::abs(hit.point.z-2.52f)<.001f,"deformed triangle");
    require(cast(3.87f,y).body==h&&cast(6,y).point.z==3.f,"other side and instance");
    auto contactProbe=[&]{
        physics::BodyDesc sphere;
        sphere.shape=physics::ShapeKind::Sphere;sphere.radius=.08f;
        sphere.position={3,y,3.04f};sphere.gravityScale=0;
        auto probe=scene->create(sphere);
        require(scene->valid(probe),"dynamic sphere");
        sim.step();
        if(existing)existing->step();
        bool touched=false;
        for(const auto& event:scene->contactBegins())
            touched|=(event.a==probe&&event.b==h)||(event.b==probe&&event.a==h);
        scene->destroy(probe);
        return touched;
    };
    require(!contactProbe(),"sphere clears dent");
    const auto bytes=sim.serialize();
    require(!scene->replaceMesh(h,{{0,0,0},{1,0,0},{2,0,0}},{0,1,2})&&scene->valid(h),"reject degenerate");
    require(!scene->replaceMesh(h,{{0,0,0},{1,0,0},{0,1,0}},{0,1,4}),"reject invalid indices");
    clearObjectDeformation(w,e);
    sim.step();
    require(cast(3,y).body==h&&std::abs(cast(3,y).point.z-3)<.001f,"restore original");
    require(contactProbe(),"sphere contacts restored triangles");
    std::string error;
    if(!sim.deserialize(bytes,&error))throw std::runtime_error(error);
    require(!scene->valid(h)&&scene->bodyCount()==2,"recreate after restore");
    require(sprite?cast(3,y).body==physics::kNoBody:std::abs(cast(3,y).point.z-2.52f)<.001f,"restored dent");
    shape.byHealth=true;
    require(setObjectDeformation(sim.world(),e,shape,sprite),"health change");
    sim.step();
    require(cast(3,y).body==host().body(e)&&std::abs(cast(3,y).point.z-3)<.001f,"full HP");
    sim.world().get<Unit>(e).hp=Real::fromInt(5);
    sim.step();
    require(sprite?cast(3,y).body==physics::kNoBody:std::abs(cast(3,y).point.z-2.76f)<.001f,"half HP");
    sim.world().get<Unit>(e).flags|=kUnitInHand;
    sim.step();
    require(scene->bodyCount()==1,"remove inactive collider");
    std::printf("PASS Box3D %s triangle count, dynamic contact, HP, query, reset, restore and removal\n",sprite?"sprite":"model");
}
}
int aiverseMain(int,char**){
    try{exercise(false);exercise(true);return 0;}
    catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}
}
