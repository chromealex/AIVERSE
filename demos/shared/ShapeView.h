// Draws the solids of Shapes.h with Renderer3D, and the paved place on open ground where the small demos stand.
#pragma once
#include "demos/shared/Shapes.h"
#include "demos/shared/Stage.h"
#include <map>
#include <tuple>

namespace nemi::demo {
// A shape of fledge/meshes.fdg.
inline render::Mesh made(gfx::Device& dev, int shape, float3 size = {}, float detail = 0) {
    render::MeshBuilder b;
    const fl_arr_f32 corners = nemi_demos_corners(shape, size.x, size.y, size.z, detail);
    for (const float* c = corners.ptr; c != corners.ptr + corners.len; c += 6) b.addVertex({c[0], c[1], c[2]}, {c[3], c[4], c[5]}, ~0u);
    const fl_arr_int indices = nemi_demos_indices(shape, size.x, size.y, size.z, detail);
    for (const int32_t* i = indices.ptr; i != indices.ptr + indices.len; i += 3) b.addTriangle(uint32_t(i[0]), uint32_t(i[1]), uint32_t(i[2]));
    return b.upload(dev);
}
class ShapeView {
public:
    void init(gfx::Device& dev, float plaza) {
        device_ = &dev;
        render::MeshBuilder b;
        b.color(render::rgbaf({.20f, .19f, .175f, 1})).cylinder({0, -.30f, 0}, plaza + .25f, .28f, 96); // bed and joints
        const fl_arr_f32 slabs = nemi_demos_slabs(plaza); // of one metre
        for (const float* s = slabs.ptr; s != slabs.ptr + slabs.len; s += 6)
            b.color(render::rgbaf({s[3], s[4], s[5], 1})).box({s[0], -.04f, s[1]}, {.97f, s[2], .97f});
        plaza_ = b.upload(dev);
        render::MeshBuilder cube, rod, cone, ball, crystal;
        cube.box({0, 0, 0}, {1, 1, 1}); rod.cylinder({0, 0, 0}, 1, 1, 28); cone.cone({0, 0, 0}, 1, 1, 28); ball.sphere({0, 0, 0}, 1, 18, 28);
        crystal.cylinder({0, 0, 0}, .02f, .38f, 6, false, 1); crystal.cylinder({0, .38f, 0}, 1, .62f, 6, false, .02f);
        for (auto [solid, mesh] : {std::pair{Solid::Box, &cube}, {Solid::Cylinder, &rod}, {Solid::Cone, &cone}, {Solid::Ball, &ball}, {Solid::Crystal, &crystal}})
            meshes_[{solid, 0, 0, 0, 0}] = mesh->upload(dev);
        meshes_[{Solid::Wedge, 0, 0, 0, 0}] = made(dev, 0);
    }
    void draw(render::Renderer3D& r, const Shapes& shapes, bool plaza = true) {
        if (plaza) r.drawMesh(plaza_, {}, {1, 1, 1, 1}, render::kDrawNoCastShadow, .12f);
        for (const bool glass : {false, true}) for (const auto& p : shapes.pieces) {
            if (glass != (p.paint.alpha < 1)) continue;
            // Display colour to light. The filmic curve deepens colours, so they enter lifted and a little greyer.
            const auto light = [&](int shift) { return std::pow(float(int(p.paint.rgb) >> shift & 255) / 255, 1.55f); };
            const float grey = .3f * light(16) + .55f * light(8) + .15f * light(0);
            const auto c = [&](int shift) { return light(shift) * .78f + grey * .22f; };
            r.drawMesh(mesh(p), p.world, {c(16), c(8), c(0), p.paint.alpha}, glass ? uint32_t(render::kDrawNoCastShadow) : 0, p.paint.gloss, p.paint.glow);
        }
    }

private:
    using Key = std::tuple<Solid, int, int, int, int>;
    const render::Mesh& mesh(const Piece& p) {
        const auto q = [](float v) { return int(std::lround(v * 1000)); };
        const Solid solid = p.kind();
        Key key{solid, 0, 0, 0, 0};
        if (solid == Solid::Rounded) key = {solid, q(p.size.x), q(p.size.y), q(p.size.z), q(p.detail)};
        else if (solid == Solid::Ring) key = {solid, q(p.detail), 0, 0, 0};
        const auto found = meshes_.find(key);
        if (found != meshes_.end()) return found->second;
        require(meshes_.size() < 600, "A solid of changing size needs Shapes::bar");
        return meshes_[key] = made(*device_, solid == Solid::Ring ? 1 : 2, p.size, p.detail);
    }
    gfx::Device* device_ = nullptr;
    render::Mesh plaza_;
    std::map<Key, render::Mesh> meshes_;
};
} // namespace nemi::demo
