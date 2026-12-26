#include "engine/view/game/GameHeat.h"
#include "engine/world/heat/HeatEcs.h"

namespace aiverse::game {

void heatFromWorld(const World& world, uint64_t tick, HeatSceneFrame& out) {
    size_t n = 0;
    world.eachExistingConst<heat::HeatVolume>([&](Entity e, const heat::HeatVolume& v) {
        if (n == out.volumes.size()) out.volumes.emplace_back();
        auto& o = out.volumes[n++];
        if (o.serial && o.entity == e.index && o.version == v.field.version() && tick >= o.tick && tick < o.tick + 5) return;
        o.field = v.field;
        o.corner = {float(v.origin.x.toDouble()), float(v.origin.y.toDouble()), float(v.origin.z.toDouble())};
        o.entity = e.index; o.version = v.field.version(); o.tick = tick; o.serial = ++out.serial;
    });
    out.volumes.resize(n);
}

void GameHeatView::draw(render::Renderer3D& r, gfx::Device& device, const HeatSceneFrame& frame) {
    device_ = &device;
    for (size_t i = frame.volumes.size(); i < skins_.size(); ++i) skins_[i].meshes.destroy(device);
    skins_.resize(frame.volumes.size());
    for (size_t i = 0; i < skins_.size(); ++i) {
        const auto& v = frame.volumes[i];
        if (skins_[i].serial != v.serial) { skins_[i].meshes.update(device, v.field); skins_[i].serial = v.serial; }
        skins_[i].meshes.draw(r, v.corner);
    }
}

void GameHeatView::shutdown() {
    if (device_) for (auto& s : skins_) s.meshes.destroy(*device_);
    skins_.clear();
}

} // namespace aiverse::game
