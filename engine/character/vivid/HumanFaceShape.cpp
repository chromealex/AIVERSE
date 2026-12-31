#include "HumanFaceShape.h"
#include "HumanPortraitGaze.h"
#if NEMI_VIVID_CONTACT
#include "FaceContact.h"
#endif
#if NEMI_VIVID_AGE
#include "vivid_face.h"
#endif
#include <set>
#include <map>
#include <algorithm>
#include <cmath>
#include <limits>
namespace nemi::vivid {
using namespace render;
bool isPortraitGroom(const Model& m,size_t i){
 if(i>=m.nodes.size() || i>=m.bindWorld.size())return false;
 const auto& g=m.nodes[i];
 const bool lashes=g.name=="Lashes";
 if((!lashes && g.name!="Groom") || g.skin>=0 || g.mesh<0 || g.parent<0 ||
    size_t(g.parent)>=m.nodes.size() || size_t(g.parent)>=m.bindWorld.size())return false;
 const auto& h=m.nodes[g.parent];
 if(h.skin>=0 || h.mesh<0 || h.mesh==g.mesh || m.meshes.at(h.mesh).name!="VividHead")return false;
 const auto& mesh=m.meshes.at(g.mesh);
 if(mesh.name!="VividHead" || mesh.primitives.empty())return false;
 for(const auto& part:mesh.primitives){
  if(part.material<0 || size_t(part.material)>=m.materials.size())return false;
  const auto& name=m.materials[part.material].name;
  if(lashes ? name!="Lashes" : (name!="VIVID_AGE_Chestnut" && name!="VIVID_AGE_Ash"))return false;
 }
 for(int j=0;j<16;++j)if(m.bindWorld[i].m[j]!=m.bindWorld[g.parent].m[j])return false;
 return true;
}

float portraitCatalogMatureWeight() {
#if NEMI_VIVID_AGE
 return float(vivid_age_weight(58,34));
#else
 return 0.f;
#endif
}

namespace {
constexpr AppearanceField fields[]={
 {"width","Ширина лица",-.3f,.3f,0},{"height","Высота лица",-.25f,.25f,0},
 {"orbitalScale","Размер области глаз",-.25f,.25f,0},
 {"lowerFaceHeight","Высота нижней части лица",-.25f,.25f,0},
 {"jawWidth","Ширина челюсти",-.3f,.3f,0},{"chinLength","Длина подбородка",-.2f,.2f,0},
 {"chinForward","Выступ подбородка",-.2f,.2f,0},{"cheekWidth","Ширина скул",-.25f,.25f,0},
 {"cheekForward","Выступ скул",-.15f,.15f,0},{"noseWidth","Ширина носа",-.3f,.3f,0},
 {"noseLength","Длина носа",-.2f,.2f,0},{"noseForward","Выступ носа",-.15f,.15f,0},
 {"mouthWidth","Ширина рта",-.25f,.25f,0},{"mouthHeight","Положение рта",-.12f,.12f,0},
 {"lipVolume","Объём губ",-.1f,.1f,0},{"eyeSpacing","Расстояние между глазами",-.15f,.15f,0},
 {"eyeHeight","Положение глаз",-.12f,.12f,0},{"browHeight","Высота бровей",-.15f,.15f,0},
 {"noseBridge","Переносица",-.045f,.045f,0},{"noseTip","Кончик носа",-.035f,.035f,0},
 {"browForward","Выступ надбровья",-.04f,.04f,0},{"chinWidth","Ширина подбородка",-.18f,.18f,0},
 {"lidOpening","Раскрытие век",-.018f,.018f,0},{"socketDepth","Глубина глазниц",-.035f,.035f,0},
 {"nostrilWidth","Крылья носа",-.2f,.2f,0},{"upperLip","Высота верхней губы",-.018f,.018f,0},
 {"lowerLip","Высота нижней губы",-.018f,.018f,0},
 {"forehead","Форма лба",-.15f,.15f,0},{"earWidth","Положение ушей",-.2f,.2f,0}};
void require(bool ok,const char* message){if(!ok)throw std::invalid_argument(message);}
float number(const Json& j,float lo,float hi){require(j.isNumber()&&std::isfinite(j.toDouble())&&float(j.toDouble())>=lo&&float(j.toDouble())<=hi,"Invalid facial number");return float(j.toDouble());}
float3 vector(const Json& j){require(j.isArray()&&j.size()==3,"Facial landmark requires XYZ");return {number(j[0],-1,2),number(j[1],-1,2),number(j[2],-1,2)};}
Json json(float3 v){auto a=Json::array();for(float f:{v.x,v.y,v.z})a.push(Json::number(double(f),8));return a;}
struct Point {uint32_t vertex;mat4 bind;};
struct Surface {std::vector<Point> points;float3 lo{1e30f,1e30f,1e30f},hi{-1e30f,-1e30f,-1e30f};};
// Use the resolved vertex stream without copying the model or its morph
// tables. All vertices in this selection share the same rigid bind matrix.
struct RigidSelection {
 const std::vector<ModelVertex>& vertices;
 std::vector<uint32_t> ids;
};
// SIMD: exempt — shared indices require first-visit ordering across LODs and skin palettes.
Surface surface(const Model& m,const std::vector<std::string>& names,bool includeLods=false,
                RigidSelection* rigid=nullptr){
 const auto& vertices=rigid?rigid->vertices:m.vertices;
 Surface out;std::set<std::string> found;std::vector<bool> seen(m.vertices.size());
 for(size_t ni=0;ni<m.nodes.size();++ni){const auto& n=m.nodes[ni];if(n.mesh<0)continue;const auto& mesh=m.meshes.at(size_t(n.mesh));if(!names.empty()&&std::find(names.begin(),names.end(),mesh.name)==names.end())continue;found.insert(mesh.name);
  const bool groom=isPortraitGroom(m,ni);
  std::vector<int> levels{n.mesh};if(includeLods)for(const auto& lod:mesh.lods)levels.push_back(lod.mesh);
  for(int level:levels){for(const auto& p:m.meshes.at(size_t(level)).primitives)for(uint32_t ii=0;ii<p.indexCount;++ii){const auto id=m.indices.at(p.firstIndex+ii);if(seen.at(id))continue;seen[id]=true;const auto& v=vertices[id];auto bind=m.bindWorld.at(ni);
   if(n.skin>=0&&!p.jointPalette.empty()){for(auto& x:bind.m)x=0;const auto& skin=m.skins.at(size_t(n.skin));const float total=float(v.weights[0])+v.weights[1]+v.weights[2]+v.weights[3];require(total>0,"Unweighted face vertex");for(int k=0;k<4;++k)if(v.weights[k]){const auto j=p.jointPalette.at(v.joints[k]);auto b=m.bindWorld.at(size_t(skin.joints.at(j)))*skin.inverseBind.at(j);for(int c=0;c<16;++c)bind.m[c]+=b.m[c]*v.weights[k]/total;}}
   // The portrait library stores the skin first. Fitted hair follows edits
   // without changing the frame used to locate the mouth, eyes and nose.
   if(mesh.name!="VividHead" || (!groom && level==n.mesh && &p==&mesh.primitives.front())){
    const auto world=bind.transformPoint(v.pos);
    out.lo=min3(out.lo,world);out.hi=max3(out.hi,world);
   }
   if(rigid)rigid->ids.push_back(id);
   else out.points.push_back({id,bind});
  }}
  // The fitted shirt culls covered skin triangles on unskinned age
  // meshes. Their bind span still defines the normalized sculpt frame.
  // Never put those hidden triangles back into the pick surface.
  if(!groom && n.skin<0 && mesh.name=="VividHead" && !mesh.primitives.empty() &&
     std::find(mesh.morphTargetNames.begin(),mesh.morphTargetNames.end(),"VIVID_AGE_8")!=mesh.morphTargetNames.end()){
   const auto& skin=mesh.primitives.front();
   for(size_t i=0;i<skin.vertexCount;++i){
    const size_t id=skin.firstVertex+i;
    if(seen.at(id))continue;
    const auto world=m.bindWorld.at(ni).transformPoint(vertices.at(id).pos);
    out.lo=min3(out.lo,world);out.hi=max3(out.hi,world);
   }
  }
 }
 for(const auto& name:names)require(found.contains(name),"Selected facial mesh missing");require(rigid?!rigid->ids.empty():!out.points.empty(),"Empty facial surface");return out;
}
float3 normalized(float3 p,const Surface& s){return {(p.x-s.lo.x)/(s.hi.x-s.lo.x),(p.y-s.lo.y)/(s.hi.y-s.lo.y),(p.z-s.lo.z)/(s.hi.z-s.lo.z)};}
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
 require(j["values"].isObject(),"Facial controls must be an object");for(const auto& [key,v]:j["values"].members()){auto f=std::find_if(std::begin(fields),std::end(fields),[&](auto f){return key==f.key;});require(f!=std::end(fields),"Unknown facial control");out.values[key]=number(v,f->min,f->max);}
 require(j["landmarks"].isArray()&&j["landmarks"].size()<=1024,"Too many facial landmarks");for(const auto& l:j["landmarks"].items()){require(l.isObject(),"Invalid facial landmark");for(const auto& [k,v]:l.members())require(k=="from"||k=="to"||k=="radius"||k=="weight","Unknown landmark field");out.landmarks.push_back({vector(l["from"]),vector(l["to"]),number(l["radius"],.01f,1),number(l["weight"],0,1)});}return out;
}
Json HumanFaceShape::toJson() const{auto j=Json::object(),m=Json::array(),v=Json::object(),l=Json::array();j.set("version",Json::number(int64_t(1)));for(auto& n:meshes)m.push(Json::string(n));for(auto& [k,f]:values)v.set(k,Json::number(double(f),8));for(auto& p:landmarks){auto a=Json::object();a.set("from",json(p.from));a.set("to",json(p.to));a.set("radius",Json::number(double(p.radius),8));a.set("weight",Json::number(double(p.weight),8));l.push(a);}j.set("meshes",m);j.set("values",v);j.set("landmarks",l);
 if(!identities.empty()){
  auto weights=Json::object();
  for(const auto& [name,w]:identities)weights.set(name,Json::number(double(w),9));
  j.set("identities",weights);
 }
 return j;}
Json HumanFaceShape::schema(){auto a=Json::array();for(auto f:fields){auto j=Json::object();j.set("key",Json::string(f.key));j.set("label",Json::string(f.label));j.set("min",Json::number(double(f.min)));j.set("max",Json::number(double(f.max)));a.push(j);}return a;}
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
// The generated eye has a recessed iris and a clear, alpha-masked outer
// shell. Project the shell's smooth normal onto the visible iris along the
// local optical axis. Both layers are rigidly attached to the same eye joint.
void projectCornea(const Model& model,const Primitive& part,std::vector<ModelVertex>& vertices) {
 if(size_t(part.firstIndex)+part.indexCount>model.indices.size())return;
 const auto begin=size_t(part.firstVertex),end=begin+part.vertexCount;
 auto shell=[&](size_t i){
  return i>=begin && i<end && vertices[i].uv.x>.9f && vertices[i].uv.y>.9f &&
         vertices[i].nrm.z>.35f;
 };
 struct Triangle {size_t a,b,c;float inv;};
 std::vector<Triangle> triangles;
 for(size_t k=part.firstIndex;k+2<size_t(part.firstIndex)+part.indexCount;k+=3){
  const auto a=model.indices[k],b=model.indices[k+1],c=model.indices[k+2];
  if(!shell(a)||!shell(b)||!shell(c))continue;
  const auto u=vertices[b].pos-vertices[a].pos,v=vertices[c].pos-vertices[a].pos;
  const float det=u.x*v.y-u.y*v.x;
  if(std::abs(det)>1e-12f)triangles.push_back({a,b,c,1.f/det});
 }
 if(triangles.empty())return;
 for(size_t i=begin;i<end;++i){
  auto& p=vertices[i];
  const float x=p.uv.x-.294f,y=p.uv.y-.703f;
  const float r=std::sqrt(x*x+y*y);
  if(r>=.15f || p.nrm.z<=0)continue;
  for(const auto& tri:triangles){
   const auto& a=vertices[tri.a];const auto& b=vertices[tri.b];const auto& c=vertices[tri.c];
   const auto u=b.pos-a.pos,v=c.pos-a.pos,q=p.pos-a.pos;
   const float b1=(q.x*v.y-q.y*v.x)*tri.inv,b2=(u.x*q.y-u.y*q.x)*tri.inv;
   if(b1<0 || b2<0 || b1+b2>1 || q.z>=b1*u.z+b2*v.z)continue;
   const auto outer=normalize(a.nrm*(1-b1-b2)+b.nrm*b1+c.nrm*b2);
   const float t=std::clamp((.15f-r)/.05f,0.f,1.f);
   const auto normal=normalize(p.nrm+(outer-p.nrm)*(t*t*(3-2*t)));
   const float3 axis{p.tangent.x,p.tangent.y,p.tangent.z};
   const auto tangent=axis-normal*dot(axis,normal);
   if(dot(tangent,tangent)>1e-12f){
    const auto unit=normalize(tangent);
    p.tangent={unit.x,unit.y,unit.z,p.tangent.w};
    p.nrm=normal;
   }
   break;
  }
 }
}

std::vector<ModelVertex> blendIdentities(const Model& model,const HumanFaceShape& shape) {
 // Resolve all targets and vertex ranges before publishing a single change.
 std::set<int> levels;
 for(const auto& name:shape.meshes){
  bool found=false;
  for(const auto& node:model.nodes)if(node.mesh>=0){
   const auto& mesh=model.meshes.at(size_t(node.mesh));
   if(mesh.name!=name)continue;
   found=true;
   levels.insert(node.mesh);
   for(const auto& lod:mesh.lods)levels.insert(lod.mesh);
  }
  require(found,"Selected identity mesh missing");
 }
 auto vertices=model.vertices;
 std::vector<bool> touched(vertices.size());
 for(int index:levels){
  const auto& mesh=model.meshes.at(size_t(index));
  std::vector<std::pair<size_t,float>> channels;
  for(const auto& [name,w]:shape.identities){
   const auto& names=mesh.morphTargetNames;
   const auto it=std::find(names.begin(),names.end(),"VIVID_ID_"+name);
   require(it!=names.end(),"Selected mesh lacks requested VIVID identity");
   channels.emplace_back(size_t(it-names.begin()),w);
  }
  for(const auto& [name,w]:shape.ageTargets){
   const auto& names=mesh.morphTargetNames;
   const auto it=std::find(names.begin(),names.end(),name);
   require(it!=names.end() && std::isfinite(w) && w>=(name.starts_with("VIVID_TRANSFER_")?-1.f:0.f) && w<=1,"Invalid age morph");
   channels.emplace_back(size_t(it-names.begin()),w);
  }
  for(const auto& part:mesh.primitives){
   // Index-only LODs and hair fringes share their source vertex span.
   if(part.morphAliasMesh>=0){
    require(levels.contains(part.morphAliasMesh),"Identity alias outside the selected meshes");
    continue;
   }
   require(part.morphTargets>0&&size_t(part.morphTargets)==mesh.morphTargetNames.size()&&
           part.morphDeltas.size()==size_t(part.morphTargets)*part.vertexCount*6,
           "Identity requires resident CPU position and normal deltas");
   for(size_t i=0;i<part.vertexCount;++i){
    const size_t id=size_t(part.firstVertex)+i;
    require(id<vertices.size()&&!touched[id],"Invalid identity vertex range");
    touched[id]=true;
    auto& vertex=vertices[id];
    // The library eye atlas has two diagonally opposed iris islands but one
    // optical centre per draw. Rotate the right island onto the left one.
    // Leave the transparent cornea patch in the top UV corner untouched.
    if(mesh.name=="VividHead" && part.material>=0 && size_t(part.material)<model.materials.size() &&
       model.materials[size_t(part.material)].name=="Eyes" && vertex.pos.x<0 && vertex.uv.y<.6f){
     vertex.uv={1.f-vertex.uv.x,1.f-vertex.uv.y};
    }
    for(const auto& [channel,w]:channels){
     const auto* d=part.morphDeltas.data()+6*(channel*part.vertexCount+i);
     vertex.pos+=float3{d[0],d[1],d[2]}*w;
     vertex.nrm+=float3{d[3],d[4],d[5]}*w;
    }
    require(std::isfinite(dot(vertex.pos,vertex.pos))&&std::isfinite(dot(vertex.nrm,vertex.nrm))&&
            dot(vertex.nrm,vertex.nrm)>1e-12f,"Invalid blended identity");
    vertex.nrm=normalize(vertex.nrm);
    float3 t{vertex.tangent.x,vertex.tangent.y,vertex.tangent.z};
    t=t-vertex.nrm*dot(vertex.nrm,t);
    if(dot(t,t)>1e-12f){t=normalize(t);vertex.tangent={t.x,t.y,t.z,vertex.tangent.w};}
   }
   if(mesh.name=="VividHead" && part.material>=0 && size_t(part.material)<model.materials.size() &&
      model.materials[part.material].name=="Eyes")projectCornea(model,part,vertices);
   if(mesh.name=="VividHead" && part.material>=0 && size_t(part.material)<model.materials.size()){
    const bool measured=!shape.ageTargets.empty() && model.findMaterial("VIVID_AGE_Skin")>=0;
    const bool catalog=model.findMaterial("VIVID_TRANSFER_Skin")>=0;
    const auto& name=model.materials[part.material].name;
    if((measured && (name=="Chestnut" || name=="Ash")) ||
       ((measured || catalog) && (name=="VIVID_AGE_Chestnut" || name=="VIVID_AGE_Ash"))){
     // Both edge normals rotate with the strand. Their ordered cross
     // product recovers the new fibre axis without a tangent morph stream.
     // Flat brow pairs keep their projected bind tangent.
     for(size_t i=0;i+1<part.vertexCount;i+=2){
      auto& left=vertices[size_t(part.firstVertex)+i];
      auto& right=vertices[size_t(part.firstVertex)+i+1];
      if(left.uv.x!=right.uv.x || !(right.uv.y>left.uv.y))continue;
      const auto axis=cross(left.nrm,right.nrm);
      if(dot(axis,axis)<1e-8f)continue;
      const auto dir=normalize(axis);
      left.tangent={dir.x,dir.y,dir.z,left.tangent.w};
      right.tangent={dir.x,dir.y,dir.z,right.tangent.w};
     }
    }
   }
  }
 }
 return vertices;
}
void applyIdentities(Model& model,const HumanFaceShape& shape) {
 model.vertices=blendIdentities(model,shape);
 model.markGeometryChanged();
 model.finalize();
}
}
const HumanFaceShape* portraitSelection(const Model& model,const HumanFaceShape* authored){
 if(authored)return authored;
 static const HumanFaceShape catalog=[] {HumanFaceShape s;s.meshes={"VividHead"};return s;}();
 bool found=false;
 for(size_t i=0;i<model.nodes.size();++i){
  const auto& node=model.nodes[i];
  if(node.mesh<0 || model.meshes.at(size_t(node.mesh)).name!="VividHead" || isPortraitGroom(model,i))continue;
  if(found)return nullptr;
  found=true;
 }
 return found?&catalog:nullptr;
}
HumanFaceShape resolveHumanAge(HumanFaceShape shape,const HumanAppearance* look,const Model* source){
 shape.ageTargets.clear();
#if NEMI_VIVID_AGE
 if(look && !std::isfinite(look->get("portrait.age")))throw std::invalid_argument("Invalid portrait age");
 // Use measured shapes exclusively on heads declaring the complete set.
 // A missing anchor would silently mix two incompatible bind poses.
 bool measured=false,transferred=false;
 if(look && source && shape.isPortraitLibrary())for(const auto& mesh:source->meshes){
  if(mesh.name!="VividHead")continue;
  const auto& names=mesh.morphTargetNames;
  // Catalog deltas are relative to 24. Subtract the interpolated
  // bind at 34 so switching to this asset preserves authored faces.
  for(bool catalog:{false,true}){
   int count=0;
   for(int anchor:{8,catalog?58:24,90}){
    const std::string name=(catalog?"VIVID_TRANSFER_":"VIVID_AGE_")+std::to_string(anchor);
    if(std::find(names.begin(),names.end(),name)==names.end())continue;
    ++count;
    const auto bind=catalog?vivid_age_weight(anchor,34):0.;
    const float w=float(vivid_age_weight(anchor,look->get("portrait.age"))-bind);
    if(w!=0)shape.ageTargets[name]=w;
   }
   require(count==0 || count==3,"Incomplete VIVID age targets");
   if(catalog)transferred=count==3;
   else measured=count==3;
  }
  require(!measured || !transferred,"Ambiguous VIVID age targets");
  break;
 }
 if(look && !measured && !transferred && look->get("portrait.age")!=34.f){
  static constexpr struct {int index;const char* key;} controls[]={
   {0,"jawWidth"},{1,"chinLength"},{2,"cheekWidth"},{3,"cheekForward"},{4,"noseLength"},
   {5,"lipVolume"},{6,"browHeight"},{9,"height"},{10,"width"},{11,"noseWidth"},
   {12,"noseForward"},{13,"lidOpening"},{14,"socketDepth"},{19,"eyeHeight"},
   {23,"lowerFaceHeight"},{24,"mouthWidth"},{25,"noseBridge"},{26,"browForward"},{27,"forehead"},{28,"orbitalScale"}};
  for(auto [channel,key]:controls){
   const auto& field=*std::find_if(std::begin(fields),std::end(fields),[&](auto f){return std::string_view(key)==f.key;});
   auto& value=shape.values[key];
   value=float(vivid_age_control(channel,look->get("portrait.age"),value,field.min,field.max));
  }
  const bool juvenile=shape.isPortraitLibrary() && look->get("portrait.age")<24;
  if(juvenile){
   const auto age=look->get("portrait.age");
   auto& width=shape.values["chinWidth"];
   auto& depth=shape.values["chinForward"];
   width=float(vivid_age_control(33,age,width,-.18,.18));
   depth=float(vivid_age_control(34,age,depth,-.2,.2));
  }
  const float drop=float(vivid_age_control(22,look->get("portrait.age"),0,-.04,.01));
  // Keep authored landmarks intact. Reserve both pressure slots as a pair.
  if(shape.landmarks.size()<=1020)for(float x:{.275f,.725f}){
   const float3 cheek{x,.425f,.83f};
   shape.landmarks.push_back({cheek,cheek+float3{0,drop,0},.225f,1.f});
  }
  if(juvenile && shape.landmarks.size()<=1020){
   // Fade the weights as well as the resulting displacement. A zero
   // offset with full weight would still dilute an overlapping brush.
   const float pad=float(vivid_age_control(31,8,0,0,.03));
   const float weight=float(vivid_age_control(31,look->get("portrait.age"),0,0,.03))/pad;
   for(float x:{.32f,.68f}){
    const float3 lid{x,.536f,.85f};
    shape.landmarks.push_back({lid,lid+float3{0,0,pad},.105f,weight});
   }
  }
  if(juvenile && shape.landmarks.size()<=1020){
   const float volume=float(vivid_age_control(35,8,0,0,.04));
   const float weight=float(vivid_age_control(35,look->get("portrait.age"),0,0,.04))/volume;
   for(float sign:{-1.f,1.f}){
    const float3 cheek{.5f+sign*.275f,.398f,.738f};
    shape.landmarks.push_back({cheek,cheek+float3{sign*volume,0,volume},.205f,weight});
   }
  }
 }
#else
 (void)look; (void)source;
#endif
#if NEMI_VIVID_CONTACT
 if(look && shape.landmarks.size()<=1022)for(bool left:{false,true}){
  const float pressure=look->get(left?"portrait.pressLeft":"portrait.pressRight");
  if(pressure==0)continue;
  appendCheekContact(shape,previewCheek(pressure,left),left,measured?look->get("portrait.age"):0.f);
 }
#endif
 return shape;
}
namespace {
// Both the export path and the transient preview use exactly the same
// displacement, four derivative samples and tangent frame transform.
template<class Visit,class Record>
void deformSurface(std::vector<ModelVertex>& vertices,const Surface& s,
                   const HumanFaceShape& recipe,bool proportions,Visit visit,Record record){
 const auto extent=s.hi-s.lo;
 auto value=[&](const char* key){auto i=recipe.values.find(key);return i==recipe.values.end()?0.f:i->second;};
 // Four field samples per vertex share the same controls and mesh selection.
 const bool portrait=recipe.isPortraitLibrary();
 const float lowerFaceHeight=value("lowerFaceHeight"), orbitalScale=value("orbitalScale"), width=value("width");
 const float jawWidth=value("jawWidth"), cheekWidth=value("cheekWidth"), noseWidth=value("noseWidth");
 const float mouthWidth=value("mouthWidth"), earWidth=value("earWidth"), height=value("height");
 const float chinLength=value("chinLength"), noseLength=value("noseLength"), mouthHeight=value("mouthHeight");
 const float eyeHeight=value("eyeHeight"), browHeight=value("browHeight"), eyeSpacing=value("eyeSpacing");
 const float chinForward=value("chinForward"), cheekForward=value("cheekForward"), noseForward=value("noseForward");
 const float lipVolume=value("lipVolume"), forehead=value("forehead"), noseBridge=value("noseBridge");
 const float browForward=value("browForward"), noseTip=value("noseTip"), chinWidth=value("chinWidth");
 const float lidOpening=value("lidOpening"), socketDepth=value("socketDepth"), nostrilWidth=value("nostrilWidth");
 const float upperLip=value("upperLip"), lowerLip=value("lowerLip");
 auto field=[&](float3 p,bool& touched){const auto q=normalized(p,s);auto r=q;const float x=q.x-.5f,y=q.y;auto bell=[](float v,float c,float w){const float t=(v-c)/w;return std::exp(-t*t);};
  const float front=std::clamp((q.z-.25f)*2,0.f,1.f),face=[&]{const float t=std::clamp((y-.15f)/.30f,0.f,1.f);return t*t*(3-2*t);}(); // smooth neck falloff: no kink above the collar seam
  // Measured age morphs are already applied. A brush alone needs no
  // analytic proportion controls, even on a dense imported groom.
  if(proportions){
   const float jaw=bell(y,.30f,.15f),cheek=bell(y,.55f,.13f),nose=bell(x,0,.12f)*bell(y,.53f,.15f)*front,mouth=bell(x,0,.20f)*bell(y,.37f,.07f)*front,eye=bell(std::abs(x),.19f,.10f)*bell(y,.65f,.10f)*front;
   // Scale below the eyes. Release the chin before reaching the collar.
   const float lower=std::clamp(y/.18f,0.f,1.f);
   const float below=std::max(0.f,.58f-y);
   const float blend=std::min(below/.08f,1.f);
   r.y-=lowerFaceHeight*below*blend*blend*(3-2*blend)
        *lower*lower*(3-2*lower)*std::clamp((q.z-.38f)/.42f,0.f,1.f);
   // Move eyelids and eyes together in the same bind space.
   const float orbit=orbitalScale*front*bell(std::abs(x),.18f,.155f)*bell(y,.58f,.078f);
   r.y+=orbit*(y-.58f);
   r.x+=orbit*.5f*x*(std::abs(x)-.18f)/.18f;
   r.x+=face*x*(width+jawWidth*jaw+cheekWidth*cheek+noseWidth*nose+mouthWidth*mouth+earWidth*bell(std::abs(x),.44f,.10f));
   r.y+=face*((y-.5f)*height-chinLength*bell(y,.23f,.09f)+noseLength*nose+mouthHeight*mouth+eyeHeight*eye+browHeight*bell(y,.74f,.07f)*front);
   r.x+=face*(x<0?-1.f:1.f)*eyeSpacing*eye;
   r.z+=face*(chinForward*bell(y,.23f,.10f)*front+cheekForward*cheek*front+noseForward*nose+lipVolume*mouth+forehead*bell(y,.85f,.13f)*front);
   // Smooth, paired edits in the same normalized bind frame as the brush.
   const float bridge=bell(x,0,.075f)*bell(y,.62f,.085f);
   const float tip=bell(x,0,.085f)*bell(y,.49f,.065f);
   const float ridge=bell(std::abs(x),.18f,.145f)*bell(y,.735f,.065f);
   r.z+=front*face*(noseBridge*bridge+browForward*ridge);
   r.y+=front*face*noseTip*tip;
   r.x+=front*face*x*chinWidth*bell(x,0,.21f)*bell(y,.25f,.085f);
   const float lidY=y-.65f;
   r.y+=front*face*lidOpening*eye*std::tanh(lidY/.035f);
   r.z-=face*socketDepth*eye;
   r.x+=front*face*x*nostrilWidth*bell(y,.47f,.045f)*bell(std::abs(x),.085f,.045f);
   r.y+=mouth*(upperLip*bell(y,.39f,.022f)-lowerLip*bell(y,.34f,.023f));
  }
  float3 displacement{};float weight=0;for(const auto& l:recipe.landmarks){const float d=length(q-l.from)/l.radius;if(d<1){const float w=(1-d)*(1-d)*(1+2*d)*l.weight;displacement+=(l.to-l.from)*w;weight+=w;}}
  // Keep the shared neck boundary fixed even for a large sculpt brush.
  const float brushFalloff=portrait?face:1.f;
  const auto offset=displacement*(brushFalloff/std::max(1.f,weight));
  touched|=offset.x!=0 || offset.y!=0 || offset.z!=0;
  r+=offset;return float3{s.lo.x+r.x*extent.x,s.lo.y+r.y*extent.y,s.lo.z+r.z*extent.z};
 };
 visit([&](uint32_t id,const mat4& bind,const mat4* inverse){
  auto& out=vertices[id];
  const auto v=out;
  bool touched=proportions;
  const auto p=bind.transformPoint(v.pos),q=field(p,touched);
  const float epsilon=extent.y*.0001f;
  mat4 local;
  for(int c=0;c<3;++c){
   const auto axis=bind.transformDir({c==0?1.f:0,c==1?1.f:0,c==2?1.f:0});
   const auto delta=(field(p+axis*epsilon,touched)-q)*(1/epsilon);
   local.at(0,c)=delta.x;local.at(1,c)=delta.y;local.at(2,c)=delta.z;
  }
  // Check all four taps first. A brush just outside the vertex can
  // still change its derivative, hence its normal and morph frame.
  if(!touched)return;
  const auto inv=inverse?*inverse:bind.inverse();
  const auto jacobian=inv*local;
  out.pos=inv.transformPoint(q);
  out.nrm=normalize(jacobian.normalMatrix().transformDir(v.nrm));
  const auto tangent=normalize(jacobian.transformDir({v.tangent.x,v.tangent.y,v.tangent.z}));
  out.tangent={tangent.x,tangent.y,tangent.z,v.tangent.w};
  record(id,jacobian);
 });
}
}

struct HumanFaceBrushPreview::Snapshot {
    std::vector<ModelVertex> neutral;
    HumanFaceShape regions;
    Surface patch;
    mat4 bind,inverse;
    // Keep an overlap vertex once even during a simultaneous grip.
    struct Candidate {uint32_t id,mask;};
    std::vector<Candidate> candidates;
    float3 lo{1e30f,1e30f,1e30f},hi{-1e30f,-1e30f,-1e30f};
};

// GPU-TWIN: exempt — constructs the CPU bind selection for an editor pose.
// SIMD: exempt — indexed points and a variable list of brush supports.
void HumanFaceBrushPreview::capture(const Model& model,const HumanFaceShape& regions){
    require(regions.isPortraitLibrary() && !regions.landmarks.empty() &&
            regions.landmarks.size()<=32 && regions.values.empty(),
            "Expected portrait brush regions");
    (void)HumanFaceShape::fromJson(regions.toJson());
    const mat4* bind=nullptr;
    for(size_t i=0;i<model.nodes.size();++i){
        const auto& node=model.nodes[i];
        if(node.mesh<0)continue;
        require(model.meshes.at(node.mesh).name=="VividHead","Expected standalone head");
        if(isPortraitGroom(model,i))continue;
        require(!bind && node.skin<0,"Preview requires one unskinned portrait");
        bind=&model.bindWorld.at(i);
    }
    require(bind,"Missing portrait mesh");
    auto next=std::make_shared<Snapshot>();
    next->regions=regions;
    next->bind=*bind;
    next->inverse=bind->inverse();
    next->neutral=regions.ageTargets.empty() && regions.identities.empty()
        ?model.vertices:blendIdentities(model,regions);
    RigidSelection selection{next->neutral,{}};
    selection.ids.reserve(model.vertices.size());
    auto& patch=next->patch;
    patch=surface(model,regions.meshes,true,&selection);
    const auto extent=patch.hi-patch.lo;
    require(extent.x>1e-5f&&extent.y>1e-5f&&extent.z>1e-5f,"Degenerate portrait");
    // A vertex outside the brush can still have a derivative tap inside.
    // Enlarge the normalized support by the longest transformed tap.
    float margin=0;
    for(int c=0;c<3;++c){
        const auto d=bind->transformDir({c==0?1.f:0,c==1?1.f:0,c==2?1.f:0})*(extent.y*.0001f);
        margin=std::max(margin,length(float3{d.x/extent.x,d.y/extent.y,d.z/extent.z}));
    }
    for(const auto id:selection.ids){
        const auto world=bind->transformPoint(next->neutral[id].pos);
        next->lo=min3(next->lo,world);
        next->hi=max3(next->hi,world);
        const auto q=normalized(world,patch);
        uint32_t mask=0;
        for(size_t i=0;i<regions.landmarks.size();++i){
            const auto& region=regions.landmarks[i];
            const auto delta=q-region.from;
            const float radius=region.radius+margin+.00001f;
            if(dot(delta,delta)<=radius*radius)mask|=uint32_t(1)<<i;
        }
        if(mask)next->candidates.push_back({id,mask});
    }
    snapshot_=std::move(next);
}

std::pair<float3,float3> HumanFaceBrushPreview::sample(const std::vector<HumanFaceShape::Landmark>& strokes,
                                  std::vector<ModelVertex>& output) const{
    require(bool(snapshot_),"Missing portrait snapshot");
    const auto& snap=*snapshot_;
    auto shape=snap.regions;
    shape.landmarks=strokes;
    (void)HumanFaceShape::fromJson(shape.toJson());
    const auto& regions=snap.regions.landmarks;
    uint32_t active=0;
    for(const auto& l:strokes){
        const auto match=std::find_if(regions.begin(),regions.end(),
            [&](const auto& region){
                return region.radius==l.radius && region.from.x==l.from.x &&
                       region.from.y==l.from.y && region.from.z==l.from.z;
            });
        require(match!=regions.end(),"Brush outside captured regions");
        active|=uint32_t(1)<<(match-regions.begin());
    }
    output=snap.neutral;
    auto lo=snap.lo,hi=snap.hi;
    auto visit=[&](auto apply){
        for(const auto& point:snap.candidates)
            if(point.mask&active)apply(point.id,snap.bind,&snap.inverse);
    };
    if(active)deformSurface(output,snap.patch,shape,false,visit,[&](uint32_t id,const mat4&){
        const auto world=snap.bind.transformPoint(output[id].pos);
        lo=min3(lo,world);
        hi=max3(hi,world);
    });
    return {lo,hi};
}

// GPU-TWIN: exempt — editor recipe application needs the CPU bind mesh for picking and export.
// SIMD: exempt — scattered skin bindings and sparse landmark neighborhoods vary per selected point.
void applyHumanFaceShape(Model& model,const HumanFaceShape& recipe){
 auto checked=HumanFaceShape::fromJson(recipe.toJson());
 checked.ageTargets=recipe.ageTargets;
 if(!checked.identities.empty() || !checked.ageTargets.empty())applyIdentities(model,checked);
 bool active=false;for(const auto& [k,v]:recipe.values)active|=v!=0;
 const bool proportions=active;
 for(const auto& l:recipe.landmarks)active|=l.weight>0&&length(l.to-l.from)>0;if(!active)return;const auto s=surface(model,recipe.meshes,true);const auto extent=s.hi-s.lo;require(extent.x>1e-5f&&extent.y>1e-5f&&extent.z>1e-5f,"Facial mesh has degenerate bounds");
 // surface emits each vertex once, even across primitives and LODs.
 std::vector<mat4> transforms(model.vertices.size());std::vector<bool> changed(model.vertices.size());
 auto visit=[&](auto apply){
  for(const auto& point:s.points)apply(point.vertex,point.bind,nullptr);
 };
 deformSurface(model.vertices,s,recipe,proportions,visit,[&](uint32_t id,const mat4& jacobian){
  transforms[id]=jacobian;changed[id]=true;
 });
 for(auto& mesh:model.meshes)for(auto& p:mesh.primitives)if(p.morphAliasMesh<0)for(int target=0;target<p.morphTargets;++target)for(uint32_t i=0;i<p.vertexCount;++i)if(changed.at(p.firstVertex+i)){const size_t offset=(size_t(target)*p.vertexCount+i)*6;require(offset+6<=p.morphDeltas.size(),"Facial CPU morph deltas missing");auto& d=p.morphDeltas;const auto& t=transforms[p.firstVertex+i];const auto a=t.transformDir({d[offset],d[offset+1],d[offset+2]}),b=t.normalMatrix().transformDir({d[offset+3],d[offset+4],d[offset+5]});d[offset]=a.x;d[offset+1]=a.y;d[offset+2]=a.z;d[offset+3]=b.x;d[offset+4]=b.y;d[offset+5]=b.z;}
 model.markGeometryChanged();model.finalize();
}
HumanFaceShape faceShapeFromScan(const Model& head,const Model& scan,const HumanFaceShape& selection,float maximumDistance,float strength){require(std::isfinite(maximumDistance)&&maximumDistance>0&&maximumDistance<=1&&std::isfinite(strength)&&strength>=0&&strength<=1,"Invalid scan fit limits");(void)HumanFaceShape::fromJson(selection.toJson());const auto h=surface(head,selection.meshes),s=surface(scan,{});const auto extent=h.hi-h.lo;require(extent.x>1e-5f&&extent.y>1e-5f&&extent.z>1e-5f,"Degenerate head bounds");require(s.points.size()<=1000000,"Scan vertex budget exceeded");HumanFaceShape out=selection;out.landmarks.clear();const size_t step=std::max(size_t(1),(h.points.size()+127)/128);
 // Bounded coarse landmark fitting. Sources must already share alignment/units.
 for(size_t i=0;i<h.points.size();i+=step){const auto& point=h.points[i];const auto p=point.bind.transformPoint(head.vertices.at(point.vertex).pos);float best=maximumDistance*maximumDistance;float3 target=p;bool found=false;for(const auto& candidate:s.points){const auto q=candidate.bind.transformPoint(scan.vertices.at(candidate.vertex).pos);const auto d=q-p;const float distance=dot(d,d);if(distance<best){best=distance;target=q;found=true;}}if(found)out.landmarks.push_back({normalized(p,h),normalized(target,h),.18f,strength});}
 require(out.landmarks.size()>=4,"Scan has insufficient nearby correspondences; align it first");return out;
}

HumanFacePickSurface humanFacePickSurface(const Model& m,const HumanFaceShape& selection){
 require(!selection.meshes.empty(),"Select the face meshes first");
 const auto s=surface(m,selection.meshes);const auto extent=s.hi-s.lo;require(extent.x>1e-5f&&extent.y>1e-5f&&extent.z>1e-5f,"Facial mesh has degenerate bounds");
 std::map<uint32_t,float3> world;for(const auto& p:s.points)world.emplace(p.vertex,p.bind.transformPoint(m.vertices.at(p.vertex).pos));
 HumanFacePickSurface out;out.lo=s.lo;out.hi=s.hi;
 for(size_t ni=0;ni<m.nodes.size();++ni){const auto& n=m.nodes[ni];if(n.mesh<0)continue;const auto& mesh=m.meshes.at(size_t(n.mesh));
  if(std::find(selection.meshes.begin(),selection.meshes.end(),mesh.name)==selection.meshes.end())continue;
  for(const auto& p:mesh.primitives)for(uint32_t i=0;i+2<p.indexCount;i+=3){
   const auto a=world.find(m.indices.at(p.firstIndex+i)),b=world.find(m.indices.at(p.firstIndex+i+1)),c=world.find(m.indices.at(p.firstIndex+i+2));
   if(a==world.end()||b==world.end()||c==world.end())continue;
   out.triangles.push_back(a->second);out.triangles.push_back(b->second);out.triangles.push_back(c->second);
  }}
 require(!out.triangles.empty(),"Selected face meshes have no triangles");return out;
}
bool humanFaceUvAt(const Model& m,const HumanFaceShape& selection,const std::vector<std::string>& skinMaterials,float x,float y,float& u,float& v){
 require(!selection.meshes.empty(),"Select the face meshes first");
 const auto s=surface(m,selection.meshes);const auto extent=s.hi-s.lo;require(extent.x>1e-5f&&extent.y>1e-5f&&extent.z>1e-5f,"Facial mesh has degenerate bounds");
 std::set<uint32_t> skin;
 for(const auto& n:m.nodes){if(n.mesh<0)continue;const auto& mesh=m.meshes.at(size_t(n.mesh));
  if(std::find(selection.meshes.begin(),selection.meshes.end(),mesh.name)==selection.meshes.end())continue;
  for(const auto& p:mesh.primitives){
   if(!skinMaterials.empty()){if(p.material<0||size_t(p.material)>=m.materials.size())continue;
    if(std::find(skinMaterials.begin(),skinMaterials.end(),m.materials[size_t(p.material)].name)==skinMaterials.end())continue;}
   for(uint32_t i=0;i<p.vertexCount;++i)skin.insert(p.firstVertex+i);}}
 float best=1e30f;bool found=false;
 for(const auto& point:s.points){
  if(!skin.contains(point.vertex))continue;
  const auto q=normalized(point.bind.transformPoint(m.vertices.at(point.vertex).pos),s);
  const float dx=q.x-x,dy=q.y-y,back=std::max(0.f,.75f-q.z);
  const float score=dx*dx+dy*dy+back*back*.5f;
  if(score<best){best=score;found=true;u=m.vertices[point.vertex].uv.x;v=m.vertices[point.vertex].uv.y;}
 }
 return found;
}
bool raycastHumanFace(const HumanFacePickSurface& s,float3 origin,float3 direction,HumanFaceHit& hit){
 const float dl=length(direction);require(std::isfinite(dl)&&dl>1e-12f&&std::isfinite(origin.x)&&std::isfinite(origin.y)&&std::isfinite(origin.z),"Invalid sculpt ray");
 direction=direction*(1.f/dl);const auto extent=s.hi-s.lo;
 bool found=false;float best=1e30f;float3 bestPoint{},bestNormal{};
 for(size_t i=0;i+2<s.triangles.size();i+=3){
  const float3 a=s.triangles[i],e1=s.triangles[i+1]-a,e2=s.triangles[i+2]-a,q=cross(direction,e2);const float det=dot(e1,q);
  if(std::fabs(det)<1e-12f)continue;const float inv=1.f/det;const float3 t=origin-a;const float u=dot(t,q)*inv;if(u<0||u>1)continue;
  const float3 r=cross(t,e1);const float v=dot(direction,r)*inv;if(v<0||u+v>1)continue;const float d=dot(e2,r)*inv;
  if(d>0&&d<best){best=d;found=true;bestPoint=origin+direction*d;float3 nrm=cross(e1,e2);if(dot(nrm,direction)>0)nrm=nrm*-1.f;bestNormal=nrm;}
 }
 if(!found)return false;
 // Normals transform with the inverse-transpose of the per-axis normalization.
 float3 nn{bestNormal.x*extent.x,bestNormal.y*extent.y,bestNormal.z*extent.z};const float nl=length(nn);
 hit.point={(bestPoint.x-s.lo.x)/extent.x,(bestPoint.y-s.lo.y)/extent.y,(bestPoint.z-s.lo.z)/extent.z};
 hit.normal=nl>1e-12f?nn*(1.f/nl):float3{0,0,1};hit.distance=best;return true;
}
bool raycastHumanFace(const Model& m,const HumanFaceShape& selection,float3 origin,float3 direction,HumanFaceHit& hit){
 return raycastHumanFace(humanFacePickSurface(m,selection),origin,direction,hit);
}
HumanFaceShape::Landmark humanSculptLandmark(const HumanFaceHit& hit,float radius,float strength){
 require(std::isfinite(radius)&&radius>=.01f&&radius<=1&&std::isfinite(strength)&&std::fabs(strength)<=.25f,"Sculpt brush radius 0.01..1, strength -0.25..0.25");
 const auto clamp=[](float3 p){return float3{std::clamp(p.x,-1.f,2.f),std::clamp(p.y,-1.f,2.f),std::clamp(p.z,-1.f,2.f)};};
 return {clamp(hit.point),clamp(hit.point+hit.normal*strength),radius,1.f};
}
}
