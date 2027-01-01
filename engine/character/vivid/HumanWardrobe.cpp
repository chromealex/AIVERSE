#include "HumanWardrobe.h"
#include "engine/render/PoseCalls.h"
#include <set>
namespace nemi::vivid {
using namespace render;
using fledge::detail::view;
namespace {
void need(bool ok,const std::string& message){if(!ok)throw std::invalid_argument(message);}
fl_arr_mat4 mats(const std::vector<render::mat4>& m){return {reinterpret_cast<::mat4*>(const_cast<render::mat4*>(m.data())),int64_t(m.size())};}
void done(int failed){if(failed!=0)throw std::invalid_argument(nemi_fdg_error());}
float3 vec(const Json& j,float3 other){return j.isNull()?other:float3{float(j[0].toDouble()),float(j[1].toDouble()),float(j[2].toDouble())};} // checked by validateHumanWardrobe
void hide(Model& model,const Json& list){for(const auto& name:list.items()) {bool found=false;for(const auto& mesh:model.meshes)found|=mesh.name==name.str();for(auto& node:model.nodes)if(node.mesh>=0&&model.meshes[size_t(node.mesh)].name==name.str()){node.mesh=-1;node.skin=-1;found=true;}need(found,"Hidden mesh not found: "+name.str());}}
void prune(Model& m){
 std::vector<int> remap(m.meshes.size(),-1);std::vector<MeshDef> meshes;
 auto retain=[&](auto&& self,int source)->int {
  need(source>=0&&size_t(source)<m.meshes.size(),"Invalid wardrobe LOD reference");
  if(remap[size_t(source)]>=0)return remap[size_t(source)];
  const int target=int(meshes.size());remap[size_t(source)]=target;
  meshes.push_back(m.meshes[size_t(source)]);
  meshes[size_t(target)].materialBatches.clear();meshes[size_t(target)].shadowBatch={};
  const auto levels=m.meshes[size_t(source)].lods;
  for(size_t i=0;i<levels.size();++i){const int mapped=self(self,levels[i].mesh);meshes[size_t(target)].lods[i].mesh=mapped;}
  return target;
 };
 for(auto& n:m.nodes)if(n.mesh>=0)n.mesh=retain(retain,n.mesh);
 m.meshes=std::move(meshes);
}
// Wardrobe export remaps CPU asset slots; it must never copy an exclusive
// resident graph texture or transfer a live generation to a different Model.
void requireOfflineImages(const Model& model){
 for(const auto& image:model.images)need(!runtimeGraphImage(image)&&!image.tex.valid()&&!image.virtualAlphaMask.valid()&&!image.borrowedTexture&&!image.textureLease,"Wardrobe requires offline CPU images");
 for(const auto& material:model.materials)need(!material.proceduralGraphPins,"Wardrobe cannot remap live material generations");
}
void compactMaterials(Model& m) {
 requireOfflineImages(m);
 std::vector<int> mm(m.materials.size(),-1),im(m.images.size(),-1);std::vector<Material> materials;std::vector<Image> images;
 for(auto& mesh:m.meshes)for(auto& p:mesh.primitives){auto& target=mm.at(size_t(p.material));if(target<0){auto material=m.materials.at(size_t(p.material));need(!material.shaderGraph&&(material.shading==ShadingModel::Pbr||(material.shading==ShadingModel::Eye&&material.eyeOptics.z>0)),"Final character contains an unbaked shader");for(auto* t:{&material.baseTex,&material.mrTex,&material.normalTex,&material.occlusionTex,&material.emissiveTex,&material.teamTex})if(*t>=0){auto& mapped=im.at(size_t(*t));if(mapped<0){mapped=int(images.size());images.push_back(m.images[size_t(*t)]);}*t=mapped;}target=int(materials.size());materials.push_back(std::move(material));}p.material=target;p.variantMaterial.clear();}
 m.materials=std::move(materials);m.images=std::move(images);
}
void append(Model& dst,Model src,const Json& item) {
 requireOfflineImages(src);
 const auto id=item.getStr("id"),socket=item.getStr("socket");
 const auto bone=socket.empty()?item.getStr("bone"):"socket/"+socket;
 const auto rule=item.getStr("attachmentRule");
 const bool independent=item.getBool("independentRig");
 need(independent||src.clips.empty(),"Clothing must use character animations; remove its independent clips");
 const auto t=vec(item["translation"],{}),r=vec(item["rotation"],{}),s=vec(item["scale"],{1,1,1});
 const bool skinned=!src.skins.empty();
 need(independent||!skinned || (bone.empty()&&t.x==0&&t.y==0&&t.z==0&&r.x==0&&r.y==0&&r.z==0&&s.x==1&&s.y==1&&s.z==1),"Skinned clothing requires matching bind pose, without socket offsets");
 int parent=-1;for(size_t i=0;i<dst.nodes.size();++i)if(!bone.empty()&&dst.nodes[i].name==bone){need(parent<0,"Ambiguous attachment bone: "+bone);parent=int(i);}
 need(bone.empty()||parent>=0,"Accessory bone missing: "+bone);
 const int target=parent;
 // New keep-world mode applies authored offsets in socket-local coordinates.
 // Legacy independentRig records retain their existing offset order.
 if(independent&&parent>=0&&rule=="keep_world"){
  Node offset;offset.name="wardrobe/"+id+"/socket-offset";offset.parent=parent;offset.t=t;offset.r=quat::axisAngle({0,0,1},r.z)*quat::axisAngle({0,1,0},r.y)*quat::axisAngle({1,0,0},r.x);offset.s=s;parent=int(dst.nodes.size());dst.nodes.push_back(offset);
 }
 if(independent&&parent>=0&&rule!="snap"){
  // Retain the imported world bind frame while following the body's socket.
  // Inverse TRS is represented exactly as three nodes, avoiding shear loss.
  std::vector<Node> chain;for(int n=target;n>=0;n=dst.nodes.at(size_t(n)).parent)chain.push_back(dst.nodes.at(size_t(n)));
  int serial=0;for(const auto& n:chain){need(std::abs(n.s.x)>1e-6f&&std::abs(n.s.y)>1e-6f&&std::abs(n.s.z)>1e-6f,"Singular head attachment transform");
   Node scale;scale.name="wardrobe/"+id+"/bind-scale-"+std::to_string(serial);scale.parent=parent;scale.s={1/n.s.x,1/n.s.y,1/n.s.z};parent=int(dst.nodes.size());dst.nodes.push_back(scale);
   Node rotation;rotation.name="wardrobe/"+id+"/bind-rotation-"+std::to_string(serial);rotation.parent=parent;rotation.r={-n.r.x,-n.r.y,-n.r.z,n.r.w};parent=int(dst.nodes.size());dst.nodes.push_back(rotation);
   Node translation;translation.name="wardrobe/"+id+"/bind-translation-"+std::to_string(serial++);translation.parent=parent;translation.t=-n.t;parent=int(dst.nodes.size());dst.nodes.push_back(translation);
  }
 }

 const int no=int(dst.nodes.size()),mo=int(dst.meshes.size()),ma=int(dst.materials.size()),io=int(dst.images.size()),so=int(dst.skins.size());
 const uint32_t vo=uint32_t(dst.vertices.size()),ix=uint32_t(dst.indices.size());
 for(auto& skin:src.skins)for(size_t j=0;j<skin.joints.size();++j){const int old=skin.joints[j];if(independent){skin.joints[j]=old+no;continue;}const auto& name=src.nodes.at(size_t(old)).name;int target=-1;for(size_t k=0;k<dst.nodes.size();++k)if(dst.nodes[k].name==name){need(target<0,"Ambiguous clothing bone: "+name);target=int(k);}need(target>=0,"Clothing bone not in character: "+name);
  for(int k=0;k<16;++k)need(std::abs(src.bindWorld.at(size_t(old)).m[k]-dst.bindWorld.at(size_t(target)).m[k])<.002f,"Clothing bind pose differs: "+name);
  skin.joints[j]=target;
 }
 Node wrapper;wrapper.name="wardrobe/"+id;wrapper.parent=parent;wrapper.t=t;wrapper.r=quat::axisAngle({0,0,1},r.z)*quat::axisAngle({0,1,0},r.y)*quat::axisAngle({1,0,0},r.x);wrapper.s=s;
 if(independent&&target>=0&&rule=="keep_world"){wrapper.t={};wrapper.r={};wrapper.s={1,1,1};}
 const int wrapperIndex=no+int(src.nodes.size());
 for(auto& node:src.nodes){node.name="wardrobe/"+id+"/"+node.name;node.parent=node.parent<0?wrapperIndex:node.parent+no;for(auto& c:node.children)c+=no;if(node.mesh>=0)node.mesh+=mo;if(node.skin>=0)node.skin+=so;dst.nodes.push_back(std::move(node));}
 for(int n=no;n<wrapperIndex;++n)if(dst.nodes[size_t(n)].parent==wrapperIndex)wrapper.children.push_back(n);
 if(parent>=0)dst.nodes[size_t(parent)].children.push_back(wrapperIndex);dst.nodes.push_back(std::move(wrapper));
 for(auto& mesh:src.meshes){mesh.name="wardrobe/"+id+"/"+mesh.name;for(auto& lod:mesh.lods)lod.mesh+=mo;mesh.materialBatches.clear();mesh.shadowBatch={};for(auto& p:mesh.primitives){p.firstVertex+=vo;p.firstIndex+=ix;p.material+=ma;p.variantMaterial.clear();}dst.meshes.push_back(std::move(mesh));}
 for(auto& m:src.materials){m.name="wardrobe/"+id+"/"+m.name;for(auto* tex:{&m.baseTex,&m.mrTex,&m.normalTex,&m.occlusionTex,&m.emissiveTex,&m.teamTex})if(*tex>=0)*tex+=io;need(!m.shaderGraph,"Clothing shader must be baked PBR");dst.materials.push_back(std::move(m));}
 if(independent)for(auto& clip:src.clips){clip.name="wardrobe/"+id+"/"+clip.name;for(auto& c:clip.channels)c.node+=no;dst.clips.push_back(std::move(clip));}
 dst.vertices.insert(dst.vertices.end(),src.vertices.begin(),src.vertices.end());for(auto index:src.indices)dst.indices.push_back(index+vo);
 for(auto& im:src.images)dst.images.push_back(std::move(im));for(auto& skin:src.skins)dst.skins.push_back(std::move(skin));dst.finalize();
}
void mask(Model& model,const Json& entry,const FileReader& reader,int size) {
 const int index=model.findMaterial(entry.getStr("material"));need(index>=0,"Body mask material missing: "+entry.getStr("material"));
 auto& m=model.materials[size_t(index)];Image maskImage;need(readModelImage(entry.getStr("texture"),reader,maskImage),"Cannot decode body visibility mask");
 need(maskImage.width>0&&maskImage.height>0&&maskImage.rgba.size()==size_t(maskImage.width)*maskImage.height*4,"Body mask pixels unavailable");
 const Image* source=resolveMaterialImage(model,m,&Material::baseTex);
 need(m.baseTex<0||(source&&!runtimeGraphImage(*source)),"Body mask requires an authored CPU texture");
 Image out;out.name=m.name+".visibility";out.width=source?source->width:size;out.height=source?source->height:size;out.repeat=source?source->repeat:true;
 if(source){need(source->rgba.size()==size_t(out.width)*out.height*4,"Body colour pixels unavailable");out.rgba=source->rgba;}else out.rgba.resize(size_t(out.width)*out.height*4,255);
 nemi_fdg_wardrobe_hide(items(std::span(out.rgba)),out.width,out.height,items(std::span(maskImage.rgba)),maskImage.width,maskImage.height);
 const int imageIndex=int(model.images.size());model.images.push_back(std::move(out));setImportedMaterialImage(m,&Material::baseTex,imageIndex);if(m.alpha==AlphaMode::Opaque){m.alpha=AlphaMode::Mask;m.alphaCutoff=.5f;}
}
// Works the build of the body into vertices, shapes of the face, joints and keys of the clips, so that nothing has to bend the body later.
void body(Model& m, const HumanAppearance& look) {
    bool active = false;
    for (const auto& f : appearanceFields()) active |= std::string_view(f.key).starts_with("body.") && look.get(f.key) != 1;
    if (!active) return;
    const auto from = m.vertices;
    const auto old = m.bindWorld;
    auto warped = old;
    applyHumanBody(m, look, warped);
    std::vector<BodyNode> nodes;
    nodes.reserve(m.nodes.size());
    for (const auto& n : m.nodes) nodes.push_back({n.parent, 0, {n.t.x, n.t.y, n.t.z}, {n.s.x, n.s.y, n.s.z}, {n.r.x, n.r.y, n.r.z, n.r.w}});
    for (const auto& skin : m.skins)
        for (int n : skin.joints) nodes.at(size_t(n)).joint = 1;
    auto next = old;
    std::vector<vec3> moves(m.nodes.size(), vec3{});
    nemi_fdg_body_stand(whole(m.order), items(std::span(nodes)), mats(warped), mats(next), {moves.data(), int64_t(moves.size())});
    for (size_t i = 0; i < moves.size(); ++i) m.nodes[i].t = {nodes[i].place.x, nodes[i].place.y, nodes[i].place.z};
    std::set<int> owners;
    std::vector<render::mat4> to, rest;
    for (size_t ni = 0; ni < m.nodes.size(); ++ni) {
        const auto& node = m.nodes[ni];
        if (node.mesh < 0) continue;
        need(owners.insert(node.mesh).second, "Body bake requires unique mesh owners");
        const auto* skin = node.skin >= 0 ? &m.skins.at(size_t(node.skin)) : nullptr;
        auto local = next[ni].inverse();
        if (skin) {
            need(!skin->joints.empty(), "Empty character skin");
            ::mat4 back;
            done(nemi_fdg_body_space(whole(skin->joints), mats(old), mats(skin->inverseBind), &back));
            std::memcpy(static_cast<void*>(&local), &back, sizeof local);
        }
        std::vector<int> levels{node.mesh};
        for (const auto& lod : m.meshes[size_t(node.mesh)].lods) levels.push_back(lod.mesh);
        for (int level : levels)
            for (auto& p : m.meshes.at(size_t(level)).primitives) {
                need(size_t(p.firstVertex) + p.vertexCount <= m.vertices.size() && size_t(p.firstIndex) + p.indexCount <= m.indices.size(), "Primitive vertex range invalid");
                to.clear(), rest.clear();
                if (skin)
                    for (const auto j : p.jointPalette) {
                        const auto n = size_t(skin->joints.at(j));
                        to.push_back(warped.at(n) * skin->inverseBind.at(j));
                        rest.push_back(old.at(n) * skin->inverseBind.at(j));
                    }
                done(nemi_fdg_body_bake(items(std::span(m.vertices)), items(std::span(from)), view(std::span(m.indices).subspan(p.firstIndex, p.indexCount)), int(p.firstVertex),
                                        int(p.vertexCount), mats(to), mats(rest), given(local * warped[ni]), p.morphTargets, view(p.morphDeltas)));
            }
    }
    for (auto& skin : m.skins) nemi_fdg_body_tie(whole(skin.joints), mats(next), mats(old), mats(skin.inverseBind));
    for (auto& clip : m.clips)
        for (auto& c : clip.channels)
            if (c.path == AnimChannel::Translation) nemi_fdg_body_shift(view(c.values), moves.at(size_t(c.node)), c.interp == AnimChannel::CubicSpline);
    m.finalize();
}
}
void bakeHumanBody(Model& model,const HumanAppearance& look){(void)HumanAppearance::fromJson(look.toJson());body(model,look);}
void validateHumanWardrobe(const Json& r) { done(nemi_fdg_wardrobe_check(given(r.dump(-1)))); }
Json inspectHumanWardrobe(const Model& model){auto result=Json::object(),meshes=Json::array(),bones=Json::array(),materials=Json::array();std::set<std::string> names;for(const auto& n:model.nodes){if(n.mesh>=0)names.insert(model.meshes.at(size_t(n.mesh)).name);bones.push(Json::string(n.name));}for(const auto& n:names)meshes.push(Json::string(n));for(const auto& m:model.materials)materials.push(Json::string(m.name));result.set("meshes",meshes);result.set("bones",bones);result.set("materials",materials);return result;}
std::unique_ptr<Model> assembleHumanCharacter(const std::string& base,const FileReader& read,const Json& wardrobe,const HumanAppearance& look,int size,const HumanFaceShape* face){
 validateHumanWardrobe(wardrobe);auto model=loadModel(base,read);need(bool(model),"Cannot import base character");requireOfflineImages(*model);model->finalize();
 // Named sockets become ordinary transform nodes, so standard animation/world
 // traversal and GLB export preserve them without a second attachment clock.
 if(wardrobe.has("sockets"))for(const auto& socket:wardrobe["sockets"].items()){
  const auto name="socket/"+socket.getStr("name"),bone=socket.getStr("bone");need(model->findNode(name)<0,"Socket name collides with model node");int parent=-1;
  for(size_t i=0;i<model->nodes.size();++i)if(model->nodes[i].name==bone){need(parent<0,"Ambiguous socket parent");parent=int(i);}
  need(parent>=0,"Socket parent missing: "+bone);Node n;n.name=name;n.parent=parent;n.t=vec(socket["translation"],{});const auto r=vec(socket["rotation"],{});n.r=quat::axisAngle({0,0,1},r.z)*quat::axisAngle({0,1,0},r.y)*quat::axisAngle({1,0,0},r.x);n.s=vec(socket["scale"],{1,1,1});model->nodes.push_back(n);
 }
 model->finalize();if(face)applyHumanFaceShape(*model,*face);const auto bodyMin=model->boundsMin,bodyMax=model->boundsMax;
 bakeHumanAppearance(*model,look,size);hide(*model,wardrobe["hiddenMeshes"]);
 for(const auto& item:wardrobe["items"].items())if(item.getBool("enabled")){
  hide(*model,item["hideMeshes"]);for(const auto& entry:item["masks"].items())mask(*model,entry,read,size);
  auto part=loadModel(item.getStr("asset"),read);need(bool(part),"Cannot import clothing: "+item.getStr("id"));part->finalize();if(item.getStr("finish")=="cloth"){auto fabric=look;fabric.materials.clear();for(const auto& material:part->materials)fabric.materials[material.name]="cloth";bakeHumanAppearance(*part,fabric,size);}
  if(item.has("tint")){const auto& t=item["tint"];for(auto& material:part->materials){material.baseColor.x*=float(t[0].toDouble());material.baseColor.y*=float(t[1].toDouble());material.baseColor.z*=float(t[2].toDouble());}}
  append(*model,std::move(*part),item);
 }
 prune(*model);need(!model->meshes.empty(),"Character has no visible meshes");model->boundsMin=bodyMin;model->boundsMax=bodyMax;body(*model,look);compactMaterials(*model);model->markGeometryChanged();model->markMaterialChanged();model->finalize();return model;
}
}
