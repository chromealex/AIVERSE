// Procedural mesh assembly: calls engine/fledge/mesh_shapes.fdg. No GPU code except uploadMesh().
#include "Renderer3D.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <bit>
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;
namespace {
static_assert(sizeof(MeshVertex) == sizeof(SolidCorner) && offsetof(MeshVertex, rgba) == offsetof(SolidCorner, colour));
vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
} // namespace

// Room for a solid at the end, which `draw` fills through the matrix and in the colour of now.
template <class Draw> MeshBuilder& MeshBuilder::shape(int vertices, int indices, Draw draw) {
    const int32_t first = int32_t(verts_.size());
    const Room room = grow(size_t(vertices), size_t(indices));
    draw(std::bit_cast<::mat4>(xf_), color_, first, items(std::span(reinterpret_cast<SolidCorner*>(room.vertices.data()), room.vertices.size())), items(room.indices));
    return *this;
}

MeshBuilder& MeshBuilder::box(float3 c, float3 s) {
    return shape(24, 36, [&](auto... to) { nemi_fdg_mesh_box(to..., flat(c), flat(s)); });
}
MeshBuilder& MeshBuilder::quad(float3 a, float3 b, float3 c, float3 d) {
    return shape(4, 6, [&](auto... to) { nemi_fdg_mesh_quad(to..., flat(a), flat(b), flat(c), flat(d)); });
}
MeshBuilder& MeshBuilder::cylinder(float3 base, float r, float hgt, int seg, bool caps, float topR) {
    seg = std::max(seg, 0);
    return shape(seg * 4 + (caps ? seg * 4 + 2 : 0), seg * 6 + (caps ? seg * 6 : 0), [&](auto... to) { nemi_fdg_mesh_cylinder(to..., flat(base), r, hgt, seg, caps, topR); });
}
MeshBuilder& MeshBuilder::cone(float3 base, float r, float hgt, int seg) {
    seg = std::max(seg, 0);
    return shape(seg * 5 + 1, seg * 6, [&](auto... to) { nemi_fdg_mesh_cone(to..., flat(base), r, hgt, seg); });
}
MeshBuilder& MeshBuilder::sphere(float3 c, float r, int rings, int seg) {
    rings = std::max(rings, 1), seg = std::max(seg, 0);
    return shape((rings + 1) * (seg + 1), seg * (rings - 1) * 6, [&](auto... to) { nemi_fdg_mesh_sphere(to..., flat(c), r, rings, seg); });
}
MeshBuilder& MeshBuilder::disc(float3 c, float r, int seg) {
    seg = std::max(seg, 0);
    return shape(seg * 2 + 1, seg * 3, [&](auto... to) { nemi_fdg_mesh_disc(to..., flat(c), r, seg); });
}

Mesh uploadMesh(gfx::Device& dev, std::span<const MeshVertex> points, std::span<const uint32_t> corners) {
    Mesh m;
    m.boundsMin = {1e9f, 1e9f, 1e9f}; m.boundsMax = {-1e9f, -1e9f, -1e9f};
    for (auto& v : points) {
        m.boundsMin = {std::min(m.boundsMin.x, v.pos.x), std::min(m.boundsMin.y, v.pos.y), std::min(m.boundsMin.z, v.pos.z)};
        m.boundsMax = {std::max(m.boundsMax.x, v.pos.x), std::max(m.boundsMax.y, v.pos.y), std::max(m.boundsMax.z, v.pos.z)};
    }
    gfx::BufferDesc vb; vb.type = gfx::BufferType::Vertex; vb.size = points.size() * sizeof(MeshVertex); vb.data = points.data();
    // Keep both handles local and unpublished until allocation succeeds.
    // A failed index upload must release its new vertex allocation; otherwise
    // callers cannot recover the missing first handle.
    if(corners.empty())return m;
    try {
        m.vb=dev.createBuffer(vb);
        if(!m.vb.valid())
            throw std::runtime_error("MeshBuilder: vertex upload failed");
        // GLES3/WebGL2/Metal support 32-bit indices.
        gfx::BufferDesc ib;
        ib.type=gfx::BufferType::Index;
        ib.size=corners.size()*sizeof(uint32_t);
        ib.data=corners.data();
        m.ib=dev.createBuffer(ib);
        if(!m.ib.valid())
            throw std::runtime_error("MeshBuilder: index upload failed");
    }catch(...) {
        if(m.ib.valid())dev.destroyBuffer(m.ib);
        if(m.vb.valid())dev.destroyBuffer(m.vb);
        throw;
    }
    m.indexCount=uint32_t(corners.size());
    return m;
}

} // namespace nemi::render
