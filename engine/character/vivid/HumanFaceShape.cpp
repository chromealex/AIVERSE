// Checks of the settings and the way to engine/fledge/face_form.fdg, which has the controls and changes the face.
#include "HumanFaceShape.h"
#include "engine/fledge/Call.h"
#include <set>
#include <map>
#include <algorithm>
#include <cmath>
namespace nemi::vivid {
using namespace render;
using namespace fledge::detail;
namespace {
const std::vector<AppearanceField>& fields() {
    static const std::vector<AppearanceField> list=[] {
        const ThreadMemory memory;
        const auto names=texts(nemi_fdg_face_controls());
        const auto ranges=nemi_fdg_face_ranges();
        std::vector<AppearanceField> out;
        for(size_t i=0;i<size_t(ranges.len);++i)out.push_back({names[2*i],names[2*i+1],ranges.ptr[i].low,ranges.ptr[i].high,0});
        return out;
    }();
    return list;
}
void require(bool ok,const char* message){if(!ok)throw std::invalid_argument(message);}
float number(const Json& j,float lo,float hi){require(j.isNumber()&&std::isfinite(j.toDouble())&&float(j.toDouble())>=lo&&float(j.toDouble())<=hi,"Invalid facial number");return float(j.toDouble());}
float3 vector(const Json& j){require(j.isArray()&&j.size()==3,"Facial landmark requires XYZ");return {number(j[0],-1,2),number(j[1],-1,2),number(j[2],-1,2)};}
Json json(float3 v){auto a=Json::array();for(float f:{v.x,v.y,v.z})a.push(Json::number(double(f),8));return a;}
void check(int fault) { // the numbers of face_form.fdg
    switch(fault) {
        case 0: return;
        case 1: throw std::invalid_argument("Unweighted face vertex");
        case 2: throw std::out_of_range("Facial mesh refers to a missing vertex or joint");
        case 3: throw std::invalid_argument("Empty facial surface");
        case 4: throw std::invalid_argument("Facial mesh has degenerate bounds");
        default: throw std::invalid_argument("Scan vertex budget exceeded");
    }
}
// The triangles of the selected meshes (all without names) and the matrices that put them into the world.
struct Surface {
    std::vector<FaceSpan> spans;
    std::vector<mat4> spots;
    Surface(const Model& m,const std::vector<std::string>& names,bool includeLods=false) {
        require(m.vertices.size()<=kMost&&m.indices.size()<=kMost,"Facial mesh too large");
        std::set<std::string> found;
        for(size_t ni=0;ni<m.nodes.size();++ni) {
            const auto& n=m.nodes[ni];
            if(n.mesh<0)continue;
            const auto& mesh=m.meshes.at(size_t(n.mesh));
            if(!names.empty()&&std::find(names.begin(),names.end(),mesh.name)==names.end())continue;
            found.insert(mesh.name);
            std::vector<int> levels{n.mesh};
            if(includeLods)for(const auto& lod:mesh.lods)levels.push_back(lod.mesh);
            for(int level:levels)for(const auto& p:m.meshes.at(size_t(level)).primitives) {
                FaceSpan span{};
                span.first=int(p.firstIndex);
                span.count=int(p.indexCount);
                span.spot=int(spots.size());
                // The portrait library stores the skin first. Fitted hair follows edits
                // without changing the frame used to locate the mouth, eyes and nose.
                span.box=mesh.name!="VividHead"||(level==n.mesh&&&p==&mesh.primitives.front());
                if(n.skin>=0&&!p.jointPalette.empty()) {
                    const auto& skin=m.skins.at(size_t(n.skin));
                    span.joints=int(p.jointPalette.size());
                    for(const auto j:p.jointPalette)spots.push_back(m.bindWorld.at(size_t(skin.joints.at(j)))*skin.inverseBind.at(j));
                } else spots.push_back(m.bindWorld.at(ni));
                spans.push_back(span);
            }
        }
        for(const auto& name:names)require(found.contains(name),"Selected facial mesh missing");
        require(!spans.empty(),"Empty facial surface");
    }
};
Items ways(std::span<const float> deltas){return {const_cast<float*>(deltas.data()),deltas.size()/6,24};} // position, normal
Items corners(const Model& m){return items(std::span(m.indices));}
Items vertices(const Model& m){return items(std::span(m.vertices));}
bool eyes(const Model& m,const MeshDef& mesh,const Primitive& part) {
    return mesh.name=="VividHead"&&part.material>=0&&size_t(part.material)<m.materials.size()&&m.materials[size_t(part.material)].name=="Eyes";
}
}
HumanFaceShape HumanFaceShape::fromJson(const Json& j){require(j.isObject()&&j["version"].isNumber()&&j["version"].toDouble()==1,"Face shape version must be 1");for(const auto& [k,v]:j.members())require(k=="version"||k=="meshes"||k=="values"||k=="landmarks"||k=="identities","Unknown face shape field");HumanFaceShape out;
 require(j["meshes"].isArray()&&j["meshes"].size()>0&&j["meshes"].size()<=16,"Select 1..16 facial meshes");std::set<std::string> unique;
 for(const auto& n:j["meshes"].items()){require(n.isString()&&!n.str().empty()&&n.str().size()<=256&&unique.insert(n.str()).second,"Invalid face mesh name");out.meshes.push_back(n.str());}
 if(j.has("identities")){
  const auto& weights=j["identities"];
  require(weights.isObject()&&weights.size()<=8,"Expected up to eight identity targets");
  double total=0;
  for(const auto& [key,v]:weights.members()){
   require(!key.empty()&&key.size()<=48&&key.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")==std::string::npos,
           "Invalid identity target");
   const auto w=number(v,0,1);
   if(w>0)out.identities[key]=w;
   total+=w;
  }
  require(total<=1.000001,"Identity weights exceed one");
 }
 require(j["values"].isObject(),"Facial controls must be an object");for(const auto& [key,v]:j["values"].members()){const auto f=std::find_if(fields().begin(),fields().end(),[&](const auto& f){return key==f.key;});require(f!=fields().end(),"Unknown facial control");out.values[key]=number(v,f->min,f->max);}
 require(j["landmarks"].isArray()&&j["landmarks"].size()<=1024,"Too many facial landmarks");for(const auto& l:j["landmarks"].items()){require(l.isObject(),"Invalid facial landmark");for(const auto& [k,v]:l.members())require(k=="from"||k=="to"||k=="radius"||k=="weight","Unknown landmark field");out.landmarks.push_back({vector(l["from"]),vector(l["to"]),number(l["radius"],.01f,1),number(l["weight"],0,1)});}return out;
}
Json HumanFaceShape::toJson() const{auto j=Json::object(),m=Json::array(),v=Json::object(),l=Json::array();j.set("version",Json::number(int64_t(1)));for(auto& n:meshes)m.push(Json::string(n));for(auto& [k,f]:values)v.set(k,Json::number(double(f),8));for(auto& p:landmarks){auto a=Json::object();a.set("from",json(p.from));a.set("to",json(p.to));a.set("radius",Json::number(double(p.radius),8));a.set("weight",Json::number(double(p.weight),8));l.push(a);}j.set("meshes",m);j.set("values",v);j.set("landmarks",l);
 if(!identities.empty()){
  auto weights=Json::object();
  for(const auto& [name,w]:identities)weights.set(name,Json::number(double(w),9));
  j.set("identities",weights);
 }
 return j;}
Json HumanFaceShape::schema(){auto a=Json::array();for(const auto& f:fields()){auto j=Json::object();j.set("key",Json::string(f.key));j.set("label",Json::string(f.label));j.set("min",Json::number(double(f.min)));j.set("max",Json::number(double(f.max)));a.push(j);}return a;}
HumanLookPreset HumanLookPreset::read(const Json& doc) {
    HumanLookPreset preset;
    if(doc["version"].isNumber() && doc["version"].toDouble()==2) {
        require(doc.isObject() && doc.members().size()==4 && doc.has("face") &&
                doc.has("look") && doc["modelGuid"].isString(),"Invalid model preset");
        preset.modelGuid=doc.getStr("modelGuid");
        require(preset.modelGuid.size()==32 &&
                preset.modelGuid.find_first_not_of("0123456789abcdefABCDEF")==std::string::npos,
                "Invalid preset model GUID");
        preset.face=doc["face"];
        if(!preset.face.isNull()) (void)HumanFaceShape::fromJson(preset.face);
        preset.look=doc["look"];
    } else preset.look=doc;
    const auto appearance=HumanAppearance::fromJson(preset.look);
    for(const auto& [material,role]:appearance.materials)
        if(preset.look["materials"].getStr(material)!=role)
            preset.look.member("materials").set(material,Json::string(role));
    return preset;
}
Json HumanLookPreset::document() const {
    if(modelGuid.empty()) {
        require(face.isNull(),"Face requires a source model");
        return look;
    }
    auto doc=Json::object();
    doc.set("version",Json::number(int64_t(2)));
    doc.set("look",look);
    doc.set("modelGuid",Json::string(modelGuid));
    doc.set("face",face);
    return doc;
}
Json HumanLookPreset::result(const std::string& name) const {
    auto out=Json::object();
    out.set("name",Json::string(name));
    out.set("look",look);
    if(!modelGuid.empty()) {
        out.set("modelGuid",Json::string(modelGuid));
        out.set("face",face);
    }
    return out;
}
namespace {
void applyIdentities(Model& model,const HumanFaceShape& shape) {
    // Resolve all targets and vertex ranges before publishing a single change.
    std::set<int> levels;
    for(const auto& name:shape.meshes) {
        bool found=false;
        for(const auto& node:model.nodes)if(node.mesh>=0) {
            const auto& mesh=model.meshes.at(size_t(node.mesh));
            if(mesh.name!=name)continue;
            found=true;
            levels.insert(node.mesh);
            for(const auto& lod:mesh.lods)levels.insert(lod.mesh);
        }
        require(found,"Selected identity mesh missing");
    }
    const ThreadMemory memory;
    auto next=model.vertices;
    std::vector<uint8_t> taken(next.size());
    for(int index:levels) {
        const auto& mesh=model.meshes.at(size_t(index));
        std::vector<int32_t> channels;
        std::vector<float> weights;
        for(const auto& [name,w]:shape.identities) {
            const auto& names=mesh.morphTargetNames;
            const auto it=std::find(names.begin(),names.end(),"VIVID_ID_"+name);
            require(it!=names.end(),"Selected mesh lacks requested VIVID identity");
            channels.push_back(int32_t(it-names.begin()));
            weights.push_back(w);
        }
        for(const auto& part:mesh.primitives) {
            // Index-only LODs and hair fringes share their source vertex span.
            if(part.morphAliasMesh>=0) {
                require(levels.contains(part.morphAliasMesh),"Identity alias outside the selected meshes");
                continue;
            }
            require(part.morphTargets>0&&size_t(part.morphTargets)==mesh.morphTargetNames.size()&&
                    part.morphDeltas.size()==size_t(part.morphTargets)*part.vertexCount*6&&part.morphDeltas.size()<=kMost,
                    "Identity requires resident CPU position and normal deltas");
            require(size_t(part.firstVertex)+part.vertexCount<=next.size(),"Invalid identity vertex range");
            require(nemi_fdg_face_blend(items(std::span(next)),int(part.firstVertex),int(part.vertexCount),items(std::span(channels)),view(weights),
                                        ways(part.morphDeltas),items(std::span(taken)),eyes(model,mesh,part)),"Invalid blended identity");
            if(eyes(model,mesh,part))
                nemi_fdg_face_cornea(items(std::span(next)),corners(model),int(part.firstIndex),int(part.indexCount),int(part.firstVertex),int(part.vertexCount));
        }
    }
    model.vertices.swap(next);
    model.markGeometryChanged();
    model.finalize();
}
FaceMove move(const HumanFaceShape::Landmark& l) {
    FaceMove out{};
    out.from=value(l.from);
    out.by=value(l.to-l.from);
    out.radius=l.radius;
    out.weight=l.weight;
    return out;
}
}
void applyHumanFaceShape(Model& model,const HumanFaceShape& recipe) {
    const auto checked=HumanFaceShape::fromJson(recipe.toJson());
    if(!checked.identities.empty())applyIdentities(model,checked);
    bool active=false;
    std::vector<float> values;
    std::vector<FaceMove> moves;
    for(const auto& f:fields()) {
        const auto found=recipe.values.find(f.key);
        values.push_back(found==recipe.values.end()?0.f:found->second);
        active|=values.back()!=0;
    }
    for(const auto& l:recipe.landmarks) {
        active|=l.weight>0&&length(l.to-l.from)>0;
        moves.push_back(move(l));
    }
    if(!active)return;
    const Surface s(model,recipe.meshes,true);
    for(const auto& mesh:model.meshes)for(const auto& p:mesh.primitives)
        if(p.morphAliasMesh<0&&p.morphTargets>0)
            require(p.morphDeltas.size()>=size_t(p.morphTargets)*p.vertexCount*6&&size_t(p.firstVertex)+p.vertexCount<=model.vertices.size()&&
                    p.morphDeltas.size()<=kMost,"Facial CPU morph deltas missing");
    const ThreadMemory memory;
    std::vector<FaceTurn> turns(model.vertices.size());
    check(nemi_fdg_face_form(vertices(model),corners(model),items(std::span(s.spans)),items(std::span(s.spots)),view(values),items(std::span(moves)),
                             checked.isPortraitLibrary(),items(std::span(turns))));
    for(auto& mesh:model.meshes)for(auto& p:mesh.primitives)
        if(p.morphAliasMesh<0&&p.morphTargets>0&&p.vertexCount>0)
            nemi_fdg_face_form_targets(items(std::span(turns)),int(p.firstVertex),int(p.vertexCount),
                                       ways(std::span(p.morphDeltas).first(size_t(p.morphTargets)*p.vertexCount*6)));
    model.markGeometryChanged();
    model.finalize();
}
HumanFaceShape faceShapeFromScan(const Model& head,const Model& scan,const HumanFaceShape& selection,float maximumDistance,float strength) {
    require(std::isfinite(maximumDistance)&&maximumDistance>0&&maximumDistance<=1&&std::isfinite(strength)&&strength>=0&&strength<=1,"Invalid scan fit limits");
    (void)HumanFaceShape::fromJson(selection.toJson());
    const Surface h(head,selection.meshes),s(scan,{});
    HumanFaceShape out=selection;
    out.landmarks.clear();
    const ThreadMemory memory;
    // Bounded coarse landmark fitting. Sources must already share alignment/units.
    int32_t fault=0;
    const auto found=nemi_fdg_face_fit(vertices(head),corners(head),items(std::span(h.spans)),items(std::span(h.spots)),vertices(scan),corners(scan),
                                       items(std::span(s.spans)),items(std::span(s.spots)),maximumDistance,items(std::span(&fault,1)));
    check(fault);
    for(int64_t i=0;i<found.len;++i)out.landmarks.push_back({value(found.ptr[i].from),value(found.ptr[i].to),.18f,strength});
    require(out.landmarks.size()>=4,"Scan has insufficient nearby correspondences; align it first");
    return out;
}
HumanFacePickSurface humanFacePickSurface(const Model& m,const HumanFaceShape& selection) {
    require(!selection.meshes.empty(),"Select the face meshes first");
    const Surface s(m,selection.meshes);
    HumanFacePickSurface out;
    const ThreadMemory memory;
    int32_t fault=0;
    float3 box[2];
    out.triangles=copiedAs<float3>(nemi_fdg_face_board(vertices(m),corners(m),items(std::span(s.spans)),items(std::span(s.spots)),items(std::span(box)),
                                                      items(std::span(&fault,1))));
    check(fault);
    out.lo=box[0];
    out.hi=box[1];
    require(!out.triangles.empty(),"Selected face meshes have no triangles");
    return out;
}
bool humanFaceUvAt(const Model& m,const HumanFaceShape& selection,const std::vector<std::string>& skinMaterials,float x,float y,float& u,float& v) {
    require(!selection.meshes.empty(),"Select the face meshes first");
    const Surface s(m,selection.meshes);
    std::vector<uint8_t> skin(m.vertices.size());
    for(const auto& n:m.nodes) {
        if(n.mesh<0)continue;
        const auto& mesh=m.meshes.at(size_t(n.mesh));
        if(std::find(selection.meshes.begin(),selection.meshes.end(),mesh.name)==selection.meshes.end())continue;
        for(const auto& p:mesh.primitives) {
            if(!skinMaterials.empty()) {
                if(p.material<0||size_t(p.material)>=m.materials.size())continue;
                if(std::find(skinMaterials.begin(),skinMaterials.end(),m.materials[size_t(p.material)].name)==skinMaterials.end())continue;
            }
            for(size_t i=p.firstVertex;i<std::min(skin.size(),size_t(p.firstVertex)+p.vertexCount);++i)skin[i]=1;
        }
    }
    const ThreadMemory memory;
    const int found=nemi_fdg_face_skin_at(vertices(m),corners(m),items(std::span(s.spans)),items(std::span(s.spots)),items(std::span(skin)),x,y);
    if(found<0) {
        check(-1-found);
        return false;
    }
    u=m.vertices[size_t(found)].uv.x;
    v=m.vertices[size_t(found)].uv.y;
    return true;
}
bool raycastHumanFace(const HumanFacePickSurface& s,float3 origin,float3 direction,HumanFaceHit& hit) {
    const float dl=length(direction);
    require(std::isfinite(dl)&&dl>1e-12f&&std::isfinite(origin.x)&&std::isfinite(origin.y)&&std::isfinite(origin.z),"Invalid sculpt ray");
    const SmallMemory memory;
    const auto touch=nemi_fdg_face_touch(Items{const_cast<float3*>(s.triangles.data()),s.triangles.size()/3,36},value(s.lo),value(s.hi),value(origin),value(direction));
    if(!touch.found)return false;
    hit={value(touch.point),value(touch.normal),touch.distance};
    return true;
}
bool raycastHumanFace(const Model& m,const HumanFaceShape& selection,float3 origin,float3 direction,HumanFaceHit& hit) {
    return raycastHumanFace(humanFacePickSurface(m,selection),origin,direction,hit);
}
HumanFaceShape::Landmark humanSculptLandmark(const HumanFaceHit& hit,float radius,float strength){
 require(std::isfinite(radius)&&radius>=.01f&&radius<=1&&std::isfinite(strength)&&std::fabs(strength)<=.25f,"Sculpt brush radius 0.01..1, strength -0.25..0.25");
 const auto clamp=[](float3 p){return float3{std::clamp(p.x,-1.f,2.f),std::clamp(p.y,-1.f,2.f),std::clamp(p.z,-1.f,2.f)};};
 return {clamp(hit.point),clamp(hit.point+hit.normal*strength),radius,1.f};
}
}
