#include "HumanGroom.h"
#include "GroomSelfCollision.h"
#include "GroomSegmentCollision.h"
#include "HumanMaterials.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
using namespace render;
bool good(float3 v){
    return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z) &&
           std::fabs(v.x)<100000.0f&&std::fabs(v.y)<100000.0f&&std::fabs(v.z)<100000.0f;
}
bool good(std::span<const float3> list) {return std::all_of(list.begin(),list.end(),[](float3 v){return good(v);});}

HairContacts contactsOf(const GroomSelfCollisionConfig& c,bool points,bool lines) {
    return {points,lines,std::int32_t(c.maxPairChecks),c.separation,c.response,c.friction,c.bendPreservation};
}
void add(GroomSelfCollisionStats& stats,const HairReport& report) {
    stats.pairChecks+=std::size_t(report.pairs);
    stats.contacts+=std::size_t(report.contacts);
    stats.budgetHit|=report.spent!=0;
}

// One push of strands that stand on their own.
bool push(std::span<GroomGuide> guides,const HairContacts& contacts,GroomSelfCollisionStats& stats,GroomPoints& p) {
    p.reset();
    p.firsts.push_back(0);
    for(const auto& guide:guides) {
        if(guide.position.empty()||guide.position.size()!=guide.previous.size()||guide.position.size()!=guide.rest.size()||
           guide.position.size()>1000000-p.position.size())return false;
        p.position.insert(p.position.end(),guide.position.begin(),guide.position.end());
        p.previous.insert(p.previous.end(),guide.previous.begin(),guide.previous.end());
        p.firsts.push_back(std::int32_t(p.position.size()));
    }
    const ThreadMemory memory;
    const auto report=nemi_fdg_hair_push(contacts,items(std::span(p.firsts)),items(std::span(p.position)),items(std::span(p.previous)));
    add(stats,report);
    if(!report.good)return false;
    for(std::size_t i=0;i<guides.size()&&report.contacts>0;++i) {
        std::copy_n(p.position.begin()+p.firsts[i],guides[i].position.size(),guides[i].position.begin());
        std::copy_n(p.previous.begin()+p.firsts[i],guides[i].previous.size(),guides[i].previous.begin());
    }
    return true;
}
}

bool GroomSelfCollision::validate(const GroomSelfCollisionConfig& c) noexcept {
    return c.separation>=0.001f&&c.separation<=0.1f&&c.response>=0&&c.response<=1&&
        c.maxPairChecks>=1024&&c.maxPairChecks<=2000000&&c.friction>=0&&c.friction<=1&&
        c.bendPreservation>=0&&c.bendPreservation<=1;
}
bool GroomSelfCollision::resolve(std::span<GroomGuide> guides,const GroomSelfCollisionConfig& cfg,
                                 GroomSelfCollisionStats& stats,GroomPoints& workspace) {
    stats={};
    if(!validate(cfg))return false;
    if(!cfg.enabled || cfg.response==0 || guides.size()<2)return true;
    return push(guides,contactsOf(cfg,true,false),stats,workspace);
}
bool GroomSegmentCollision::resolve(std::span<GroomGuide> guides,const GroomSelfCollisionConfig& cfg,
                                    GroomSelfCollisionStats& stats,Workspace& workspace) {
    if(!cfg.segmentEnabled || !cfg.enabled || cfg.response==0 || guides.size()<2)return true;
    if(!GroomSelfCollision::validate(cfg))return false;
    return push(guides,contactsOf(cfg,true,true),stats,workspace);
}

GroomGuideView HumanGroomRuntime::Guides::operator[](std::size_t i) const noexcept {
    const auto& root=groom_->roots_[i];
    const auto& p=groom_->points_;
    const std::size_t count=groom_->segments_+1;
    const auto part=[&](const std::vector<float3>& list){return std::span(list).subspan(i*count,count);};
    return {root.at,root.normal,root.triangle<0?UINT32_MAX:std::uint32_t(root.triangle),root.shares,
            part(p.rest),part(p.position),part(p.previous)};
}

bool HumanGroomRuntime::setCollisionMesh(
        std::span<const render::float3> vertices,
        std::span<const std::uint32_t> triangles) {
    if(vertices.empty()||vertices.size()>16384||
       triangles.empty()||triangles.size()%3||
       triangles.size()>32768*3||!good(vertices))return false;
    const std::size_t count=triangles.size()/3;
    std::vector<CollisionNode> nodes(count*2);
    std::vector<std::int32_t> corners(count*3),ids(count);
    const ThreadMemory memory;
    if(!nemi_fdg_hair_closed(items(vertices),items(triangles)))return false;
    const int made=nemi_fdg_surface_grow(items(std::span(nodes)),items(vertices),items(std::span(corners)),items(std::span(ids)),
                                         items(triangles));
    if(made<=0)return false;
    nodes.resize(std::size_t(made));
    // Stage every allocation before publishing the new collider.
    std::vector<render::float3> points(vertices.begin(),vertices.end());
    std::vector<std::uint32_t> given(triangles.begin(),triangles.end());
    collisionPoints_.swap(points);
    collisionTriangles_.swap(given);
    collisionCorners_.swap(corners);
    collisionIds_.swap(ids);
    collisionNodes_.swap(nodes);
    // Triangle IDs are specific to the old topology. Replacing a collider
    // invalidates old barycentric anchor IDs until explicit reattachment.
    for(auto& root:roots_)root.triangle=-1;
    return true;
}
bool HumanGroomRuntime::holdRoots(std::span<const CollisionNode> nodes,std::span<const render::float3> points,bool attach) {
    return nemi_fdg_hair_hold(items(nodes),items(points),items(std::span(collisionCorners_)),items(std::span(collisionIds_)),
        items(std::span(collisionTriangles_)),attach,items(std::span(roots_)),items(std::span(points_.rest)),
        items(std::span(points_.position)),items(std::span(points_.previous)));
}
bool HumanGroomRuntime::refitCollisionMesh(
        std::span<const render::float3> vertices) {
    if(collisionNodes_.empty()||vertices.size()!=collisionPoints_.size()||!good(vertices))return false;
    const ThreadMemory memory;
    if(!nemi_fdg_hair_bodies(items(vertices),items(std::span(collisionTriangles_))))return false;
    // Stage the boxes, so a bad deformation cannot publish only a part.
    auto nodes=collisionNodes_;
    std::vector<render::float3> points(vertices.begin(),vertices.end());
    nemi_fdg_surface_fit(items(std::span(nodes)),items(vertices),items(std::span(collisionCorners_)),items(std::span(collisionIds_)));
    if(!holdRoots(nodes,vertices,false))return false;
    collisionPoints_.swap(points);
    collisionNodes_.swap(nodes);
    return true;
}
bool HumanGroomRuntime::attachRootsToCollisionMesh() {
    if(collisionNodes_.empty()||roots_.empty())return false;
    const ThreadMemory memory;
    return holdRoots(collisionNodes_,collisionPoints_,true);
}
void HumanGroomRuntime::clearCollisionMesh() noexcept {
    collisionPoints_.clear();
    collisionTriangles_.clear();
    collisionCorners_.clear();
    collisionIds_.clear();
    collisionNodes_.clear();
    for(auto& root:roots_)root.triangle=-1;
}
bool HumanGroomRuntime::setSelfCollision(GroomSelfCollisionConfig config) noexcept {
    if(!GroomSelfCollision::validate(config))return false;
    selfCollision_=config;
    return true;
}
void HumanGroomRuntime::generate(const HumanDNA& dna,GroomQuality quality) {
    generate(dna,quality,GroomShape{});
}
void HumanGroomRuntime::generate(const HumanDNA& dna,GroomQuality quality,const GroomShape& shape) {
    dna.validate();
    if(!shape.valid())throw std::invalid_argument("VIVID groom: invalid shape (unitsPerMeter 0.1..100, card half width 0.5..50 mm)");
    attached_=false;
    cardHalfWidth_=shape.cardHalfWidthMeters*shape.unitsPerMeter;
    const auto& g=dna.groom;
    std::size_t count=std::max<std::size_t>(
        4,std::size_t(std::lround(float(g.guideCount)*
                                 (0.12f+0.88f*g.density))));
    std::size_t segments=g.segments;
    if(quality==GroomQuality::Medium) {
        count=std::max<std::size_t>(4,count/3);
        segments=std::max<std::size_t>(2,segments/2);
    }else if(quality==GroomQuality::Low) {
        count=std::max<std::size_t>(4,count/8);
        segments=std::max<std::size_t>(2,segments/4);
    }
    segments_=segments;
    stiffness_=g.stiffness;
    damping_=g.damping;
    gravity_=g.gravity;
    windStrength_=g.wind;
    const float headScale=dna.anatomy.headScale;
    scalpRadii_={0.72f*dna.anatomy.headWidth*headScale,0.90f*headScale,0.75f*headScale};
    roots_.assign(count,{});
    points_.rest.resize(count*(segments+1));
    points_.firsts.resize(count+1);
    for(std::size_t i=0;i<=count;++i)points_.firsts[i]=std::int32_t(i*(segments+1));
    const HairForm form{value(scalpRadii_),shape.unitsPerMeter,g.lengthMeters,g.curl,g.clump,std::int32_t(segments),shape.drape};
    {
        const ThreadMemory memory;
        nemi_fdg_hair_grow(form,dna.seed,items(std::span(roots_)),items(std::span(points_.rest)));
    }
    points_.position=points_.rest;
    points_.previous=points_.rest;
    lastStepMs_=0;
    selfCollisionStats_={};
}
bool HumanGroomRuntime::stepAttached(float dt,std::span<const render::float3> rest,
        std::size_t points,std::span<const GroomCapsule> contacts) {
    using namespace render;
    if(!std::isfinite(dt)||dt<0||dt>.05f||points<2||points>32||rest.empty()||
       rest.size()%points||rest.size()/points>128||contacts.size()>16)return false;
    for(const auto& c:contacts)
        if(!good(c.a)||!good(c.b)||!std::isfinite(c.radius)||c.radius<=0||c.radius>1)return false;
    for(size_t i=0;i<rest.size();++i)
        if(!good(rest[i])||(i%points && length(rest[i]-rest[i-1])<1e-6f))return false;
    // This mode owns a separate presentation instance. Authored rest points
    // move with the current pose while particles retain inertia in model space.
    const std::size_t count=rest.size()/points;
    const bool anew=!attached_ || roots_.size()!=count || segments_!=points-1;
    if(anew) {
        *this=HumanGroomRuntime{};
        attached_=true;
        segments_=points-1;
        roots_.resize(count);
        for(std::size_t i=0;i<=count;++i)points_.firsts.push_back(std::int32_t(i*points));
        points_.position.resize(rest.size());
        points_.previous.resize(rest.size());
        gravity_=.34f;
        damping_=.21f;
    }
    points_.rest.assign(rest.begin(),rest.end());
    for(size_t i=0;i<count;++i) {
        const auto curve=rest.subspan(i*points,points);
        if(anew||length(roots_[i].at-curve[0])>.12f) {
            std::copy(curve.begin(),curve.end(),points_.position.begin()+std::ptrdiff_t(i*points));
            std::copy(curve.begin(),curve.end(),points_.previous.begin()+std::ptrdiff_t(i*points));
        }
        roots_[i].at=points_.position[i*points]=points_.previous[i*points]=curve[0];
    }
    return integrate(dt,{},contacts);
}

bool HumanGroomRuntime::step(float dt,render::float3 wind) {
    return !attached_ && integrate(dt,wind,{});
}

bool HumanGroomRuntime::integrate(float dt,render::float3 wind,std::span<const GroomCapsule> contacts) {
    if(!std::isfinite(dt)||dt<0||dt>0.05f||!good(wind))return false;
    if(dt==0||roots_.empty())return true;
    const auto start=std::chrono::steady_clock::now();
    const auto& c=selfCollision_;
    const HairForces forces{value(wind),value(scalpRadii_),dt,stiffness_,damping_,gravity_,windStrength_,attached_,
                            contactsOf(c,c.enabled,c.enabled&&c.segmentEnabled)};
    selfCollisionStats_={};
    {
        const SmallMemory memory;
        const auto report=nemi_fdg_hair_step(forces,items(std::span(roots_)),items(std::span(points_.firsts)),items(std::span(points_.rest)),
            items(std::span(points_.position)),items(std::span(points_.previous)),items(contacts),items(std::span(collisionNodes_)),
            items(std::span(collisionPoints_)),items(std::span(collisionCorners_)),items(std::span(collisionIds_)),
            items(std::span(collisionTriangles_)));
        add(selfCollisionStats_,report);
        if(!report.good)return false;
    }
    lastStepMs_=float(std::chrono::duration<double,std::milli>(
        std::chrono::steady_clock::now()-start).count());
    return true;
}
bool HumanGroomRuntime::updateCardVertices(
        std::span<render::ModelVertex> output) const {
    if(roots_.empty()||!segments_||output.size()!=vertexCount())return false;
    const SmallMemory memory;
    nemi_fdg_hair_ribbons(items(std::span(points_.position)),int(segments_),cardHalfWidth_,items(output));
    return true;
}
std::unique_ptr<render::Model> HumanGroomRuntime::makeCardModel(
        const HumanDNA& dna,HumanMaterialQuality quality) const {
    using namespace render;
    dna.validate();
    if(roots_.empty()||segments_==0)return {};
    auto m=std::make_unique<Model>();
    m->path="vivid-groom-"+dna.id;
    m->vertices.resize(vertexCount());
    if(!updateCardVertices(m->vertices))
        throw std::logic_error("VIVID groom card generation failed");
    m->indices.resize(triangleCount()*3);
    {
        const ThreadMemory memory;
        nemi_fdg_hair_triangles(int(roots_.size()),int(segments_),items(std::span(m->indices)));
    }
    m->materials.push_back(humanMaterial(HumanSurface::Hair,dna,quality));
    MeshDef hair;
    hair.name="vivid_groom_cards";
    hair.deformable=true; // never merge/put dynamic groom in static pool
    Primitive prim;
    prim.firstVertex=0;
    prim.vertexCount=std::uint32_t(m->vertices.size());
    prim.firstIndex=0;
    prim.indexCount=std::uint32_t(m->indices.size());
    hair.primitives.push_back(prim);
    m->meshes.push_back(hair);
    Node node;
    node.name="groom";
    node.mesh=0;
    node.runtimeMutable=true;
    m->nodes.push_back(node);
    m->finalize();
    // Model::finalize derives deformability only from skin/morph metadata.
    // A CPU-updated groom is dynamic even when it has no skin joint palette.
    // Restore this explicit dynamic policy AFTER finalize to prevent the
    // general rigid geometry pool from reusing our mutable vertex stream.
    m->meshes[0].deformable=true;
    // The generated stream already has stable normal/tangent/UV/index
    // topology. Do not let auto LOD or material batching rewrite its
    // vertex IDs; the editor updates exactly this dynamic buffer per frame.
    m->uploadPrepared=true;
    return m;
}
std::unique_ptr<render::Model> HumanGroomRuntime::makeCardModel(
        const HumanDNA& dna) const {
    return makeCardModel(dna,HumanMaterialQuality::High);
}
} // namespace nemi::vivid
