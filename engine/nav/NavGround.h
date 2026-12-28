#pragma once
// A navigation mesh from triangle geometry (docs/nav.md "Generation"): floors and steps from engine/fledge/NavGround.h, rooms, doors
// and paths from NavMesh.h. Games written in Fledge use the package `navigation/ground` itself, which also takes changes in place.
#include <cmath>
#include <cstdlib>
#include <string>
#include "engine/fledge/NavGround.h"
#include "engine/nav/NavMesh.h"

namespace nemi::nav {

class GroundSource final {
public:
    explicit GroundSource(const fledge::GroundFloors& ground) : ground_(ground) {}
    static Real real(double v) { return fromQ16(std::llround(v * 65536)); }
    void spans(int32_t x, int32_t z, std::vector<Span>& out) const {
        for (int32_t i = first(x, z); i < first(x, z) + count(x, z); ++i)
            out.push_back({real(ground_.floors[size_t(i)].height), uint16_t(ground_.floors[size_t(i)].area)});
    }
    bool link(int32_t x0, int32_t z0, uint32_t i, int32_t x1, int32_t z1, uint32_t j) const {
        if (x1 < x0 || z1 < z0) return link(x1, z1, j, x0, z0, i);
        const auto& floor = ground_.floors[size_t(first(x0, z0)) + i];
        return j < 31 && ((x1 > x0 ? floor.east : floor.north) >> j & 1);
    }
private:
    int32_t first(int32_t x, int32_t z) const { return ground_.first[size_t(z) * size_t(ground_.width) + size_t(x)]; }
    int32_t count(int32_t x, int32_t z) const { return ground_.first[size_t(z) * size_t(ground_.width) + size_t(x) + 1] - first(x, z); }
    const fledge::GroundFloors& ground_;
};

inline bool buildGroundMesh(Mesh& mesh, const fledge::GroundSettings& settings, std::span<const fledge::GroundTriangle> triangles,
                            std::span<const fledge::GroundBox> boxes = {}, std::string* err = nullptr) {
    const auto ground = fledge::groundFloors(settings, triangles, boxes);
    if (!ground) {
        if (err) *err = "navmesh: invalid ground settings";
        return false;
    }
    Config config;
    config.width = ground->width;
    config.depth = ground->depth;
    config.originX = GroundSource::real(settings.low.x);
    config.originZ = GroundSource::real(settings.low.z);
    config.cell = GroundSource::real(settings.cell);
    config.flat = false;
    return mesh.build(GroundSource(*ground), config, err);
}

} // namespace nemi::nav
