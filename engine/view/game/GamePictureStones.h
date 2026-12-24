// Stones of the ground's pictures as bodies (docs/game-format.md § Ground cover, kinds with "stones"): where the texture of
// a terrain layer shows a stone, a rock of that size, direction and colour stands in the ground near the camera. The list
// comes from terrain_picture_stones (engine/render/PictureStones.h finds it in a height or normal map); the place repeats
// the lookup of the terrain shader, so nothing is added to that shader. Presentation only, like GameGroundCover.
//
// GPU-TWIN: exempt — streaming control path: a tile's stones are placed once when it comes near (at most
// kMaxTilesPerFrame tiles a frame), then only drawn.
#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "GameGroundCoverConfig.h"
#include "../../render/Model.h"
#include "../../render/NativePresentationRetirement.h"
#include "../../render/PictureStones.h"
#include "../../render/Renderer3D.h"

namespace aiverse::game {

class GamePictureStones {
public:
    struct Layer { std::string id; float scale = 4; bool stochastic = false; render::float3 tint{1, 1, 1}; };
    struct Ground { int layer = -1; float slope = 0; bool water = false; };
    using GroundQuery = std::function<Ground(int cx, int cz)>;
    using HeightQuery = std::function<float(float x, float z)>;

    void init(gfx::Device& dev, const GroundCoverConfig& cfg, const render::FileReader& read);
    void setLayers(const std::vector<Layer>& layers);
    void setMap(int w, int h) { w_ = w; h_ = h; invalidate(); }
    void invalidate() { for (auto& k : kinds_) k.tiles.clear(); }
    // The ground changed its height: tiles are laid again as the budget allows, the old bodies stay until then.
    void groundChanged() { for (auto& k : kinds_) for (auto& t : k.tiles) t.second.floor = 1e9f; }
    void shutdown(gfx::Device& dev);
    bool collectRetired(gfx::Device& dev) { return retirement_.collect(dev); }
    size_t pendingGpuRetirements() const noexcept { return retirement_.pending(); }
    void draw(render::Renderer3D& r, const GroundQuery& ground, const HeightQuery& height, bool stochastic);
    const std::vector<std::string>& warnings() const { return warnings_; }
    size_t instances() const { return drawn_; }         // last frame

    static constexpr int kMaxTilesPerFrame = 6;
    static constexpr size_t kMaxDrawn = 6000;           // stones a frame at the High tier
    static constexpr float kReach = 250;                // a stone is drawn up to this many of its sizes away (about 4 pixels of a 1080p picture)

    // The body of one placed stone, pure: `model` box to a box of the stone's size, turned with it, standing across the
    // ground's normal with `bury` of its height below. `scale`: world units per tile of the picture.
    static render::mat4 pose(const render::PictureStone& stone, const render::PlacedPictureStone& at, float scale, float y,
                             render::float3 normal, float bury, render::float3 boxMin, render::float3 boxMax);

private:
    struct Body { render::mat4 world; render::float3 at, tint; float size = 0; int model = 0; };
    struct Tile { std::vector<Body> bodies; float floor = 0; uint32_t lastUsed = 0; };    // bodies: large first; floor: size of the smallest asked for
    struct Kind {
        GroundCoverKind cfg;
        std::vector<render::PictureStone> stones;
        std::vector<int> models;                        // indices into models_
        int layer = -1;
        Layer look;
        bool lattice = false;                           // how the tiles were placed
        std::unordered_map<int64_t, Tile> tiles;
    };
    struct LoadedModel { std::string path; std::unique_ptr<render::Model> model; };
    int modelIndex(gfx::Device& dev, const std::string& path, const render::FileReader& read);
    void build(const Kind& kind, Tile& tile, int ix, int iz, float span, const GroundQuery& ground, const HeightQuery& height);

    std::vector<Kind> kinds_;
    std::vector<LoadedModel> models_;
    std::vector<std::string> warnings_;
    int w_ = 0, h_ = 0;
    uint32_t frame_ = 0;
    size_t drawn_ = 0;
    render::NativePresentationRetirement retirement_;
};

} // namespace aiverse::game
