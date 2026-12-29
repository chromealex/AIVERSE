// Picture of a HeatField: a smooth skin over the cells, coloured by material and temperature. Solid and liquid are separate, hot
// matter comes in steps of its own light because a draw has one glow. Presentation only.
// GPU-TWIN: exempt — a mesh of a few thousand cells, made again only when the field changed.
#pragma once
#include "engine/render/Renderer3D.h"
#include "engine/world/heat/HeatField.h"
#include <array>

namespace nemi::render {

struct HeatSurface {
    enum Part { Solid, Clear, Warm, Hot, White, Water, Count };       // Clear: ice and glass; Water: cool liquids that let light through
    std::array<MeshBuilder, Count> parts;
    static float glow(int part) { return part == Warm ? .35f : part == Hot ? .7f : part == White ? 1.f : 0.f; }
    static bool transparent(int part) { return part == Clear || part == Water; }
};

float3 heatColour(uint32_t rgb);
// Metres from the corner of the field. Written in Fledge: engine/fledge/matter_skins.fdg.
void heatSurface(const heat::HeatField& f, HeatSurface& out);

inline void dropMesh(gfx::Device& device, Mesh& m) {
    if (m.vb.valid()) device.destroyBuffer(m.vb);
    if (m.ib.valid()) device.destroyBuffer(m.ib);
    m = {};
}
// The skin on the device. Between Renderer3D::beginScene and render.
class HeatMeshes {
public:
    void update(gfx::Device& device, const heat::HeatField& field) {
        heatSurface(field, surface_);
        for (size_t i = 0; i < meshes_.size(); ++i) {
            dropMesh(device, meshes_[i]);
            meshes_[i] = surface_.parts[i].empty() ? Mesh{} : surface_.parts[i].upload(device);
        }
    }
    // roughness of the solid part; `corner`: metres, the lowest corner of the field
    void draw(Renderer3D& r, float3 corner, float roughness = .6f) const {
        using P = HeatSurface;
        for (int part = 0; part < P::Count; ++part) {
            const Mesh& m = meshes_[size_t(part)];
            if (!m.indexCount) continue;
            const bool clear = P::transparent(part);
            r.drawMesh(m, mat4::translate(corner), {1, 1, 1, part == P::Water ? .62f : part == P::Clear ? .86f : 1.f}, clear ? uint32_t(kDrawFadeDepth) : 0, part == P::Solid ? 1 - roughness : clear ? 1.f : .3f, P::glow(part));
        }
    }
    void destroy(gfx::Device& device) { for (auto& m : meshes_) dropMesh(device, m); }

private:
    HeatSurface surface_;
    std::array<Mesh, HeatSurface::Count> meshes_;
};

} // namespace nemi::render
