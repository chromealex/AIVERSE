// Ground overlays on planets (the sphere counterpart of GameGroundFx), built body-local from the simulation's
// Surface (cell corners as the planet mesh draws them, neighbours across face seams via Surface::offset) and
// drawn with Renderer3D's lit mesh path:
//   territory  owner fill + glowing borders towards other owners (translucent, border glow = emissive)
//   dig        diggable rock as raised blocks with walls towards open cells, gold nuggets / gem crystals per
//              diggable kind, the local player's dig marks with a digging progress bar
//   roads      road cells (map '+', player road networks): centre square + arms to road neighbours
//   lanes      MW2 lanes (GameState::lanes, projected onto the surface by the sim) and map roads between
//              buildings (great-circle ribbons)
// Every face is cut into tiles of kTile x kTile cells; a tile rebuilds only when a layer changes in it (or next
// to it, across seams). Fog-of-war memory like GameGroundFx: territory and rock are learned by seeing them,
// roads and dig marks are known. Looks come from GameGroundFx (visual `terrain.territory/dig/roads/lanes`).
#pragma once
#include <cstdint>
#include <vector>
#include "../../render/Renderer3D.h"
#include "engine/nav/MapGrid.h"
#include "GameGroundFx.h"
#include "GamePlanetRender.h"

namespace nemi::game {

struct GameScene;

class GamePlanetGroundFx {
public:
    void shutdown(gfx::Device& dev);
    // Per frame (planet maps): rescans the layers a few times per second, rebuilds changed tiles, queues meshes.
    // Returns true when the rock layer seen by the viewer changed (the planet terrain then needs the new cell
    // flags: GameView::drawPlanets).
    bool draw(gfx::Device& dev, render::Renderer3D& r, const PlanetRenderer& planets, const render::SphereViewFrame& frame, const GameScene& s,
              double time, const std::vector<uint8_t>* vision, const MapGrid& grid, const GameGroundFx& looks, const Rules& rules);
    int quads() const { return quads_; }
    render::GpuOwnedMemoryStats ownedGpuMemoryStats(const gfx::Device& dev) const {
        render::GpuOwnedMemoryCounter c(dev);
        const auto mesh=[&](const render::Mesh& m){c.buffer(m.vb);c.buffer(m.ib);};
        for (const auto& body : bodies_) {
            mesh(body.lanes);
        }
        for (const auto& tile : tiles_) {
            mesh(tile.fill);mesh(tile.border);mesh(tile.road);
            mesh(tile.rock);mesh(tile.veins);mesh(tile.gems);mesh(tile.marks);
        }
        return c.stats();
    }
    static constexpr int kTile = fledge::kMarkPiece;

private:
    struct Tile { render::Mesh fill, border, road, rock, veins, gems, marks; };
    struct Body { int n = 0, tn = 0, first = 0; render::Mesh lanes; };   // first: the number of its first tile
    fledge::MarkSeen seen() { return {memT_, memD_, memM_, memR_, {}, {}, {}}; }
    void setUp(const PlanetRenderer& planets, const MapGrid& g);
    // What of a tile has changed.
    void buildTile(gfx::Device& dev, size_t tile, uint8_t again, int body, int face, int tx, int ty, const PlanetRenderer& planets, const GameGroundFx& looks);
    void buildLanes(gfx::Device& dev, const PlanetRenderer& planets, const GameScene& s, const GameGroundFx& looks, const Rules& rules);
    const Surface* S_ = nullptr;
    std::vector<Body> bodies_;
    std::vector<Tile> tiles_;
    std::vector<uint8_t> again_;             // for each tile what has to be made again (fledge::MarkAgain)
    std::vector<fledge::MarkRow> rows_;      // which tiles a row of the map belongs to
    std::vector<uint8_t> memT_, memR_, memD_, memM_, memP_;   // territory, road, rock kind, own marks, dig progress (0..16)
    double nextScan_ = -1;
    uint32_t laneSig_ = ~0u;
    size_t laneCount_ = ~size_t(0);
    int quads_ = 0;
    bool init_ = false, hi_ = true;
};

} // namespace nemi::game
