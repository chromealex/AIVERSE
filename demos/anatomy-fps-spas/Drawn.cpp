#include "Drawn.h"

#include "engine/render/MeshBuilder.h"
#include "fledge/generated/nemi_anatomy_fdg.h"
#include <algorithm>
#include <cstring>
#include <map>
#include <sstream>

namespace nemi::demo::anatomy_fps::drawn {
namespace {

// Gives back what the calls of this thread left.
struct Memory {
    ~Memory() { nemi_anatomy_fdg_thread_end(); }
};

fl_str given(std::string_view text) {
    return {text.data(), int64_t(text.size())};
}

std::vector<std::string> lines(const fl_str& text) {
    std::vector<std::string> out;
    std::istringstream in(std::string(text.ptr, size_t(text.len)));
    for (std::string line; std::getline(in, line);) out.push_back(line);
    return out;
}

template<class Out, class List> std::vector<Out> copied(const List& list) {
    static_assert(sizeof(Out) == sizeof(*list.ptr));
    const auto* first = reinterpret_cast<const Out*>(list.ptr);
    return std::vector<Out>(first, first + list.len);
}

} // namespace

std::vector<render::Image> picture(std::string_view name, int size, uint32_t seed) {
    const Memory memory;
    const fl_arr_u8 bytes = nemi_anatomy_picture(given(name), size, int32_t(seed));
    const int64_t each = int64_t(size) * size * 4;
    std::vector<render::Image> out;
    for (int64_t at = 0; at + each <= bytes.len; at += each) {
        render::Image& image = out.emplace_back();
        image.name = std::string(name) + "." + std::to_string(out.size() - 1);
        image.width = image.height = size;
        image.rgba.assign(bytes.ptr + at, bytes.ptr + at + each);
    }
    return out;
}

std::shared_ptr<audio::Clip> sound(std::string_view name) {
    const Memory memory;
    auto clip = std::make_shared<audio::Clip>();
    clip->channels = 1;
    clip->sampleRate = 44100;
    clip->pcm = copied<int16_t>(nemi_anatomy_sound(given(name)));
    clip->rms = audio::measureRms(*clip);
    return clip;
}

Thing thing(std::string_view name, const std::function<int(render::Model&, int look)>& material, int look) {
    const Memory memory;
    Thing out;
    out.model = std::make_unique<render::Model>();
    render::Model& model = *out.model;
    model.path = name;
    model.vertices = copied<render::ModelVertex>(nemi_anatomy_corners(given(name), look));
    model.indices = copied<uint32_t>(nemi_anatomy_indices(given(name)));

    const std::vector<std::string> names = lines(nemi_anatomy_names(given(name), false));
    const fl_arr_AnatomyNode nodes = nemi_anatomy_nodes(given(name));
    for (int64_t i = 0; i < nodes.len; ++i) {
        const AnatomyNode& from = nodes.ptr[i];
        render::Node node;
        node.name = names[size_t(i)];
        node.mesh = int(i);
        node.parent = from.parent;
        node.t = {from.x, from.y, from.z};
        node.runtimeMutable = true;
        model.meshes.emplace_back().name = node.name;
        model.nodes.push_back(std::move(node));
        if (from.parent >= 0) model.nodes[size_t(from.parent)].children.push_back(int(i));
        out.nodes.push_back({from.zone, from.cover != 0});
    }
    if (model.nodes.empty()) {
        render::Node node;
        node.name = name;
        node.mesh = 0;
        model.meshes.emplace_back().name = name;
        model.nodes.push_back(std::move(node));
    }

    std::map<int, int> materials;
    const fl_arr_AnatomyPart parts = nemi_anatomy_parts(given(name), look);
    for (int64_t i = 0; i < parts.len; ++i) {
        const AnatomyPart& part = parts.ptr[i];
        if (!materials.count(part.look)) materials[part.look] = material(model, part.look);
        render::Primitive primitive;
        primitive.material = materials[part.look];
        primitive.firstVertex = uint32_t(part.first_corner);
        primitive.vertexCount = uint32_t(part.corners);
        primitive.firstIndex = uint32_t(part.first_index);
        primitive.indexCount = uint32_t(part.indices);
        model.meshes[size_t(part.mesh)].primitives.push_back(primitive);
    }
    return out;
}

std::unique_ptr<render::Model> weapon(std::string_view name) {
    Thing made = thing(name, [](render::Model&, int look) { return look; });
    render::Model& model = *made.model;
    // Drawn once for all weapons.
    static const std::vector<render::Image> images = [] {
        std::vector<render::Image> out = picture("steel", 128);
        for (render::Image& image : picture("poly", 128)) out.push_back(std::move(image));
        return out;
    }();
    model.images = images;
    const Memory memory;
    const fl_arr_AnatomyLook looks = nemi_anatomy_looks(given(name));
    const std::vector<std::string> names = lines(nemi_anatomy_names(given(name), true));
    for (int64_t i = 0; i < looks.len; ++i) {
        const AnatomyLook& look = looks.ptr[i];
        render::Material& material = model.materials.emplace_back();
        material.name = names[size_t(i)];
        material.baseColor = {look.r, look.g, look.b, 1.0f};
        material.metallic = look.metal;
        material.roughness = look.rough;
        material.normalScale = 0.85f;
        material.emissive = {look.glow_r, look.glow_g, look.glow_b};
        material.emissiveStrength = look.glow;
        material.castShadow = false;
        if (look.picture > 0) {
            material.baseTex = (look.picture - 1) * 3;
            material.normalTex = material.baseTex + 1;
            material.mrTex = material.baseTex + 2;
        }
    }
    addTangents(model);
    keepApart(model);
    model.finalize();
    return std::move(made.model);
}

void addTangents(render::Model& model) {
    for (const auto& mesh : model.meshes) {
        for (const auto& part : mesh.primitives) {
            render::generateTangents(model.vertices, model.indices, part.firstIndex, part.indexCount);
        }
    }
}

void keepApart(render::Model& model) {
    model.batching.autoLod = false;
    model.batching.mergeRigid = false;
    model.batching.geometryPoolPolicy = render::Model::Batching::GeometryPoolPolicy::Dedicated;
    model.batching.allowGeometryPool = false;
}

fledge::BreakMesh breakable(std::string_view name) {
    const Memory memory;
    fledge::BreakMesh out;
    const fl_arr_AnatomyCorner corners = nemi_anatomy_corners(given(name), 0);
    for (int64_t i = 0; i < corners.len; ++i) {
        const AnatomyCorner& from = corners.ptr[i];
        out.corners.push_back({{from.x, from.y, from.z}, {from.nx, from.ny, from.nz}, {from.u, from.v}, {from.tx, from.ty, from.tz, from.tw}});
    }
    const fl_arr_int indices = nemi_anatomy_indices(given(name));
    for (int64_t i = 0; i + 2 < indices.len; i += 3) {
        out.triangles.push_back({{indices.ptr[i], indices.ptr[i + 1], indices.ptr[i + 2]}});
    }
    return out;
}

std::vector<Solid> yardSolids() {
    const Memory memory;
    std::vector<Solid> out;
    const fl_arr_AnatomySolid list = nemi_anatomy_solids();
    for (int64_t i = 0; i < list.len; ++i) {
        const AnatomySolid& s = list.ptr[i];
        out.push_back({{s.x, s.y, s.z}, {s.to_x, s.to_y, s.to_z}, s.metal != 0});
    }
    return out;
}

render::Mesh marks(gfx::Device& device, std::string_view name) {
    const Memory memory;
    render::MeshBuilder out;
    const fl_arr_AnatomyMark list = nemi_anatomy_marks(given(name));
    for (int64_t i = 0; i < list.len; ++i) {
        const AnatomyMark& m = list.ptr[i];
        const render::float3 at{m.x, m.y, m.z};
        out.color(uint32_t(m.colour)).transform(render::mat4::rotateZ(m.turn));
        if (m.kind == 1) out.cylinder(at, m.wide, m.high, 10, true, m.deep);
        else if (m.kind == 2) out.sphere(at, m.wide, 6, 8);
        else out.box(at, {m.wide, m.high, m.deep});
    }
    return out.upload(device);
}

std::vector<Surface> surfaces() {
    const Memory memory;
    constexpr size_t kWidth = 18;
    const fl_arr_f32 rows = nemi_anatomy_surfaces();
    std::vector<std::string> names = lines(nemi_anatomy_surface_names());
    names.resize(size_t(rows.len) / kWidth * 2);
    std::vector<Surface> out(names.size() / 2);
    for (size_t i = 0; i < out.size(); ++i) {
        const float* row = rows.ptr + i * kWidth;
        Surface& surface = out[i];
        render::Material& m = surface.material;
        m.name = names[i * 2];
        surface.picture = names[i * 2 + 1];
        surface.parts = int(row[0]) & 7;
        surface.repeat = (int(row[0]) & 8) == 0;
        m.alphaCutoff = row[2];
        m.baseColor = {row[3], row[4], row[5], row[6]};
        m.metallic = row[7];
        m.roughness = row[8];
        m.normalScale = row[9];
        m.emissive = {row[10], row[11], row[12]};
        m.emissiveStrength = row[13];
        if (row[17] > 0.0f) {
            m.sssColor = {row[14], row[15], row[16]};
            m.sssStrength = row[17];
        }
        if (row[1] > 0.0f) {
            m.alpha = row[1] == 1.0f ? render::AlphaMode::Mask : render::AlphaMode::Blend;
            m.doubleSided = true;
            m.castShadow = false;
        }
    }
    return out;
}

render::mat4 fit(const render::Model& weapon, render::float3& muzzle) {
    using render::mat4;
    const Memory memory;
    static_assert(sizeof(render::ModelVertex) == 15 * sizeof(float));
    auto* corners = const_cast<float*>(reinterpret_cast<const float*>(weapon.vertices.data()));
    const render::float3 low = weapon.boundsMin, top = weapon.boundsMax;
    const AnatomyFit f = nemi_anatomy_fit({corners, int64_t(weapon.vertices.size() * 15)}, 15, low.x, low.y, low.z, top.x, top.y, top.z);
    muzzle = {0.0f, f.muzzle, -0.66f * 0.52f};
    return mat4::rotateY(f.yaw) * mat4::scale({f.scale, f.scale, f.scale}) * mat4::translate({-f.x, -f.y, -f.z});
}

} // namespace nemi::demo::anatomy_fps::drawn
