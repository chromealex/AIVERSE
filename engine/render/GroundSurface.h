// Picture of soft ground and soft bodies (engine/world/ground): a GroundField in tiles, of which only the changed ones are made again.
// GPU-TWIN: exempt — meshes of the few tiles that changed. Presentation only.
#pragma once
#include "engine/render/HeatSurface.h"
#include "engine/world/ground/SoftBody.h"
#include <vector>

namespace nemi::render {

// Cells from the corner of a tile to that of the next, vertices in the middle of the cells, sides down to the hard floor at the edge of the field.
// Written in Fledge: engine/fledge/matter_skins.fdg.
void groundTile(const ground::GroundField& f, int tx, int tz, MeshBuilder& out);
void softBodySurface(const ground::SoftBody& b, MeshBuilder& out);

class GroundMeshes {
public:
    // At most `most` tiles in one call, so a slope that slides for long costs little per frame.
    void update(gfx::Device& device, const ground::GroundField& field, int most = 1 << 20) {
        const auto [w, d] = field.tiles();
        if (tiles_.size() != size_t(w) * size_t(d)) { destroy(device); tiles_.resize(size_t(w) * size_t(d)); }
        for (size_t k = 0; k < tiles_.size() && most > 0; ++k) {
            const size_t i = (next_ + k) % tiles_.size();
            const int x = int(i) % w, z = int(i) / w;
            uint32_t v = 0;                                    // a vertex looks three cells into the neighbours
            for (int a = std::max(0, z - 1); a <= std::min(d - 1, z + 1); ++a) for (int b = std::max(0, x - 1); b <= std::min(w - 1, x + 1); ++b) v = std::max(v, field.tileVersion(b, a));
            if (tiles_[i].version == v) continue;
            MeshBuilder b;
            groundTile(field, x, z, b);
            dropMesh(device, tiles_[i].mesh);
            if (!b.empty()) tiles_[i].mesh = b.upload(device);
            tiles_[i].version = v;
            if (!--most) next_ = i + 1;
        }
    }
    void draw(Renderer3D& r, float3 corner) const { for (const auto& t : tiles_) if (t.mesh.indexCount) r.drawMesh(t.mesh, mat4::translate(corner), {1, 1, 1, 1}, 0, .12f); }
    void destroy(gfx::Device& device) { for (auto& t : tiles_) dropMesh(device, t.mesh); tiles_.clear(); next_ = 0; }

private:
    struct Tile { Mesh mesh; uint32_t version = 0; };
    std::vector<Tile> tiles_;
    size_t next_ = 0;
};

} // namespace nemi::render
