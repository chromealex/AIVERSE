#include "HumanAppearance.h"
#include "engine/fledge/Call.h"
#include "engine/render/Subsurface.h"
#include "engine/render/graph/ShaderGraph.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <unordered_map>

namespace nemi::vivid {
using namespace fledge::detail;

const std::vector<AppearanceField>& appearanceFields() {
    static const std::vector<AppearanceField> fields=[] {
        const ThreadMemory memory;
        const auto words=texts(nemi_fdg_look_texts());
        const auto ranges=nemi_fdg_look_ranges();
        std::vector<AppearanceField> out;
        for(std::size_t i=0;i<std::size_t(ranges.len);++i)
            out.push_back({words[i*2],words[i*2+1],ranges.ptr[i].low,ranges.ptr[i].high,ranges.ptr[i].usual});
        return out;
    }();
    return fields;
}
std::string strandRole(const std::string& name) {
    const ThreadMemory memory;
    return text(nemi_fdg_look_strand_role(given(name)));
}

float HumanAppearance::get(const std::string& key) const {
    if(auto it=values.find(key);it!=values.end())return it->second;
    for(const auto& f:appearanceFields())if(key==f.key)return f.initial;
    throw std::invalid_argument("Unknown appearance control: "+key);
}
std::vector<float> HumanAppearance::all() const {
    static const std::unordered_map<std::string,std::size_t> places=[] {
        std::unordered_map<std::string,std::size_t> out;
        for(const auto& f:appearanceFields())out.emplace(f.key,out.size());
        return out;
    }();
    static const std::vector<float> usual=[] {
        std::vector<float> out;
        for(const auto& f:appearanceFields())out.push_back(f.initial);
        return out;
    }();
    auto out=usual;
    for(const auto& [key,value]:values)if(const auto it=places.find(key);it!=places.end())out[it->second]=value;
    return out;
}
HumanAppearance HumanAppearance::fromJson(const Json& j) {
  if(!j.isObject()||!j["version"].isNumber()||j["version"].toDouble()!=1)throw std::invalid_argument("Appearance version must be 1");
  for(const auto& [k,v]:j.members())if(k!="version"&&k!="values"&&k!="materials"&&k!="hairstyle")throw std::invalid_argument("Unknown appearance section");
  HumanAppearance a;
  const auto& fields=appearanceFields();
  if(j.has("hairstyle")){
   if(!j["hairstyle"].isString())throw std::invalid_argument("Invalid hairstyle GUID");
   a.hairstyle=j.getStr("hairstyle");
   if(a.hairstyle.size()!=32||a.hairstyle.find_first_not_of("0123456789abcdefABCDEF")!=std::string::npos)
    throw std::invalid_argument("Invalid hairstyle GUID");
  }
  if(!j["values"].isObject()||!j["materials"].isObject()||j["materials"].size()>128)throw std::invalid_argument("Invalid appearance objects");
  for(const auto& [k,v]:j["values"].members()) {
   const auto f=std::find_if(fields.begin(),fields.end(),[&](const auto& f){return k==f.key;});
   // Compared in float: the bounds are float literals (JSON 0.2 is 0.2f, not below it).
   if(f==fields.end()||!v.isNumber()||!std::isfinite(v.toDouble())||float(v.toDouble())<f->min||float(v.toDouble())>f->max)
    throw std::invalid_argument("Invalid appearance control: "+k);
   if(k=="skinGen.seed" && std::floor(v.toDouble())!=v.toDouble())
    throw std::invalid_argument("Skin pattern must be an integer");
   a.values.emplace(k,float(v.toDouble()));
  }
  for(const auto& [k,v]:j["materials"].members()) {
   if(k.empty()||k.size()>256||!v.isString()||(v.str()!="skin"&&v.str()!="hair"&&v.str()!="brows"&&v.str()!="beard"&&v.str()!="teeth"&&v.str()!="oral"&&v.str()!="lashes"&&v.str()!="eyes"&&v.str()!="cloth"))throw std::invalid_argument("Invalid appearance material role");
   a.materials.emplace(k,v.str()=="hair"?strandRole(k):v.str());
  }
  return a;
 }
Json HumanAppearance::toJson() const {
  auto j=Json::object(),v=Json::object(),m=Json::object();j.set("version",Json::number(int64_t(1)));
  for(const auto& f:appearanceFields())v.set(f.key,Json::number(double(get(f.key)),6));
  for(const auto& [key,role]:materials)m.set(key,Json::string(role));
  if(!hairstyle.empty())j.set("hairstyle",Json::string(hairstyle));
  j.set("values",std::move(v));j.set("materials",std::move(m));return j;
 }
Json HumanAppearance::schema() {
  auto list=Json::array();for(const auto& f:appearanceFields()){auto j=Json::object();j.set("key",Json::string(f.key));j.set("label",Json::string(f.label));j.set("min",Json::number(double(f.min),6));j.set("max",Json::number(double(f.max),6));j.set("initial",Json::number(double(f.initial),6));list.push(std::move(j));}return list;
 }

// ---- the body ----

HumanBodyMeasurements HumanBodyMeasurements::fromJson(const Json& m) {
  auto cm = [&](const char* key) {
   if (!m.isObject() || m.size()!=4 || !m[key].isNumber())
    throw std::invalid_argument("Expected four body measurements in cm");
   return float(m[key].toDouble());
  };
  return {cm("sourceCm"),cm("heightCm"),cm("kneeCm"),cm("hipCm")};
 }
Json humanLookMeasurements(const Json& look, const Json& sourceCm) {
 if(!sourceCm.isNumber()) throw std::invalid_argument("Expected numeric sourceCm");
 const auto m=measureHumanBody(HumanAppearance::fromJson(look),float(sourceCm.toDouble()));
 auto result=Json::object();
 result.set("sourceCm",Json::number(double(m.sourceCm),6));
 result.set("heightCm",Json::number(double(m.heightCm),6));
 result.set("kneeCm",Json::number(double(m.kneeCm),6));
 result.set("hipCm",Json::number(double(m.hipCm),6));
 return result;
}
HumanBodyMeasurements measureHumanBody(const HumanAppearance& look,float sourceCm) {
    if(!std::isfinite(sourceCm)||sourceCm<=0||sourceCm>1000)
        throw std::invalid_argument("Invalid source height");
    const auto values=look.all();
    const SmallMemory memory;
    const auto h=nemi_fdg_look_heights(items(std::span(values)),sourceCm);
    return {h.source,h.height,h.knee,h.hip};
}

void fitHumanBody(HumanAppearance& look,HumanBodyMeasurements m) {
    if(!std::isfinite(m.heightCm)||!std::isfinite(m.kneeCm)||!std::isfinite(m.hipCm)||
       !(m.heightCm>m.hipCm&&m.hipCm>m.kneeCm&&m.kneeCm>0))
        throw std::invalid_argument("Expected knee < hip < stature above the floor");
    if(!std::isfinite(m.sourceCm)||m.sourceCm<=0||m.sourceCm>1000)throw std::invalid_argument("Invalid source height");
    auto values=look.all();
    const ThreadMemory memory;
    const auto wrong=text(nemi_fdg_look_fit_heights(items(std::span(values)),{m.sourceCm,m.heightCm,m.kneeCm,m.hipCm}));
    if(!wrong.empty())throw std::invalid_argument("Measurements exceed "+wrong+" range");
    const auto& fields=appearanceFields();
    for(std::size_t i=0;i<fields.size();++i)
        if(fields[i].key=="body.height"||fields[i].key=="body.kneeLine"||fields[i].key=="body.hipLine")look.values[fields[i].key]=values[i];
}

void applyHumanBody(const render::Model& model,const HumanAppearance& look,
                    std::span<render::mat4> world) {
    if(world.size()!=model.nodes.size())throw std::invalid_argument("Body pose size mismatch");
    const auto values=look.all();
    const SmallMemory memory;
    if(!nemi_fdg_body_changes(items(std::span(values))))return;
    if(!(model.boundsMax.y-model.boundsMin.y>1e-5f))throw std::invalid_argument("Body bounds have no height");
    // Only actual skin joints and stiff meshes, not the nodes that hold a skinned mesh as well: those would
    // be deformed twice. All duplicate clothing skeletons are included.
    std::vector<std::uint8_t> moves(world.size());
    std::vector<render::float3> middles(world.size());
    for(const auto& skin:model.skins)for(int j:skin.joints)if(j>=0&&size_t(j)<moves.size())moves[size_t(j)]=1;
    for(size_t i=0;i<world.size();++i) {
        const auto& node=model.nodes[i];
        if(node.mesh<0||node.skin>=0||size_t(node.mesh)>=model.meshes.size())continue;
        const auto& mesh=model.meshes[size_t(node.mesh)];
        moves[i]=1;
        middles[i]={(mesh.boundsMin.x+mesh.boundsMax.x)*.5f,(mesh.boundsMin.y+mesh.boundsMax.y)*.5f,(mesh.boundsMin.z+mesh.boundsMax.z)*.5f};
    }
    nemi_fdg_body_shape(items(std::span(values)),value(model.boundsMin),value(model.boundsMax),items(std::span(moves)),
                        items(std::span(middles)),items(world));
}

// ---- the surfaces ----

namespace {
bool textIn(const std::string& name,std::initializer_list<const char*> parts) {
    return std::any_of(parts.begin(),parts.end(),[&](const char* part){return name.find(part)!=std::string::npos;});
}

// Draws the look of a material into a picture of its own.
void bake(render::Model& model,render::Material& m,const std::string& role,std::span<const float> values,LookMaterial& look,int limit) {
    const render::Image* source=render::resolveMaterialImage(model,m,&render::Material::baseTex);
    if(m.baseTex>=0&&(!source||render::runtimeGraphImage(*source)))throw std::runtime_error("Appearance bake requires an authored CPU texture, not a runtime graph binding");
    render::Image out;
    out.name=m.name+".baked";
    out.width=out.height=limit;
    if(source) {
        if(source->width<=0||source->height<=0||size_t(source->width)>source->rgba.size()/4/size_t(source->height)||
           source->rgba.size()!=size_t(source->width)*size_t(source->height)*4)throw std::runtime_error("Appearance bake requires CPU RGBA pixels");
        const float scale=std::min(1.f,float(limit)/float(std::max(source->width,source->height)));
        out.width=std::max(1,int(float(source->width)*scale));
        out.height=std::max(1,int(float(source->height)*scale));
        out.repeat=source->repeat;
        out.nearest=source->nearest;
    }
    out.rgba.resize(size_t(out.width)*size_t(out.height)*4);
    const auto& tint=m.baseColor;
    const bool rough=nemi_fdg_look_draw(given(role),items(values),{&look,1},source?fl_arr_u8(items(std::span(source->rgba))):fl_arr_u8{},
        source?source->width:0,source?source->height:0,LookDot{tint.x,tint.y,tint.z,tint.w},out.width,out.height,items(std::span(out.rgba)));
    const int index=int(model.images.size());
    model.images.push_back(std::move(out));
    render::setImportedMaterialImage(m,&render::Material::baseTex,index);
    if(rough)render::setImportedMaterialImage(m,&render::Material::mrTex,-1);
}

void wear(render::Model& model,const HumanAppearance& look,int bakeSize) {
    // Validate the entire recipe and all mappings before modifying the candidate.
    (void)HumanAppearance::fromJson(look.toJson());
    for(const auto& [name,role]:look.materials)
        if(model.findMaterial(name)<0)throw std::invalid_argument("Appearance material missing: "+name);
    const auto values=look.all();
    auto materials=model.materials;
    const bool library=std::any_of(model.meshes.begin(),model.meshes.end(),
        [](const auto& mesh){return mesh.name=="VividHead";});
    const ThreadMemory memory;
    for(const auto& [name,role]:look.materials) {
        auto& m=materials[std::size_t(model.findMaterial(name))];
        LookMaterial w{};
        w.portrait=library&&name=="Skin"&&role=="skin";
        w.eyes=library&&name=="Eyes";
        w.brows=library&&name=="Brows";
        w.teeth=library&&name=="Teeth";
        w.right=textIn(name,{"Right","right","EyeR_"});
        w.picture=m.baseTex>=0;
        w.rough_picture=m.mrTex>=0;
        w.normal_picture=m.normalTex>=0;
        w.masked=m.alpha==render::AlphaMode::Mask;
        w.drawn=bakeSize!=0;
        w.normal=m.normalScale,w.occlusion=m.occlusionStrength,w.cutoff=m.alphaCutoff;
        w.gloss_a=m.humanProfile.x,w.gloss_b=m.humanProfile.y;
        w.eye_x=m.eyeOptics.x,w.eye_y=m.eyeOptics.y,w.eye_size=m.eyeOptics.z,w.eye_depth=m.eyeOptics.w;
        const bool skin=role=="skin";
        // VIVID skin BRDF (dual specular, F0 0.028) and the universal subsurface block for scattering:
        // preset "skin" scaled by the look, in volume mode so thin parts (ears, nostrils, lids) transmit
        // light with Beer-Lambert per channel. Baked (portable) looks stay PBR and keep the block.
        auto sss=skin?render::scaledSubsurface(render::subsurfacePreset("skin"),look.get("skin.scatter")):render::Subsurface{};
        w.free={sss.mfp.x,sss.mfp.y,sss.mfp.z};
        if(bakeSize)bake(model,m,role,values,w,bakeSize);
        else m.shaderGraph=std::make_shared<const render::graph::Program>(render::graph::compile(
                Json::parse(text(nemi_fdg_look_wear(given(role),items(std::span(values)),{&w,1}))),"material"));
        if(skin) {
            sss.mfp={w.free.x,w.free.y,w.free.z};
            sss.thickness=w.thickness;
            if(sss.thickness>0)sss.mode=render::SubsurfaceMode::Volume;
            if(const char* dbg=std::getenv("NEMI_DEBUG_SSS")){if(dbg[0]=='l')sss.localLights=false;if(dbg[0]=='n')sss.mode=render::SubsurfaceMode::None;if(dbg[0]=='b')sss.backlight=0;}
            m.subsurface=sss;
        }
        if(w.white)m.baseColor={1,1,1,m.baseColor.w};
        if(bakeSize) {
            m.baseColor={1,1,1,1};
            m.shaderGraph.reset();
            for(auto& slot:m.graphTextures)slot=-1;
        }
        m.shading=render::ShadingModel(w.shading);
        m.metallic=0;
        m.roughness=w.roughness;
        m.normalScale=w.normal;
        m.occlusionStrength=w.occlusion;
        m.alphaCutoff=w.cutoff;
        m.humanProfile={w.gloss_a,w.gloss_b};
        m.eyeOptics={w.eye_x,w.eye_y,w.eye_size,w.eye_depth};
    }
    model.materials=std::move(materials);
    model.markMaterialChanged();
}
} // namespace

void applyHumanAppearance(render::Model& model,const HumanAppearance& look) {wear(model,look,0);}
void bakeHumanAppearance(render::Model& model,const HumanAppearance& look,int size) {
    if(size<16||size>4096)throw std::invalid_argument("Bake resolution must be 16..4096");
    wear(model,look,size);
}
} // namespace nemi::vivid
