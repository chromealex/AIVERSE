#include "engine/render/StaticImpostorLod.h"
#include "engine/render/WindRigModel.h"
#include "ModelTextureCache.h"
#include "engine/pack/ProtectedKey.h"
#include "ModelVertexPlanes.h"
#include "ModelUploads.h"
#include "engine/fledge/Call.h"
#include <filesystem>
#include "Model.h"
#include "SunShadowSkinSource.h"
#include "MacroSurfaceRayPlanarModel.h"
#include "ExrTexture.h"
#include "DdsTexture.h"
#include "HdrTexture.h"
#include "ModelClips.h"
#include "Animation.h"
#include "ModelMerge.h"
#include "ModelRows.h"
#include "ModelTextureBudget.h"
#include "GlobalGeometryPool.h"
#include "Renderer3D.h"
#include "LightmapUv.h"
#ifdef NEMI_RUNTIME_AUTOLOD
#include "AutoLodRuntime.h"
#endif

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

// stb_image with static linkage: the UI layer has its own copy, both may end up in one binary.
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STBI_NO_STDIO
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_ONLY_TGA
#define STBI_ONLY_BMP   // textures of older formats (.ms3d, .x, .3ds, Collada exports)
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#include "../../third_party/stb/stb_image.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace nemi::render {

namespace {
std::string lower(std::string s) {
    for (auto& c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
} // namespace

int Model::findNode(const std::string& name) const {
    for (size_t i = 0; i < nodes.size(); ++i) if (nodes[i].name == name) return int(i);
    return -1;
}
int Model::findClip(const std::string& name) const {
    std::vector<std::string> names;
    for (const auto& c : clips) names.push_back(c.name);
    return findClipName(names, name);
}
int Model::findImage(const std::string& name) const {
    for (size_t i = 0; i < images.size(); ++i)
        if (!images[i].macroNormalRelief&&images[i].name == name) return int(i);
    const auto alias = imageAliases.find(name);
    if(alias==imageAliases.end()||alias->second<0||size_t(alias->second)>=images.size()||
       images[size_t(alias->second)].macroNormalRelief)return -1;
    return alias->second;
}
int Model::findMaterial(const std::string& name) const {
    for (size_t i = 0; i < materials.size(); ++i) if (materials[i].name == name) return int(i);
    return -1;
}
int Model::findVariant(const std::string& name) const {
    for (size_t i = 0; i < variants.size(); ++i) if (variants[i] == name) return int(i);
    return -1;
}

void Model::finalize() {
    if (materials.empty()) { Material m; m.name = "default"; materials.push_back(m); }
    for (auto& n : nodes) n.children.clear();
    for (size_t i = 0; i < nodes.size(); ++i) {
        int p = nodes[i].parent;
        if (p >= 0 && p < int(nodes.size())) nodes[size_t(p)].children.push_back(int(i));
        else nodes[i].parent = -1;
    }
    std::vector<int> parents;
    for (const auto& n : nodes) parents.push_back(n.parent);
    order = modelNodeOrder(parents);
    // primitive bounds from the vertices they reference
    for (auto& mesh : meshes) {
        mesh.boundsMin = {1e30f, 1e30f, 1e30f}; mesh.boundsMax = {-1e30f, -1e30f, -1e30f};
        mesh.deformable = false;
        for (auto& p : mesh.primitives) {
            const auto box = [&](const Primitive& part) {
                return part.indexCount ? modelPartBox(vertices, std::span(indices).subspan(part.firstIndex, part.indexCount)) : ModelBox{{0, 0, 0}, {0, 0, 0}};
            };
            const ModelBox own = box(p);
            p.boundsMin = own.min; p.boundsMax = own.max;
            // AutoLOD's index-only morph alias must retain the source
            // channel envelope even if this LOD drops extreme triangles.
            if(p.morphAliasMesh>=0) {
                if(p.morphAliasPrimitive<0 ||
                   size_t(p.morphAliasMesh)>=meshes.size() ||
                   size_t(p.morphAliasPrimitive)>=
                       meshes[size_t(p.morphAliasMesh)].primitives.size())
                    throw std::runtime_error("invalid AutoLOD morph source");
                const Primitive& source=meshes[size_t(p.morphAliasMesh)]
                    .primitives[size_t(p.morphAliasPrimitive)];
                if(source.morphAliasMesh>=0 ||
                   source.morphTargets!=p.morphTargets ||
                   source.firstVertex!=p.firstVertex ||
                   source.vertexCount!=p.vertexCount)
                    throw std::runtime_error("incompatible AutoLOD morph source");
                p.boundsMin=min3(p.boundsMin,source.boundsMin);
                p.boundsMax=max3(p.boundsMax,source.boundsMax);
            }
            // Conservatively include all morph targets for normalized
            // weights [0,1]. For any vertex, each target can independently
            // contribute its negative or positive displacement. The LOD
            // selector only enables morph LOD when current weights lie in
            // this bounded interval.
            if(p.morphTargets>0 && !p.morphDeltas.empty()) {
                const size_t first=size_t(p.firstVertex);
                const size_t count=size_t(p.vertexCount);
                const size_t channels=size_t(p.morphTargets);
                if(channels>size_t(kMaxMorphTargets) ||
                   first>vertices.size() ||
                   count>vertices.size()-first ||
                   count==0 ||
                   channels>std::numeric_limits<size_t>::max()/6u/count ||
                   p.morphDeltas.size()!=channels*count*6u)
                    throw std::runtime_error("invalid morph bounds source");
                ModelBox grown{p.boundsMin,p.boundsMax};
                addFacesBox(grown,std::span(vertices).subspan(first,count),p.morphDeltas);
                p.boundsMin=grown.min;p.boundsMax=grown.max;
            }
            mesh.boundsMin = min3(mesh.boundsMin, p.boundsMin); mesh.boundsMax = max3(mesh.boundsMax, p.boundsMax);
            mesh.deformable |= !p.jointPalette.empty() || p.morphTargets > 0;
        }
        if (mesh.primitives.empty()) mesh.boundsMin = mesh.boundsMax = {};
        auto& sb = mesh.shadowBatch;
        const ModelBox shadows = sb.indexCount ? modelPartBox(vertices, std::span(indices).subspan(sb.firstIndex, sb.indexCount)) : ModelBox{{0, 0, 0}, {0, 0, 0}};
        sb.boundsMin = shadows.min; sb.boundsMax = shadows.max;
    }
    // model bounds in bind pose
    std::vector<mat4> world(nodes.size());
    for (int n : order) {
        const Node& nd = nodes[size_t(n)];
        mat4 l = mat4::trs(nd.t, nd.r, nd.s);
        world[size_t(n)] = nd.parent >= 0 ? world[size_t(nd.parent)] * l : l;
    }
    bindWorld = world;
    boundsMin = {1e30f, 1e30f, 1e30f}; boundsMax = {-1e30f, -1e30f, -1e30f};
    for (int n : order) {
        const Node& nd = nodes[size_t(n)];
        if (nd.mesh < 0) continue;
        for (auto& p : meshes[size_t(nd.mesh)].primitives) {
            mat4 xf = world[size_t(n)];
            if (nd.skin >= 0 && !p.jointPalette.empty()) { // bind pose: joint world * inverse bind
                const Skin& sk = skins[size_t(nd.skin)];
                int j = p.jointPalette[0];
                if (j < int(sk.joints.size())) xf = world[size_t(sk.joints[size_t(j)])] * sk.inverseBind[size_t(j)];
            }
            for (int c = 0; c < 8; ++c) {
                float3 v{c & 1 ? p.boundsMax.x : p.boundsMin.x, c & 2 ? p.boundsMax.y : p.boundsMin.y, c & 4 ? p.boundsMax.z : p.boundsMin.z};
                v = xf.transformPoint(v);
                boundsMin = min3(boundsMin, v); boundsMax = max3(boundsMax, v);
            }
        }
    }
    if (boundsMin.x > boundsMax.x) boundsMin = boundsMax = {0, 0, 0};
    packClips(*this);
    markGeometryChanged(); // regenerated hierarchy, node transforms and bounds
    markMaterialChanged(); // default/imported material table may have changed
}

namespace {
using Loader = std::unique_ptr<Model> (*)(const std::string&, const std::string&, const FileReader&, std::vector<std::string>*);
struct Format { const char* ext; Loader load; };
const Format kFormats[] = {
    {".gltf", loadGltf}, {".glb", loadGltf},
#if !defined(NEMI_NO_OBJ)
    {".obj", loadObj},
#endif
#if !defined(NEMI_NO_FBX)
    {".fbx", loadFbx},
#endif
#if !defined(NEMI_NO_LEGACY_MODELS)
    {".bsp", loadBsp}, {".vox", loadVox}, {".vxl", loadVxl}, {".ply", loadPly}, {".stl", loadStl}, {".3ds", load3ds}, {".dae", loadDae},
    {".mdx", loadMdx}, {".mdl", loadMdl}, {".3do", load3do}, {".w3d", loadW3d},
#endif
};
std::string extOf(const std::string& path) {
    const size_t dot = path.find_last_of('.'), slash = path.find_last_of("/\\");
    return dot == std::string::npos || (slash != std::string::npos && dot < slash) ? std::string() : lower(path.substr(dot));
}
Loader loaderFor(const std::string& ext) {
    for (const auto& f : kFormats) if (ext == f.ext) return f.load;
    return nullptr;
}
} // namespace

bool isNativeModelFormat(const std::string& path) { return loaderFor(extOf(path)) != nullptr; }
namespace {
// "<model>.batching.json": engine/fledge/model_batching.fdg.
void applyModelBatchingSidecar(Model& model, const std::string& path, const FileReader& read) {
    using namespace fledge::detail;
    std::string bytes;
    if (!read(path + ".batching.json", bytes)) return;
    struct To {
        Model& model;
        MaterialTechniques techniques;
        std::optional<CardWish> cards;
    } to{model, {}, {}};
    std::vector<std::string> names;
    for (const Material& m : model.materials) names.push_back(m.name);
    BatchingRules rules{};
    {
        const ThreadMemory memory;
        const std::string place = path + ".batching.json: ";
        if (nemi_fdg_batching_read(
                given(bytes), given(place), GivenTexts(names), std::numeric_limits<double>::infinity(),
                {[](void* at, TechniqueRule r, fl_str scheme) {
                     To& to = *static_cast<To*>(at);
                     to.techniques.bySource.resize(to.model.materials.size());
                     to.techniques.bySource[size_t(r.source)].push_back({r.use, text(scheme), r.nearest, r.farthest, unsigned(r.needs)});
                 }, &to},
                {[](void* at, CardWish w) { static_cast<To*>(at)->cards = w; }, &to},
                {[](void* at, fl_str name) { static_cast<To*>(at)->model.batching.preserveNodes.push_back(text(name)); }, &to},
                {[](void* at, fl_str name) {
                     bool found = false;
                     for (Node& node : static_cast<To*>(at)->model.nodes)
                         if (node.name == text(name)) node.runtimeMutable = found = true;
                     return found;
                 }, &to},
                &rules))
            throw std::runtime_error(nemi_fdg_error());
    }
    if (!rules.said) return;
    // Two crossed cards with a picture of the finest mesh, as the last of its forms for far away.
    if (to.cards) {
        std::string why;
        if (!appendStaticImpostorLod(model, {to.cards->pixels, to.cards->tile, ImpostorFit(to.cards->fit)}, &why))
            std::fprintf(stderr, "[impostor] %s: skipped (%s)\n", path.c_str(), why.c_str());
    }
    if (!to.techniques.bySource.empty()) model.materialTechniques = std::move(to.techniques);
    auto& b = model.batching;
    b.mergeRigid = rules.merge_rigid, b.autoLod = rules.auto_lod, b.independentShadowLod = rules.own_shadow_lod;
    if (rules.place != GeometryPlace_Unsaid) b.geometryPoolPolicy = Model::Batching::GeometryPoolPolicy(int(rules.place) - 1);
    if (rules.least_pixels >= 0) b.cullPixels = rules.least_pixels;
    if (rules.most_extent >= 0) b.maxExtent = rules.most_extent;
}
} // namespace

namespace { thread_local std::shared_ptr<ModelTextureCache> loadingTextures; }
std::unique_ptr<Model> loadModel(const std::string& path, const FileReader& read, std::vector<std::string>* warnings, std::shared_ptr<ModelTextureCache> textures) {
    struct Scope { std::shared_ptr<ModelTextureCache> old; ~Scope() { loadingTextures = std::move(old); } } scope{loadingTextures};
    loadingTextures = std::move(textures);
    const std::string ext = extOf(path);
    Loader load = loaderFor(ext);
    std::string bytes;
    if (!load) {
        // converted on the host (tools/models/modelconv): "<file>.glb" next to the source
        if (read(path + ".glb", bytes)) {
            auto m = loadGltf(path + ".glb", bytes, read, warnings);
            m->path = path;
            applyModelBatchingSidecar(*m, path, read);
            wind::applyWindSidecar(*m, path, read, warnings);   // "<model>.wind.json" (WindRigModel.h)
            return m;
        }
#if defined(NEMI_NO_FBX)
        if (ext == ".fbx") throw std::runtime_error(path + ": FBX import is disabled in this build (NEMI_FBX=OFF); convert to .glb");
#endif
#if defined(NEMI_NO_OBJ)
        if (ext == ".obj") throw std::runtime_error(path + ": OBJ import is disabled in this build (NEMI_OBJ=OFF); convert to .glb");
#endif
#if defined(NEMI_NO_LEGACY_MODELS)
        if (ext == ".bsp" || ext == ".vox" || ext == ".vxl" || ext == ".ply" || ext == ".stl" || ext == ".3ds" ||
            ext == ".dae" || ext == ".mdx" || ext == ".mdl" || ext == ".3do" || ext == ".w3d")
            throw std::runtime_error(path + ": legacy model import is disabled in this build (NEMI_LEGACY_MODELS=OFF); convert to .glb");
#endif
        if (!read(path, bytes)) throw std::runtime_error(path + ": file not found");
        throw std::runtime_error(path + ": unsupported model format '" + ext + "' (convert it with tools/models/modelconv, "
                                 "or use .gltf, .glb, .obj, .fbx, .dae, .3ds, .ply, .stl, .vox, .vxl, .mdx, .mdl, .3do, .w3d)");
    }
    if (!read(path, bytes)) throw std::runtime_error(path + ": file not found");
    auto m = load(path, bytes, read, warnings);
    m->path = path;
    // generated lightmap UVs next to the model (light baker, LightmapUv.h)
    if (std::string uv; read(path + ".lmuv", uv)) {
        std::string err;
        if (!applyLightmapUvs(*m, uv, &err) && warnings) warnings->push_back(path + ".lmuv: " + err);
    }
    applyClipSidecar(*m, path, read, warnings);   // "<model>.clips.json": splits, external clips (ModelClips.h)
    applyModelBatchingSidecar(*m, path, read);
    wind::applyWindSidecar(*m, path, read, warnings);   // "<model>.wind.json": hierarchical wind masks (WindRigModel.h)
    return m;
}

bool readModelImage(const std::string& path, const FileReader& reader, Image& out) {
    if (loadingTextures) return loadingTextures->read(path, reader, out);
    std::string bytes;
    return reader(path, bytes) && decodeMaterialImage(bytes, out);
}

bool ModelTextureCache::read(const std::string& path, const FileReader& reader, Image& out) {
    const auto key = std::filesystem::path(path).lexically_normal().generic_string();
    if(key.rfind("#texture-graph/",0)==0||runtimeGraphImage(out))return false;
    std::lock_guard lock(mutex_);
    auto it = decoded_.find(key);
    if (it == decoded_.end()) {
        std::string bytes; Image image;
        if (!reader(key, bytes) || !decodeMaterialImage(bytes, image)) return false;
        image.sharedRgba = std::make_shared<const std::vector<uint8_t>>(std::move(image.rgba));
        size_t size = image.sharedRgba->size();
        if(image.sharedRadiance16f)size+=image.sharedRadiance16f->size()*sizeof(uint16_t);
        if (image.compressed) for (const auto& level : image.compressed->levels) size += level.size();
        while (!decoded_.empty() && bytes_ + size > kCpuBudget) {
            auto oldest = std::min_element(decoded_.begin(), decoded_.end(), [](const auto& a, const auto& b) { return a.second.used < b.second.used; });
            bytes_ -= oldest->second.bytes; decoded_.erase(oldest);
        }
        it = decoded_.emplace(key, Decoded{std::move(image), size, ++clock_}).first;
        bytes_ += size; ++decodedCount_;
    }
    it->second.used = ++clock_;
    const auto name = out.name; out = it->second.image; out.name = name;
    out.textureKey = key; out.textureCache = shared_from_this();
    return true;
}

bool decodeTextureGraphRaster(const std::string& bytes,size_t maxPixels,Image& out){
    if(bytes.size()<8||bytes.size()>16u*1024u*1024u)return false;
    const bool png=bytes.compare(0,8,"\x89PNG\r\n\x1a\n",8)==0;
    const bool jpeg=uint8_t(bytes[0])==0xff&&uint8_t(bytes[1])==0xd8;
    if(!png&&!jpeg)return false;
    const auto* data=reinterpret_cast<const stbi_uc*>(bytes.data());
    int w=0,h=0,n=0;
    if(!stbi_info_from_memory(data,int(bytes.size()),&w,&h,&n)||w<=0||h<=0||w>4096||h>4096||size_t(w)*h>maxPixels)return false;
    const int expectedW=w,expectedH=h;
    auto* pixels=stbi_load_from_memory(data,int(bytes.size()),&w,&h,&n,4);
    if(!pixels)return false;
    std::unique_ptr<stbi_uc,decltype(&stbi_image_free)> guard(pixels,&stbi_image_free);
    if(w!=expectedW||h!=expectedH)return false;
    out.width=w;out.height=h;out.rgba.assign(pixels,pixels+size_t(w)*h*4);
    return true;
}
bool decodeMaterialImage(const std::string& bytes, Image& out) {
    const bool exr=bytes.size()>=4&&bytes.compare(0,4,"\x76\x2f\x31\x01",4)==0;
    const bool hdr=bytes.rfind("#?RADIANCE",0)==0||bytes.rfind("#?RGBE",0)==0;
    if(!exr&&!hdr){
        // Strict 2D DX10 material path retains authored BC mip chains.
        const bool dds=bytes.size()>=148&&bytes.compare(0,4,"DDS ")==0&&bytes.compare(84,4,"DX10")==0;
        const bool ktx=isKtx2(bytes);
        if((dds||ktx)&&bytes.size()<=32u*1024u*1024u){
            auto ci=std::make_shared<CompressedImage>();std::string error;
            if(!(dds?parseDdsTexture(bytes,*ci,error):parseKtx2(bytes,*ci,error)))return false;
            const bool hdrBlocks=ci->format==BlockFormat::BC6H_UFloat||ci->format==BlockFormat::BC6H_SFloat;
            if(hdrBlocks){
                if(ci->depth!=1||ci->threeDimensional||ci->oneDimensional||ci->arrayLayers!=1||ci->faces!=1||ci->width>4096||ci->height>4096)return false;
                out.width=ci->width;out.height=ci->height;out.rgba.clear();out.sharedRgba.reset();out.sharedRadiance16f.reset();
                out.compressed=std::move(ci);out.importedLinearRadiance=true;out.preserveAlphaCoverage=false;return true;
            }
            if(ci->depth==1&&!ci->threeDimensional&&!ci->oneDimensional&&ci->arrayLayers==1&&ci->faces==1&&
               (ci->format==BlockFormat::BC1||ci->format==BlockFormat::BC3||ci->format==BlockFormat::BC4||ci->format==BlockFormat::BC5||ci->format==BlockFormat::BC7)){
                if(ci->width>4096||ci->height>4096||!decodeBlocks(*ci,0,out.rgba))return false;
                out.width=ci->width;out.height=ci->height;out.compressed=std::move(ci);return true;
            }
        }
        return decodeImage(bytes,out);
    }
    if(bytes.size()>32u*1024u*1024u)return false;
    RadianceImage radiance;std::string error;
    if(!(exr?parseOpenExr(bytes,radiance,error,32u*1024u*1024u):parseRadianceHdr(bytes,radiance,error,32u*1024u*1024u)))return false;
    out.width=radiance.width;out.height=radiance.height;
    out.rgba.clear();out.sharedRgba.reset();out.compressed.reset();
    out.sharedRadiance16f=std::make_shared<const std::vector<uint16_t>>(std::move(radiance.rgba16f));
    out.importedLinearRadiance=true;out.preserveAlphaCoverage=false;
    return true;
}
static bool takePicture(FilePicture&& from, Image& out) {
    out.width = from.width; out.height = from.height;
    out.rgba = std::move(from.rgba);
    out.compressed = std::move(from.blocks);
    return true;
}
bool decodeImage(const std::string& bytes, Image& out) {
    FilePicture picture;
    if (isKtx2(bytes)) {
        auto ci = std::make_shared<CompressedImage>();
        std::string err;
        std::vector<uint8_t> rgba;
        if (!parseKtx2(bytes, *ci, err)) return false;
        // no CPU decoder (ASTC): usable only where the GPU samples it natively (uploadModel)
        if (!decodeBlocks(*ci, 0, rgba) && !isAstc(ci->format)) return false;
        out.width = ci->width; out.height = ci->height;
        out.rgba = std::move(rgba);
        out.compressed = std::move(ci);
        return true;
    }
    if (bytes.size() >= 4 && (bytes.compare(0, 4, "BLP1") == 0 || bytes.compare(0, 4, "BLP2") == 0)) {
#if defined(NEMI_NO_BLP)
        return false;
#else
        return decodeBlp(bytes, picture) && takePicture(std::move(picture), out);
#endif
    }
    if (bytes.size() >= 4 && bytes.compare(0, 4, "DDS ") == 0) 
        return decodeDds(bytes, picture) && takePicture(std::move(picture), out);
    int w = 0, h = 0, n = 0;
    stbi_uc* px = stbi_load_from_memory(reinterpret_cast<const stbi_uc*>(bytes.data()), int(bytes.size()), &w, &h, &n, 4);
    if (!px) return false;
    out.width = w; out.height = h;
    out.rgba.assign(px, px + size_t(w) * size_t(h) * 4);
    stbi_image_free(px);
    return true;
}

std::unique_ptr<Model> modelFromParts(const std::string& name, const std::vector<ModelPart>& parts) {
    auto m = std::make_unique<Model>();
    m->path = name;
    Node root; root.name = "root";
    m->nodes.push_back(root);
    for (const auto& part : parts) {
        const auto& sv = part.mesh->vertices();
        const auto& si = part.mesh->indices();
        Primitive p;
        p.firstIndex = uint32_t(m->indices.size());
        p.indexCount = uint32_t(si.size());
        p.material = int(m->materials.size());
        Material mat = part.material;
        if (mat.name.empty()) mat.name = part.name;
        m->materials.push_back(mat);
        const uint32_t base = uint32_t(m->vertices.size());
        // ModelVertex stream overrides and renderer LOD/geometry policies
        // require the full model-relative vertex interval for each primitive.
        // modelFromParts previously left these counts at their zero defaults.
        p.firstVertex = base;
        p.vertexCount = static_cast<uint32_t>(sv.size());
        m->vertices.resize(base + sv.size());
        solidVertices(sv, std::span(m->vertices).subspan(base));
        for (uint32_t i : si) m->indices.push_back(base + i);
        MeshDef md; md.name = part.name; md.primitives.push_back(p);
        Node n; n.name = part.name; n.parent = 0; n.mesh = int(m->meshes.size());
        // decompose a translate/scale/rotateY part transform (enough for the built-in shapes)
        setUprightNode(n, part.xf);
        m->meshes.push_back(md);
        m->nodes.push_back(n);
    }
    m->finalize();
    return m;
}

namespace {
// Normal maps can be added later by material overrides / the material library (docs/models.md), to
// any model: primitives that came without tangents but have UVs get them now, while the CPU copy
// still exists. Tangents a loader wrote are kept.
void ensureTangents(Model& m) {
    for (const auto& mesh : m.meshes)
        for (const auto& p : mesh.primitives) {
            if (p.indexCount < 3) continue;
            const auto sides = std::span(m.indices).subspan(p.firstIndex, p.indexCount);
            if (modelPartWantsTangents(m.vertices, sides)) generateTangents(m.vertices, m.indices, p.firstIndex, p.indexCount);
        }
}
} // namespace

void ModelTextureCache::invalidateSource(const std::string& path) {
    const auto key=std::filesystem::path(path).lexically_normal().generic_string();
    if(key.empty())return;
    {
        // CPU workers may still hold shared pixel leases; removing an LRU
        // entry does not invalidate those leases.
        std::lock_guard lock(mutex_);
        const auto it=decoded_.find(key);
        if(it!=decoded_.end()) {
            bytes_-=it->second.bytes;
            decoded_.erase(it);
        }
    }
    // Called only on render thread, like upload(). Existing GPU leases are
    // never mutated or destroyed at this point.
    ++sourceRevisions_[key];
}

std::string ModelTextureCache::gpuKey(const Image& image) const {
    const auto revision=sourceRevisions_.find(image.textureKey);
    const uint64_t epoch=revision==sourceRevisions_.end()?0:revision->second;
    return image.textureKey+(image.repeat?"#repeat":"#clamp")+
           (image.nearest?"#nearest":"#linear")+
           ((image.name.ends_with("_normal_bc5.dds")||image.textureKey.ends_with("_normal_bc5.dds"))?"#normalXY":"")+
           (image.alphaCoverageThreshold?"#alphaCoverage"+std::to_string(image.alphaCoverageThreshold):"")+
           "#revision"+std::to_string(epoch);
}

bool ModelTextureCache::borrowResident(Image& image) const {
    if(runtimeGraphImage(image)||image.textureKey.empty()||image.virtualFallbackMaxDimension>0||image.virtualAlphaMask.valid())return false;
    const auto key=gpuKey(image);
    const auto it=gpu_.find(key);
    if(it==gpu_.end() || !it->second.tex.valid())return false;
    image.tex=it->second.tex;
    image.textureLease=it->second.textureLease;
    image.borrowedTexture=true;
    image.gpuCompressed=it->second.gpuCompressed;image.gpuNormalXY=it->second.gpuNormalXY;
    image.alphaCoverageMipmaps=it->second.alphaCoverageMipmaps;
    image.sourcePixelGeneration=it->second.sourcePixelGeneration;
    image.rayAlphaCoverage=it->second.rayAlphaCoverage;image.rayAlphaTexture=it->second.rayAlphaTexture;
    image.uploadedAlphaVisibility=it->second.uploadedAlphaVisibility;
    image.uploadedMacroHeightVisibility=it->second.uploadedMacroHeightVisibility;
    return true;
}

void ModelTextureCache::upload(gfx::Device& dev, Image& image) {
    if(runtimeGraphImage(image)||image.virtualFallbackMaxDimension>0||image.virtualAlphaMask.valid())
        throw std::invalid_argument("runtime graph or virtual fallback image cannot enter shared file texture cache");
    const auto key=gpuKey(image);
    auto it = gpu_.find(key);
    if (it == gpu_.end()) {
        // Allocate the CPU lease/control block and map node BEFORE creating
        // a GPU texture. An allocation failure after createTexture would
        // otherwise destroy a local Image while its GPU handle is live,
        // bypassing explicit Device retirement and GPU completion fences.
        Image owner = image;
        owner.textureCache.reset();
        owner.borrowedTexture = false;
        owner.textureLease = std::make_shared<int>(0);
        auto [inserted, fresh] = gpu_.try_emplace(key, std::move(owner));
        it = inserted;
        if (fresh) {
            try {
                uploadImage(dev, it->second);
            } catch (...) {
                // uploadImage assigns a new handle only after a successful
                // createTexture; no potentially live handle is destroyed on
                // a failed Device allocation.
                if (!it->second.tex.valid()) gpu_.erase(it);
                throw;
            }
            if (!it->second.tex.valid()) {
                gpu_.erase(it);
                return;
            }
            // Protected build: zero the cache owner's plaintext copy before freeing it.
            if (!it->second.rgba.empty() && pack::isProtectedBuild()) pack::wipeBytes(it->second.rgba.data(), it->second.rgba.size());
            it->second.rgba.clear();
            it->second.sharedRgba.reset();
            it->second.sharedRadiance16f.reset();
            it->second.compressed.reset();
        }
    }
    image.textureLease = it->second.textureLease; image.tex = it->second.tex; image.gpuCompressed = it->second.gpuCompressed; image.gpuNormalXY=it->second.gpuNormalXY; image.borrowedTexture = true; image.alphaCoverageMipmaps=it->second.alphaCoverageMipmaps;
    image.sourcePixelGeneration=it->second.sourcePixelGeneration;
    image.rayAlphaCoverage=it->second.rayAlphaCoverage;image.rayAlphaTexture=it->second.rayAlphaTexture;
    image.uploadedAlphaVisibility=it->second.uploadedAlphaVisibility;
    image.uploadedMacroHeightVisibility=it->second.uploadedMacroHeightVisibility;
}
ModelTextureCache::PreparedGpuPromotion
ModelTextureCache::prepareGpuPromotion(
        const std::vector<Model*>& models,
        const std::vector<PendingImage>& appended) {
    PreparedGpuPromotion plan(*this);
    // Both existing scratch Model images and future material-override slots
    // participate in ONE preallocated set of GPU-cache owner nodes.
    const auto include=[&](const Image& image,Model* target,size_t index) {
        if(runtimeGraphImage(image)||image.virtualFallbackMaxDimension>0||image.virtualAlphaMask.valid()||
           image.textureCache.get()!=this || image.borrowedTexture ||
           !image.tex.valid() || image.textureKey.empty())
            return;
        const auto key=gpuKey(image);
        Image* owner=nullptr;
        if(auto resident=gpu_.find(key);resident!=gpu_.end()) {
            owner=&resident->second;
        } else {
            auto [it,inserted]=plan.pending_.try_emplace(key);
            if(inserted) {
                // Copying the descriptor does NOT transfer GPU ownership:
                // the original Model/staged image retains its handle
                // until the plan successfully commits.
                Image prepared=image;
                prepared.textureCache.reset();
                prepared.borrowedTexture=false;
                prepared.textureLease=std::make_shared<int>(0);
                prepared.rgba.clear();
                prepared.sharedRgba.reset();
                prepared.sharedRadiance16f.reset();
                prepared.compressed.reset();
                it->second=std::move(prepared);
            }
            owner=&it->second;
        }
        plan.bindings_.push_back({target,index,owner});
    };
    for(Model* model:models) {
        if(!model)continue;
        for(size_t i=0;i<model->images.size();++i)
            include(model->images[i],model,i);
    }
    for(const auto& proposed:appended) {
        if(!proposed.model || !proposed.staged ||
           proposed.appendIndex<proposed.model->images.size())
            throw std::invalid_argument("invalid speculative material image reference");
        include(*proposed.staged,proposed.model,proposed.appendIndex);
    }
    plan.redundant_.reserve(plan.bindings_.size());
    return plan;
}

std::vector<Image> ModelTextureCache::PreparedGpuPromotion::commit() {
    if(committed_ || !cache_)
        throw std::logic_error("shared GPU texture plan already committed");
    // All map keys are checked before the first node is transferred.
    // A host that interleaves another cache publication must retry staging.
    for(const auto& [key,owner]:pending_) {
        (void)owner;
        if(cache_->gpu_.contains(key))
            throw std::logic_error("shared GPU texture key changed during staging: "+key);
    }
    // Material image slots are appended immediately before commit().
    // Validate all indices BEFORE mutating shared GPU residency.
    for(const auto& binding:bindings_)
        if(!binding.model ||
           binding.index>=binding.model->images.size()||
           runtimeGraphImage(binding.model->images[binding.index]))
            throw std::logic_error("speculative file image was not committed or changed ownership");
    // Merging preallocated std::map nodes does not create a new GPU object.
    // Image* pointers into moved map nodes remain stable.
    cache_->gpu_.merge(pending_);
    for(const auto& binding:bindings_) {
        Image& image=binding.model->images[binding.index];
        const Image& owner=*binding.sharedOwner;
        if(image.tex.valid() && image.tex!=owner.tex) {
            Image retired;
            retired.tex=image.tex;
            retired.borrowedTexture=false;
            // No allocation: redundant_ capacity was reserved in prepare.
            redundant_.push_back(std::move(retired));
        }
        image.tex=owner.tex;
        image.textureLease=owner.textureLease;
        image.borrowedTexture=true;
        image.gpuCompressed=owner.gpuCompressed;image.gpuNormalXY=owner.gpuNormalXY;
        image.sourcePixelGeneration=owner.sourcePixelGeneration;
        image.alphaCoverageMipmaps=owner.alphaCoverageMipmaps;
        image.rayAlphaCoverage=owner.rayAlphaCoverage;image.rayAlphaTexture=owner.rayAlphaTexture;
        image.uploadedAlphaVisibility=owner.uploadedAlphaVisibility;
        image.uploadedMacroHeightVisibility=owner.uploadedMacroHeightVisibility;
    }
    committed_=true;
    return std::move(redundant_);
}

void ModelTextureCache::trim(gfx::Device& dev) {
    for(auto it=gpu_.begin();it!=gpu_.end();) {
        if(it->second.textureLease && it->second.textureLease.use_count()==1) {
            if(it->second.tex.valid())dev.destroyTexture(it->second.tex);
            it=gpu_.erase(it);
        } else ++it;
    }
    // Residency reclamation is infrequent, unlike normal image reads.
    // Clear decoded source pixels too: sharedRgba leases held by a pending
    // upload remain valid even after their map entry is removed. This can
    // return up to the configured 64 MiB CPU LRU budget to the allocator.
    std::lock_guard lock(mutex_);
    decoded_.clear();
    bytes_ = 0;
}
void ModelTextureCache::shutdown(gfx::Device& dev) {
    for (auto& [key, image] : gpu_) if (image.tex.valid()) dev.destroyTexture(image.tex);
    gpu_.clear();
    sourceRevisions_.clear();
    std::lock_guard lock(mutex_); decoded_.clear(); bytes_ = 0;
}

void prepareModelUpload(Model& m) {
    if (m.uploadPrepared || m.vertices.empty()) return;

    // One shared engine path for game clients, editor previews, tools and all model formats.
    // Geometry compaction is opt-in because arbitrary client-side pose changes cannot
    // be inferred from a static glTF/FBX hierarchy. An asset policy may declare
    // preserveNodes, and individual nodes can be tagged runtimeMutable.
    const auto countPrimitives = [&]() {
        size_t total = 0;
        for (const auto& node : m.nodes)
            if (node.mesh >= 0 && size_t(node.mesh) < m.meshes.size())
                total += m.meshes[size_t(node.mesh)].primitives.size();
        return total;
    };
    m.batching.primitivesBefore = countPrimitives();
    m.batching.compacted = false;
    // Opt-in experiment for rigid multi-part assets (cars, props). The merge
    // algorithm itself rejects skinned, animated, morph, variant, LOD and
    // runtimeMutable nodes. Leave disabled by default: untagged client-side
    // node animation cannot be inferred from imported model metadata.
    const char* automaticRigid = std::getenv("NEMI_AUTO_RIGID_MERGE");
    const bool rigidMerge = m.batching.mergeRigid ||
        (automaticRigid && std::strcmp(automaticRigid, "1") == 0);
    m.batching.reason = rigidMerge ? "" : "rigid compaction not enabled for asset";
    if (rigidMerge) {
        ModelMergeOptions options;
        options.maxExtent = m.batching.maxExtent;
        options.keepNodes = m.batching.preserveNodes;
        const auto merged = mergeStaticPrimitives(m, options);
        m.batching.compacted = merged.merged;
        m.batching.reason = merged.reason;
    }
    m.batching.primitivesAfter = countPrimitives();
    if (automaticRigid && std::strcmp(automaticRigid, "1") == 0 &&
        m.batching.compacted && m.batching.primitivesAfter < m.batching.primitivesBefore) {
        std::fprintf(stderr, "[rigid-merge] model=%s before=%zu after=%zu\n",
            m.path.c_str(), m.batching.primitivesBefore, m.batching.primitivesAfter);
    }

    // Generate missing imported LODs after final source tangents are
    // prepared, but before shadow/material batching and GPU upload. This
    // preserves LOD0 tangent values: the coarse index streams reuse the
    // original vertices and must not recompute their normals/tangents.
    ensureTangents(m);
    // Missing imported LODs are generated once per CPU model preparation,
    // before shadow/material batches and before GPU geometry upload.
    // Node hierarchy and LOD0 mesh data remain unchanged. An external
    // asset policy or NEMI_AUTOLOD=off restores authored-only behavior.
#ifdef NEMI_RUNTIME_AUTOLOD
    const char* lodFlag = std::getenv("NEMI_AUTOLOD");
    if (!lodFlag || (std::strcmp(lodFlag, "off") != 0 &&
                     std::strcmp(lodFlag, "0") != 0))
        generateMissingModelLods(m);
    else {
        m.autoLod.attempted = true;
        m.autoLod.reason = "disabled by NEMI_AUTOLOD";
    }
#else
    m.autoLod.attempted = true;
    m.autoLod.reason = "runtime automatic LOD disabled at build time";
#endif
    if (const char* trace = std::getenv("NEMI_AUTOLOD_TRACE"); trace && std::strcmp(trace, "1") == 0 &&
        isNativeModelFormat(m.path)) {
        std::fprintf(stderr, "[auto-lod] model=%s meshes=%zu generated=%zu added-indices=%llu reason=%s\n",
            m.path.c_str(), m.meshes.size(), m.autoLod.generatedLevels,
            (unsigned long long)m.autoLod.addedIndices, m.autoLod.reason.c_str());
    }

        const char* shadowBatches = std::getenv("NEMI_AUTO_SHADOW_BATCHES");
        if (!shadowBatches || std::string(shadowBatches) != "off") prepareShadowBatches(m);
        const char* materialBatches = std::getenv("NEMI_AUTO_MATERIAL_BATCHES");
        if (!materialBatches || std::string(materialBatches) != "off") prepareMaterialBatches(m);
    m.uploadPrepared = true;
    m.markGeometryChanged(); // runtime LOD / static / shadow / material batches
}

bool uploadModel(gfx::Device& dev, Model& m, bool keepCpu,
                 bool publishSharedTextures, bool keepPickingGeometry, bool immutableVertexFetchOnly) {
    const bool hasCpuVertices = !m.vertices.empty();
    const bool needsGpuBuffers = hasCpuVertices || !m.indices.empty() ||
        m.vb.valid() || m.ib.valid() || bool(m.geometryPoolPage);
    // Recover an incomplete previous standalone upload without mistaking its
    // orphan VB/IB for a fully initialized Model. A shared-page Model always
    // acquires both handles together and must be released by its owner.
    if (m.vb.valid() != m.ib.valid()) {
        if (m.geometryPoolPage) return false;
        if (m.vb.valid()) dev.destroyBuffer(m.vb);
        if (m.ib.valid()) dev.destroyBuffer(m.ib);
        m.vb = {}; m.ib = {};
    }
    // CPU preparation can create morph aliases. Preflight the FINAL model
    // topology before allocating a single GPU buffer/texture.
    if(hasCpuVertices && !m.vb.valid())prepareModelUpload(m);
    if(!modelFacesGood(m))return false;
    const bool newGraphGeometryUpload=hasCpuVertices&&!m.vb.valid();
    const bool hadMorphTexture=m.morphTex.valid();
    if (hasCpuVertices && !m.vb.valid()) {
        if (!uploadModelToGeometryPool(dev, m)) {
            gfx::BufferDesc vb; vb.type = gfx::BufferType::Vertex; vb.size = m.vertices.size() * sizeof(ModelVertex); vb.data = m.vertices.data(); vb.label = m.path.c_str();
            if (immutableVertexFetchOnly && !keepCpu && !keepPickingGeometry &&
                dev.info().backend == gfx::Backend::GLES3 && canSplitStaticVertices(m))
                vb.vertexPlanes = &modelVertexPlanes;
            const gfx::BufferHandle newVb = dev.createBuffer(vb);
            if (!newVb.valid()) return false; // keep CPU arrays for retry
            gfx::BufferDesc ib; ib.type = gfx::BufferType::Index; ib.size = m.indices.size() * sizeof(uint32_t); ib.data = m.indices.data();
            const gfx::BufferHandle newIb = dev.createBuffer(ib);
            if (!newIb.valid()) {
                dev.destroyBuffer(newVb);
                return false; // do not publish a half-uploaded Model
            }
            m.vb = newVb;
            m.ib = newIb;
        }
    }
    if(hasCpuVertices && !m.geometryPoolPage &&
       (!m.vb.valid() || !m.ib.valid()))
        return false;
    if(newGraphGeometryUpload){
        // The CPU arrays still describe the exact newly uploaded VB/IB.
        // An optional certificate failure never fails the ordinary upload.
        m.macroSurfaceRayPlanarCatalog=macro::captureSurfaceRayPlanarCatalog(m);
    }
    // How the model uses each picture: for the test of alpha, for clicks and for rays.
    const ModelImageUses uses=modelImageUses(m,keepPickingGeometry);
    const char* coverageOption=std::getenv("NEMI_ALPHA_COVERAGE_MIPS");
    const bool coverageEnabled=!(coverageOption&&std::strcmp(coverageOption,"0")==0);
    for(size_t i=0;i<m.images.size();++i) {
        auto& image=m.images[i];
        if(!image.tex.valid()) {
            const bool eligible=coverageEnabled&&image.preserveAlphaCoverage&&!image.nearest&&!image.compressed&&image.virtualFallbackMaxDimension==0;
            image.alphaCoverageThreshold=eligible?uses[i].threshold:0;
            image.alphaCoverageMipmaps=false;
        }
    }
    // Keep auto retention bounded per Model. Explicit Image opt-ins are
    // still per-image bounded. A cache hit without an existing receipt
    // remains uncertified rather than creating duplicate GPU storage.
    ModelHeightRoom heightRoom(m);
    size_t imageIndex=0;
    for (auto& img : m.images) {
        if(img.proceduralGraphRetired){++imageIndex;continue;}
        // Resident procedural outputs are exclusively owned. Never reupload
        // or substitute a shared file texture under the same generation.
        if(runtimeGraphImage(img)){
            if(!img.tex.valid()||img.textureCache||img.borrowedTexture||img.textureLease||
               !img.textureKey.empty())return false;
            ++imageIndex;continue;
        }
        // Exact retained nearest-mask upload provenance. Move the private
        // RGBA bytes into an immutable generation before any cache/upload.
        // Never retroactively certify an already-resident GPU texture.
        if(keepPickingGeometry&&uses[imageIndex].clicks&&!img.tex.valid()&&img.nearest&&
           !img.compressed&&!img.importedLinearRadiance&&!img.virtualFallbackMaxDimension&&
           !img.sharedRgba&&!img.rgba.empty()&&img.width>0&&img.height>0&&
           img.width<=4096&&img.height<=4096&&img.rgba.size()==size_t(img.width)*size_t(img.height)*4u)
            img.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::move(img.rgba));
        if(!img.tex.valid()&&uses[imageIndex].holes)img.retainAlphaVisibility=true;
        if(!img.tex.valid()&&uses[imageIndex].heights&&!img.retainMacroHeightVisibility)img.retainMacroHeightVisibility=heightRoom.take(img);
        const auto previousTexture = img.tex;
        // Reduced VT fallbacks are per-Image resources and must not borrow
        // the full-resolution shared texture cache entry. Speculative model
        // publication still keeps transactional GPU ownership and retirement.
        if (img.virtualFallbackMaxDimension > 0) {
            uploadImage(dev, img);
        } else if (img.textureCache && publishSharedTextures) {
            img.textureCache->upload(dev, img);
        } else if (img.textureCache && img.textureCache->borrowResident(img)) {
            // Existing shared lease: a speculative Model does not own it.
        } else {
            // Speculative cache miss: use a dedicated transaction-owned image.
            // Do not publish this resource into shared cache before commit.
            uploadImage(dev, img);
        }
        if (!(previousTexture == img.tex))
            m.markMaterialChanged(); // texture binding changed during upload
        // A derived height chart is optional presentation data. A failed
        // allocation must not reject an otherwise valid source model.
        if(img.macroNormalRelief&&!img.tex.valid()){++imageIndex;continue;}
        // A reduced VT fallback must materialize even when it has no resident
        // shared source. Other known-size images must also have GPU storage.
        if ((img.virtualFallbackMaxDimension > 0 ||
             (img.width > 0 && img.height > 0)) && !img.tex.valid())
            return false;
        if (!keepCpu && !uses[imageIndex].clicks) {
            // Release CPU pixels only after successful upload. swap cannot
            // throw like shrink_to_fit, keeping rollback deterministic.
            // Protected build (docs/protected-build.md): zero the decoded pixels first, so the
            // freed heap block holds no plaintext copy of encrypted content.
            if (!img.rgba.empty() && pack::isProtectedBuild()) pack::wipeBytes(img.rgba.data(), img.rgba.size());
            std::vector<uint8_t>{}.swap(img.rgba);
            img.compressed.reset();
            img.sharedRgba.reset();
            img.sharedRadiance16f.reset();
        }
        ++imageIndex;
    }
    if(!uploadFaces(dev,m))return false;
    // The certificate must match the actual newly assigned morph texture
    // offsets, not a pre-upload layout. A pre-existing morph texture has
    // no new-content proof here, so do not certify its morph data.
    if(newGraphGeometryUpload&&!hadMorphTexture)
        m.sunVsmSkinCatalog=captureSunVsmSkinCatalog(m);
    if (!keepCpu && !keepPickingGeometry) {
        // Never discard morph deltas before a successful GPU morph texture
        // allocation. Failed uploads retain their CPU source for diagnostics
        // and safe retry/rollback by the host.
        if (m.morphTex.valid()) {
            for (auto& mesh : m.meshes)
                for (auto& p : mesh.primitives)
                    if (p.morphTargets > 0 && !p.morphDeltas.empty()) {
                        std::vector<float>{}.swap(p.morphDeltas);
                    }
        }
        std::vector<ModelVertex>{}.swap(m.vertices);
        std::vector<uint32_t>{}.swap(m.indices);
    }
    // Validate original upload request after possible CPU pixel cleanup.
    return !needsGpuBuffers || bool(m.geometryPoolPage) ||
           (m.vb.valid() && m.ib.valid());
}

bool uploadStandaloneImage(gfx::Device& dev, Image& image) {
    uploadImage(dev,image);
    return image.tex.valid();
}

int addImage(gfx::Device& dev, Model& m, Image img) {
    if(runtimeGraphImage(img)||img.macroNormalRelief)return -1; // use owning publication path
    for(size_t i=0;i<m.images.size();++i)
        if(!m.images[i].macroNormalRelief&&!img.name.empty()&&m.images[i].name==img.name){
            if(runtimeGraphImage(m.images[i]))return -1;
            return int(i);
        }
    // Preallocate Model storage before allocating a GPU texture; a vector
    // growth failure after createTexture could otherwise drop a live handle.
    m.images.reserve(m.images.size()+1);
    uploadImage(dev, img);
    if (!img.tex.valid()) return -1; // never publish an invalid material index
    // Empty-vector swap frees CPU pixels without a potentially throwing
    // shrink_to_fit after the new GPU resource has been allocated.
    std::vector<uint8_t>{}.swap(img.rgba);
    img.sharedRadiance16f.reset();
    m.images.push_back(std::move(img));
    m.markMaterialChanged(); // new texture may be selected by model materials
    return int(m.images.size() - 1);
}

void appendModelOwnedGpuMemory(const Model& m,
                               GpuOwnedMemoryCounter& counter) {
    // Shared pooled geometry is owned and counted by GlobalGeometryPool.
    if (!m.geometryPoolPage) {
        counter.buffer(m.vb);
        counter.buffer(m.ib);
    }
    for (const auto& image : m.images)
        // releaseModel frees precisely those images whose GPU handle is
        // not leased from another owner; mirror its actual ownership flag.
        if (!image.borrowedTexture)
            counter.texture(image.tex);
    counter.texture(m.morphTex);
    counter.texture(m.baked.tex);
}

void releaseModel(gfx::Device& dev, Model& m) {
    // Revoke source image provenance before any native handle is destroyed.
    m.imageAliasEpoch.invalidate();
    if (m.geometryPoolPage) releaseModelGeometryPool(dev, m);
    else {
        if (m.vb.valid()) dev.destroyBuffer(m.vb);
        if (m.ib.valid()) dev.destroyBuffer(m.ib);
    }
    m.vb = {}; m.ib = {};
    for (auto& img : m.images) {
        if (img.tex.valid() && !img.borrowedTexture) dev.destroyTexture(img.tex);
        if (img.virtualAlphaMask.valid())
            dev.destroyTexture(img.virtualAlphaMask);
        img.virtualAlphaMask={};
        img.tex = {};
        img.invalidateRayAlphaCoverage();
        img.uploadedAlphaVisibility.reset();
        img.uploadedMacroHeightVisibility.reset();
        img.sourcePixelGeneration.reset();
        // Drop the shared cache lease at explicit release, not only when the
        // Model object itself happens to be destroyed. The texture cache's
        // trim() can then free images no remaining model references.
        img.textureLease.reset();
        img.borrowedTexture = false;
    }
    if (m.morphTex.valid()) dev.destroyTexture(m.morphTex);
    if (m.baked.tex.valid()) dev.destroyTexture(m.baked.tex);
    m.morphTex = {}; m.baked = Model::Baked{};
    m.markGeometryChanged(); // later upload may reuse the same GPU handle values
    m.markMaterialChanged(); // texture bindings removed; handles may be reused
}

} // namespace nemi::render
