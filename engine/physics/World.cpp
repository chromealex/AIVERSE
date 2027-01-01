#include "World.h"
#include "SceneFile.h"
#include "engine/core/Archive.h"
#include "engine/core/Hash.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <stdexcept>

namespace nemi::physics {
namespace {
#if defined(__aarch64__) || defined(_M_ARM64)
constexpr const char* kArchitecture="arm64";
#elif defined(__x86_64__) || defined(_M_X64)
constexpr const char* kArchitecture="x64";
#elif defined(__EMSCRIPTEN__)
constexpr const char* kArchitecture="wasm";
#elif defined(__arm__) || defined(_M_ARM)
constexpr const char* kArchitecture="arm";
#else
constexpr const char* kArchitecture="other";
#endif
constexpr const char* kRevision="box3d:5d6364d7313e185e85e74674649f8e6c2ce50939:float:v1";
void check(bool ok,const std::string& msg){if(!ok)throw JsonError("physics: "+msg);}
bool finite(b3Vec3 v,float limit){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z)&&std::abs(v.x)<=limit&&std::abs(v.y)<=limit&&std::abs(v.z)<=limit;}
std::string abi(){return std::string(kRevision)+":"+kArchitecture+":"+NEMI_PHYSICS_ABI+":"+std::to_string(std::endian::native==std::endian::little)+":"+std::to_string(sizeof(void*))+":"+std::to_string(sizeof(b3BodyDef))+":"+std::to_string(sizeof(b3WorldDef));}
}
World::World(const Json& scene,int workers):scene_(scene),workers_(workers){
    check(workers>=1&&workers<=8,"workers must be 1..8");
#ifdef __EMSCRIPTEN__
    check(workers==1,"web requires one worker");
#endif
    const SceneFile file(scene,true);
    const auto rules=file.rules();
    auto& solver=ecs_.setResource<Box3DBackend>();
    solver.tickRate=rules.tickRate;solver.substeps=rules.substeps;
    auto def=b3DefaultWorldDef();def.workerCount=uint32_t(workers);def.gravity=rules.gravity;
    solver.world=b3CreateWorld(&def);
    try{
        for(auto& f:file.bodies({},size_t(rules.maxBodies),false)){
            Object o;o.id=std::move(f.id);o.shape=std::move(f.form);o.color=f.color;
            auto bd=b3DefaultBodyDef();bd.type=f.motion==0?b3_staticBody:f.motion==1?b3_dynamicBody:b3_kinematicBody;o.dynamic=bd.type==b3_dynamicBody;
            bd.position=f.place;bd.linearVelocity=f.speed;bd.angularVelocity=f.spin;bd.linearDamping=f.slows;bd.angularDamping=f.turnsSlower;
            bd.enableSleep=f.sleeps;bd.isBullet=f.bullet;bd.rotation=f.turn();
            o.body=b3CreateBody(nativeId(),&bd);check(b3Body_IsValid(o.body),"body creation failed");
            auto sd=b3DefaultShapeDef();sd.density=f.density;sd.baseMaterial.friction=f.friction;sd.baseMaterial.restitution=f.bounce;
            sd.isSensor=f.sensor;sd.enableSensorEvents=true;sd.enableContactEvents=true;sd.filter.groupIndex=f.group;
            b3ShapeId shape{};
            if(f.shape==0){o.size=f.size;auto hull=b3MakeBoxHull(o.size.x/2,o.size.y/2,o.size.z/2);shape=b3CreateHullShape(o.body,&sd,&hull.base);}
            else if(f.shape==1){o.size={f.radius,0,0};b3Sphere sphere{{0,0,0},f.radius};shape=b3CreateSphereShape(o.body,&sd,&sphere);}
            else{o.size={f.radius,f.half,0};b3Capsule c{{0,-f.half,0},{0,f.half,0},f.radius};shape=b3CreateCapsuleShape(o.body,&sd,&c);}
            check(b3Shape_IsValid(shape),"shape creation failed");
            const auto entity=ecs_.create();
            ecs_.add<RigidBody>(entity,std::move(o));
            ecs_.add<Collider>(entity,shape);
        }
        // Joints up to the first one without two bodies: what is wrong before it is told first.
        std::vector<SceneFile::Ends> ends;std::vector<JointInfo> infos;
        const auto held=file.held();
        for(const auto& [first,second]:held){auto* a=find(first);auto* b=find(second);if(!a||!b||a==b)break;
            ends.push_back({a->body,b->body});infos.push_back({{},size_t(a-objects().data()),size_t(b-objects().data())});}
        const auto rows=file.joints(ends);
        for(size_t i=0;i<rows.size();++i){auto& info=infos[i];
            check(b3Joint_IsValid(createJoint(nativeId(),rows[i],ends[i],info)),"invalid "+info.kind+" joint");
            const auto entity=ecs_.create();
            ecs_.add<Joint>(entity,bodyEntity(info.a),bodyEntity(info.b));
            ecs_.add<JointInfo>(entity,std::move(info));
        }
        check(ends.size()==held.size(),"invalid joint bodies");
    }catch(...){release();throw;}
}
World::~World(){release();}
void World::release(){
    auto& solver=*ecs_.resource<Box3DBackend>();
    if(restored_){b3DestroyPlayer(restored_);restored_=nullptr;}
    else if(b3World_IsValid(solver.world))b3DestroyWorld(solver.world);
    solver.world={};
}
void World::step(){
    auto& solver=*ecs_.resource<Box3DBackend>();
    b3World_Step(solver.world,1.0f/float(solver.tickRate),solver.substeps);
    ++solver.tick;
}
float World::jointValue(size_t index)const{
    const auto entity=jointEntity(index);
    const auto* link=ecs_.tryGetConst<Joint>(entity);
    if(!link)return 0;
    return physics::jointValue(*ecs_.tryGetConst<JointInfo>(entity),ecs_.tryGetConst<RigidBody>(link->a)->body,ecs_.tryGetConst<RigidBody>(link->b)->body);
}
const Object* World::find(const std::string& id)const{for(const auto& o:objects())if(o.id==id)return &o;return nullptr;}
bool World::impulse(const std::string& id,b3Vec3 impulse){auto* o=find(id);if(!o||!o->dynamic||!finite(impulse,1000000))return false;b3Body_ApplyLinearImpulseToCenter(o->body,impulse,true);return true;}
uint64_t World::trajectoryHash()const{Hasher h;h.u64(backend().tick);auto f=[&](float x){h.u32(std::bit_cast<uint32_t>(x));};for(auto& o:objects()){h.str(o.id);auto p=b3Body_GetPosition(o.body);auto q=b3Body_GetRotation(o.body);auto v=b3Body_GetLinearVelocity(o.body);auto w=b3Body_GetAngularVelocity(o.body);f(p.x);f(p.y);f(p.z);f(q.v.x);f(q.v.y);f(q.v.z);f(q.s);f(v.x);f(v.y);f(v.z);f(w.x);f(w.y);f(w.z);h.u32(b3Body_IsAwake(o.body));}return h.value();}
std::string World::save()const{
    auto* rec=b3CreateRecording(0);b3World_StartRecording(nativeId(),rec);b3World_StopRecording(nativeId());
    std::string data(reinterpret_cast<const char*>(b3Recording_GetData(rec)),size_t(b3Recording_GetSize(rec)));b3DestroyRecording(rec);
    std::string bytes;Archive a(&bytes);uint32_t magic=0x50425641,version=1;auto tag=abi(),definition=scene_.dump(-1);auto tick=backend().tick;Hasher h;h.str(tag);h.str(definition);h.u64(tick);h.str(data);auto hash=h.value();a(magic,version,tag,definition,tick,data,hash);return bytes;
}
bool World::restore(const std::string& bytes,std::string* error){
    auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(bytes.size()>64*1024*1024)return fail("physics snapshot too large");
    Archive a(bytes);uint32_t magic=0,version=0;std::string tag,definition,data;uint64_t tick=0,hash=0;a(magic,version,tag,definition,tick,data,hash);
    if(!a.ok()||a.remaining()||magic!=0x50425641||version!=1||tag!=abi()||definition!=scene_.dump(-1))return fail("incompatible physics snapshot");
    Hasher h;h.str(tag);h.str(definition);h.u64(tick);h.str(data);if(hash!=h.value()||data.empty())return fail("corrupt physics snapshot");
    struct Binding { b3BodyId body; b3ShapeId shape; };
    std::vector<Binding> bindings(objects().size());
    auto* player=b3CreatePlayer(data.data(),int(data.size()),workers_);if(!player)return fail("Box3D rejected physics snapshot");
    if(b3RecPlayer_GetBodyCount(player)!=int(objects().size())){b3DestroyPlayer(player);return fail("physics body manifest changed");}
    // Validate every replacement handle before releasing the live solver.
    for(size_t i=0;i<objects().size();++i){
        auto& binding=bindings[i];
        binding.body=b3RecPlayer_GetBodyId(player,int(i));
        if(!b3Body_IsValid(binding.body)||b3Body_GetShapeCount(binding.body)!=1||
           b3Body_GetShapes(binding.body,&binding.shape,1)!=1||!b3Shape_IsValid(binding.shape)){
            b3DestroyPlayer(player);
            return fail("invalid restored body or shape count");
        }
    }
    release();
    restored_=player;
    auto& solver=*ecs_.resource<Box3DBackend>();
    solver.world=b3RecPlayer_GetWorldId(player);
    solver.tick=tick;
    for(size_t i=0;i<objects().size();++i){
        const auto e=bodyEntity(i);
        ecs_.get<RigidBody>(e).body=bindings[i].body;
        ecs_.get<Collider>(e).shape=bindings[i].shape;
    }
    if(error)error->clear();
    return true;
}
}
