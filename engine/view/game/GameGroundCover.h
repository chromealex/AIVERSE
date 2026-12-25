// Ground cover in the game view (docs/game-format.md § Ground cover): small plants, moss cushions, litter and pebbles
// scattered over heightfield terrain around the camera, by the cell's terrain layer. Presentation only: nothing here is
// simulation state, nothing is hashed, saved or read by the game; no entities (like TerraWeave grass, one instance per
// clump would be millions of entities on an 800 x 800 map). Placement is a pure function of (seed, cell, kind), so the
// same cell always shows the same plants; chunks of cells stream in and out around the camera.
//
// Plants give way to bodies on the ground (GroundTread.h): the host fills bodies() with everything that stands or
// walks there and calls tread() before draw(); the bending itself happens in the vertex shader. A material that brings its own shader graph
// (a wind rig, an authored graph) keeps it, and its plant leans as a whole instead.
//
// GPU-TWIN: exempt — streaming control path: a chunk's placements are computed once when it enters the radius
// (at most `chunk`^2 cells x kinds hashed candidates, bounded per frame by kMaxChunksPerFrame), then only drawn.
#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "GameGroundCoverConfig.h"
#include "../../render/GroundTreadModel.h"
#include "GamePictureStones.h"
#include "../../render/Model.h"
#include "../../render/NativePresentationRetirement.h"
#include "../../render/Renderer3D.h"

namespace aiverse::game {

class GameGroundCover {
public:
    struct Cell { int layer = -1; float slope = 0; bool water = false; };   // the view's answer for one map cell
    using CellQuery = std::function<Cell(int cx, int cz)>;
    using HeightQuery = std::function<float(float x, float z)>;

    void init(gfx::Device& dev, const GroundCoverConfig& cfg, render::FileReader reader);
    void shutdown(gfx::Device& dev);
    bool collectRetired(gfx::Device& dev) {
        const bool own = retirement_.collect(dev), stones = stones_.collectRetired(dev);
        return own && stones;
    }
    size_t pendingGpuRetirements() const noexcept { return retirement_.pending() + stones_.pendingGpuRetirements(); }
    bool active() const { return cfg_.active() && dev_; }
    // Layer ids -> indices of the terrain look (call after the terrain look and on every reload of it).
    void setLayers(const std::vector<GamePictureStones::Layer>& layers);
    // Map size in cells; drops every chunk (a new map or edited terrain).
    void setMap(int w, int h);
    void groundChanged() { stones_.groundChanged(); }
    void invalidate() { chunks_.clear(); stones_.invalidate(); }
    bool treads() const { return active() && cfg_.tread; }
    // Once a frame before draw(): fill bodies() with what stands on the ground, then tread(), `now` in presentation
    // seconds. Not called: nothing is trodden.
    std::vector<render::TreadBody>& bodies() { bodies_.clear(); return bodies_; }
    void tread(float focusX, float focusZ, double now) { if (treads()) tread_.step(bodies_, focusX, focusZ, now); }
    const render::TreadField& treadField() const { return tread_; }
    // Streams the chunks around (focusX, focusZ) and draws them, then the stones of the ground's pictures around the
    // camera. `stochastic`: the terrain was drawn at the tier that samples stochastic layers through their lattice.
    void draw(render::Renderer3D& r, float focusX, float focusZ, const CellQuery& cell, const HeightQuery& height, bool stochastic = false);
    const std::vector<std::string>& warnings() const { return warnings_; }
    size_t instances() const;   // drawn last frame (diagnostics)

    const GamePictureStones& pictureStones() const { return stones_; }

    static constexpr int kMaxChunksPerFrame = 6;

private:
    struct Instance { int model = -1; render::mat4 xf; float root = 0, bend = 0; };
    struct Chunk { std::vector<Instance> items; uint32_t lastUsed = 0; };
    struct LoadedModel { std::string path; std::unique_ptr<render::Model> model; bool shadow = false; render::TreadModel tread; };
    int modelIndex(const std::string& path, bool shadow);
    void build(Chunk& c, int ix, int iz, const CellQuery& cell, const HeightQuery& height);

    GroundCoverConfig cfg_;
    GamePictureStones stones_;
    gfx::Device* dev_ = nullptr;
    render::FileReader read_;
    std::vector<LoadedModel> models_;
    std::vector<std::vector<int>> kindModels_;          // per kind: indices into models_
    std::vector<std::vector<float>> perLayer_;          // per kind: expected count per terrain layer index
    std::unordered_map<int64_t, Chunk> chunks_;
    int w_ = 0, h_ = 0;
    uint32_t frame_ = 0;
    size_t drawn_ = 0;
    render::TreadField tread_;
    std::vector<render::TreadBody> bodies_;
    std::vector<std::string> warnings_;
    render::NativePresentationRetirement retirement_;
};

} // namespace aiverse::game
