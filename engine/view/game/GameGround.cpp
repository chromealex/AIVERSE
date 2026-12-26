#include "engine/view/game/GameGround.h"
#include "engine/world/ground/GroundEcs.h"

namespace aiverse::game {

void groundFromWorld(const World& world, GroundSceneFrame& out) {
    const auto corner = [](const ground::GroundVolume& v) { return render::float3{float(v.origin.x.toDouble()), float(v.origin.y.toDouble()), float(v.origin.z.toDouble())}; };
    size_t n = 0;
    world.eachExistingConst<ground::GroundVolume>([&](Entity e, const ground::GroundVolume& v) {
        if (n == out.fields.size()) out.fields.emplace_back();
        auto& f = out.fields[n++];
        if (f.entity != e.index || f.field.version() != v.field.version() || f.field.cells() != v.field.cells()) f.field = v.field;
        f.corner = corner(v); f.entity = e.index;
    });
    out.fields.resize(n);
    n = 0;
    world.eachExistingConst<ground::GroundBody>([&](Entity e, const ground::GroundBody& b) {
        const auto* v = world.tryGetConst<ground::GroundVolume>(b.field);
        if (!v) return;
        if (n == out.bodies.size()) out.bodies.emplace_back();
        auto& o = out.bodies[n++];
        o.body = b.body; o.corner = corner(*v); o.entity = e.index;
    });
    out.bodies.resize(n);
}

void GameGroundView::draw(render::Renderer3D& r, gfx::Device& device, const GroundSceneFrame& frame) {
    device_ = &device;
    for (size_t i = frame.fields.size(); i < lands_.size(); ++i) lands_[i].meshes.destroy(device);
    lands_.resize(frame.fields.size());
    for (size_t i = 0; i < lands_.size(); ++i) {
        const auto& f = frame.fields[i];
        // another field, or a loaded save that is older than the picture: all of it again
        if (lands_[i].entity != f.entity || f.field.version() < lands_[i].version) lands_[i].meshes.destroy(device);
        lands_[i].meshes.update(device, f.field, lands_[i].version ? 6 : 1 << 20);
        lands_[i].entity = f.entity; lands_[i].version = f.field.version();
        lands_[i].meshes.draw(r, f.corner);
    }
    for (size_t i = frame.bodies.size(); i < skins_.size(); ++i) render::dropMesh(device, skins_[i].mesh);
    skins_.resize(frame.bodies.size());
    for (size_t i = 0; i < skins_.size(); ++i) {
        const auto& b = frame.bodies[i];
        auto& s = skins_[i];
        if (s.entity != b.entity || s.version != b.body.version()) {
            render::MeshBuilder m;
            render::softBodySurface(b.body, m);
            render::dropMesh(device, s.mesh);
            s.mesh = m.upload(device); s.version = b.body.version(); s.entity = b.entity;
        }
        r.drawMesh(s.mesh, render::mat4::translate(b.corner), {1, 1, 1, 1}, 0, .5f);
    }
}
void GameGroundView::shutdown() {
    if (device_) {
        for (auto& l : lands_) l.meshes.destroy(*device_);
        for (auto& s : skins_) render::dropMesh(*device_, s.mesh);
    }
    lands_.clear(); skins_.clear();
}

} // namespace aiverse::game
