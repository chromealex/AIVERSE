// Union, difference and intersection of closed, consistently wound triangle meshes (engine/fledge/Solids.h).
#include <nemilib/modeling/Modeling.h>
#include "engine/fledge/Solids.h"
namespace nemi::modeling {
Mesh booleanMesh(const Mesh &ma, const Mesh &mb, const std::string &op) {
    require(op == "union" || op == "subtract" || op == "intersect", "unknown boolean operation");
    const auto corners = [](const Mesh &m, size_t first) {
        require(m.indices.size() <= 30000, "CSG input limited to 10000 triangles per operand");
        std::vector<fledge::SolidCorner> out;
        out.reserve(m.indices.size());
        for (uint32_t i : m.indices) {
            const auto &v = m.vertices[i];
            out.push_back({{v.pos.x, v.pos.y, v.pos.z}, {v.nrm.x, v.nrm.y, v.nrm.z}, {v.uv.x, v.uv.y}, int32_t(first + i)});
        }
        return out;
    };
    const auto result = fledge::combineSolids(corners(ma, 0), corners(mb, ma.vertices.size()),
                                              op == "union"      ? fledge::SolidOperation::Union
                                              : op == "subtract" ? fledge::SolidOperation::Subtract
                                                                 : fledge::SolidOperation::Intersect);
    require(result.failure.empty(), result.failure);
    require(!result.corners.empty(), "boolean result is empty");
    Mesh out;
    out.vertices.reserve(result.corners.size());
    out.indices.reserve(result.corners.size());
    for (const auto &c : result.corners) {
        // Tangent, colour and joints are those of the corner that it comes from.
        const size_t source = size_t(c.source);
        auto v = source < ma.vertices.size() ? ma.vertices[source] : mb.vertices[source - ma.vertices.size()];
        v.pos = {c.position[0], c.position[1], c.position[2]};
        v.nrm = {c.normal[0], c.normal[1], c.normal[2]};
        v.uv = {c.uv[0], c.uv[1]};
        out.indices.push_back(uint32_t(out.vertices.size()));
        out.vertices.push_back(v);
    }
    return out;
}
} // namespace nemi::modeling
