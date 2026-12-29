// The files are read in Fledge: engine/fledge/people_files.fdg.
#include "HumanImport.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <bit>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
void require(bool condition,const char* message){
    if(!condition)throw std::invalid_argument(message);
}
void need(int failed) {
    if (failed != 0) throw std::invalid_argument(nemi_fdg_error());
}
// The manifest as people_files.fdg reads it.
std::vector<std::string> row(const HumanImportManifest& m) {
    std::vector<std::string> out{std::to_string(m.version), m.modelPath, m.dnaPath, m.appearancePath, m.morphPath, m.scalpColliderMesh,
                                 m.authoredHair ? "1" : "0", std::to_string(m.facialLods.size()), std::to_string(m.routes.size())};
    for (const auto& lod : m.facialLods) out.insert(out.end(), {lod.meshName, lod.sourceMeshName, lod.mappingPath});
    for (const auto& route : m.routes)
        out.insert(out.end(), {std::to_string(int(route.channel)), route.targetName, std::to_string(std::bit_cast<std::uint32_t>(route.gain))});
    for (const auto& [name, surface] : m.materials) out.insert(out.end(), {name, std::to_string(int(surface))});
    return out;
}
void fillMissingPrimitiveRanges(render::Model& model) {
    for (auto& mesh : model.meshes)
        for (auto& p : mesh.primitives) {
            if (!p.indexCount || p.vertexCount) continue;
            const std::size_t begin = p.firstIndex;
            require(begin <= model.indices.size() && std::size_t(p.indexCount) <= model.indices.size() - begin, "VIVID import: primitive indices exceed model array");
            std::int32_t ends[2];
            require(nemi_fdg_vertex_range(view(std::span(model.indices).subspan(begin, p.indexCount)), std::int32_t(model.vertices.size()), items(std::span(ends))),
                    "VIVID import: primitive vertex index out of bounds");
            p.firstVertex = std::uint32_t(ends[0]);
            p.vertexCount = std::uint32_t(ends[1] - ends[0] + 1); // conservative interval for shared vertices
        }
}
SparseMorphLibrary morphs(const std::string& source, std::size_t known, std::size_t vertices) {
    std::vector<MorphTargetInput> targets;
    const ThreadMemory memory;
    fl_arr_ShapeDelta all{};
    need(nemi_fdg_person_shapes(given(source), std::int64_t(known), {[](void* user, fl_str name, std::int32_t count) {
        auto& list = *static_cast<std::vector<MorphTargetInput>*>(user);
        list.push_back({text(name), std::vector<MorphDelta>(std::size_t(count))});
    }, &targets}, &all));
    static_assert(sizeof(MorphDelta) == sizeof(*all.ptr));
    const auto* at = reinterpret_cast<const MorphDelta*>(all.ptr);
    for (auto& target : targets) {
        std::copy(at, at + target.deltas.size(), target.deltas.begin());
        at += target.deltas.size();
    }
    return SparseMorphLibrary::compile(vertices, std::move(targets));
}

std::string file(const render::FileReader& read,
                 const std::string& path,std::size_t limit) {
    std::string source;
    if(!read(path,source))throw std::runtime_error("VIVID import: cannot read "+path);
    if(source.size()>limit)throw std::runtime_error("VIVID import: file size budget exceeded");
    return source;
}
} // namespace

void HumanImportManifest::validate() const {
    const auto texts = row(*this);
    const ThreadMemory memory;
    need(nemi_fdg_person_check(GivenTexts(texts)));
}
HumanImportManifest HumanImportManifest::fromJson(const Json& src) {
    const std::string from = src.dump(-1);
    const ThreadMemory memory;
    fl_arr_str out{};
    need(nemi_fdg_person_read(given(from), &out));
    const auto t = texts(out);
    HumanImportManifest m;
    m.version = std::uint32_t(std::stoul(t[0]));
    m.modelPath = t[1], m.dnaPath = t[2], m.appearancePath = t[3], m.morphPath = t[4], m.scalpColliderMesh = t[5];
    m.authoredHair = t[6] == "1";
    std::size_t at = 9;
    for (int n = std::stoi(t[7]); n > 0; --n, at += 3) m.facialLods.push_back({t[at], t[at + 1], t[at + 2]});
    for (int n = std::stoi(t[8]); n > 0; --n, at += 3)
        m.routes.push_back({Channel(std::stoi(t[at])), t[at + 1], std::bit_cast<float>(std::uint32_t(std::stoul(t[at + 2])))});
    for (; at < t.size(); at += 2) m.materials.emplace(t[at], HumanSurface(std::stoi(t[at + 1])));
    return m;
}
Json HumanImportManifest::toJson() const {
    const auto texts = row(*this);
    const ThreadMemory memory;
    fl_str out{};
    need(nemi_fdg_person_write(GivenTexts(texts), &out));
    return Json::parse(text(out));
}
SparseMorphLibrary parseHumanMorphs(const Json& json, std::size_t vertices) {
    return morphs(json.dump(-1), vertices, vertices);
}

HumanImportedAsset importHumanAsset(const HumanImportManifest& m,
                                   const render::FileReader& reader) {
    m.validate();
    HumanImportedAsset out;
    if(!m.dnaPath.empty())
        out.dna=HumanDNA::fromJson(Json::parse(file(reader,m.dnaPath,1024*1024)));
    else out.dna=HumanDNA{};
    // render::loadModel dispatches to the engine's glTF/FBX/OBJ readers.
    // Texture dependencies use the same caller-supplied FileReader.
    out.model=render::loadModel(m.modelPath,reader);
    if(!out.model || out.model->vertices.empty())
        throw std::runtime_error("VIVID import: model has no CPU vertices");
    fillMissingPrimitiveRanges(*out.model);
    const std::size_t importedVertices=out.model->vertices.size();
    out.sourceVertexCount=importedVertices;
    // Input vertex IDs belong to the imported mesh, never a reordered
    // post-processing mesh. Tangents may be regenerated, positions must not
    // silently change or a morph can deform the wrong point.
    std::vector<render::float3> sourcePositions;
    sourcePositions.reserve(importedVertices);
    for(const auto& v:out.model->vertices)sourcePositions.push_back(v.pos);
    const std::string shapes=m.morphPath.empty()?std::string():file(reader,m.morphPath,64ull*1024ull*1024ull);

    render::prepareModelUpload(*out.model);
    // Model preparation may append generated LOD/batched vertices but must
    // not shrink source vertex indices. If it does, fail rather than applying
    // facial corrections to the wrong vertices.
    if(out.model->vertices.size()<importedVertices)
        throw std::runtime_error("VIVID import: preparation invalidated source vertices");
    for(std::size_t i=0;i<importedVertices;++i) {
        const auto& before=sourcePositions[i];
        const auto& after=out.model->vertices[i].pos;
        if(before.x!=after.x || before.y!=after.y || before.z!=after.z)
            throw std::runtime_error("VIVID import: preparation reordered/deformed source vertex indices");
    }
    fillMissingPrimitiveRanges(*out.model);
    if(m.morphPath.empty())
        out.facialShapes=SparseMorphLibrary::compile(out.model->vertices.size(),{});
    else {
        // Source shapes target original vertex IDs. After preparation the
        // generated model-relative stream can be longer but keeps originals.
        out.facialShapes=morphs(shapes,importedVertices,out.model->vertices.size());
    }
    out.facialBinding=FaceShapeBinding::compile(out.facialShapes,m.routes);
    out.rig=HumanRigBinding::compile(*out.model,out.dna.rig);
    for(const auto& [name,category]:m.materials) {
        auto match=out.model->findMaterial(name);
        if(match<0)
            throw std::runtime_error("VIVID import: unknown material "+name);
        out.model->materials[std::size_t(match)]=humanMaterialFromSource(
            category,out.dna,out.model->materials[std::size_t(match)]);
    }
    if(!m.appearancePath.empty()) {
        std::string bytes;
        require(reader(m.appearancePath,bytes)&&bytes.size()<=128*1024,"VIVID appearance unavailable/too large");
        out.appearance=HumanAppearance::fromJson(Json::parse(bytes));
        applyHumanAppearance(*out.model,*out.appearance);
    }
    return out;
}
} // namespace nemi::vivid
