// The files are read in Fledge: engine/fledge/people_files.fdg.
#include "HumanImport.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/JsonOut.h"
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
// The manifest as people_files.fdg takes it: one text, and numbers with the places of its pieces.
struct Row {
    std::string text;
    std::vector<std::int32_t> n;

    void piece(const std::string& s) {
        n.push_back(std::int32_t(text.size()));
        text += s;
        n.push_back(std::int32_t(text.size()));
    }
    explicit Row(const HumanImportManifest& m) {
        text.reserve(1024);
        n.reserve(15 + m.facialLods.size() * 6 + m.routes.size() * 4 + m.materials.size() * 3);
        n = {std::int32_t(m.version), m.authoredHair, std::int32_t(m.facialLods.size()), std::int32_t(m.routes.size()), std::int32_t(m.materials.size())};
        for (const auto* path : {&m.modelPath, &m.dnaPath, &m.appearancePath, &m.morphPath, &m.scalpColliderMesh}) piece(*path);
        for (const auto& lod : m.facialLods) piece(lod.meshName), piece(lod.sourceMeshName), piece(lod.mappingPath);
        for (const auto& route : m.routes) {
            n.insert(n.end(), {std::int32_t(route.channel), std::bit_cast<std::int32_t>(route.gain)});
            piece(route.targetName);
        }
        for (const auto& [name, surface] : m.materials) {
            n.push_back(std::int32_t(surface));
            piece(name);
        }
    }
};
Items letters(std::string_view s) { return items(std::span(reinterpret_cast<const std::uint8_t*>(s.data()), s.size())); }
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
    const Row row(*this);
    const SmallMemory memory;
    need(nemi_fdg_person_check(letters(row.text), items(std::span(row.n))));
}
HumanImportManifest HumanImportManifest::fromJson(const Json& src) {
    JsonRows doc;
    doc.add(src);
    const ThreadMemory memory;
    fl_arr_int out{};
    need(nemi_fdg_person_read(letters({doc.texts.data(), doc.texts.size()}), items(std::span(doc.rows)), &out));
    const std::int32_t* n = out.ptr;
    const auto next = [&] { return *n++; };
    const auto piece = [&] {
        const auto from = std::size_t(next());
        return std::string(doc.texts.data() + from, std::size_t(next()) - from);
    };
    HumanImportManifest m;
    m.version = std::uint32_t(next());
    m.authoredHair = next() != 0;
    const int lods = next(), routes = next(), materials = next();
    for (auto* path : {&m.modelPath, &m.dnaPath, &m.appearancePath, &m.morphPath, &m.scalpColliderMesh}) *path = piece();
    m.facialLods.resize(std::size_t(lods));
    for (auto& lod : m.facialLods) lod.meshName = piece(), lod.sourceMeshName = piece(), lod.mappingPath = piece();
    m.routes.resize(std::size_t(routes));
    for (auto& route : m.routes) {
        route.channel = Channel(next());
        route.gain = std::bit_cast<float>(next());
        route.targetName = piece();
    }
    for (int i = 0; i < materials; ++i) {
        const auto surface = HumanSurface(next());
        m.materials.emplace(piece(), surface);
    }
    return m;
}
Json HumanImportManifest::toJson() const {
    const Row row(*this);
    const ThreadMemory memory;
    fl_arr_int out{};
    need(nemi_fdg_person_write(letters(row.text), items(std::span(row.n)), &out));
    return fledge::jsonFrom(out);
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
