// Stones of the ground's pictures as bodies (docs/game-format.md § Ground cover, kinds with "stones"): where the texture of
// a terrain layer shows a stone, a rock of that size, direction and colour stands in the ground near the camera. The list
// comes from terrain_picture_stones (engine/render/PictureStones.h finds it in a height or normal map); the place repeats
// the lookup of the terrain shader, so nothing is added to that shader. Presentation only, like GameGroundCover.
//
// GPU-TWIN: exempt — streaming control path: a tile's stones are placed once when it comes near (at most
// kMaxTilesPerFrame tiles a frame), then only drawn.
#pragma once
#include <algorithm>
#include <cmath>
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
    static constexpr float kSink = .75f;                // from this share of that distance on it goes down into the ground

    // How much of a stone's height is under the ground at `distance` of `reach`, pure: 0 near, 1 where it is no longer drawn.
    static float sunk(float distance, float reach) { return std::clamp((distance / reach - kSink) / (1 - kSink), 0.f, 1.f); }
    // The reach of the next frame, pure: too many stones make every size end nearer, not the far tiles go missing.
    static float nextReach(float reach, size_t wanted, size_t most) {
        if (wanted > most) return std::max(reach * std::max(.5f, std::sqrt(float(most) / float(wanted)) * .98f), 20.f);
        return wanted < most * 3 / 4 ? std::min(reach * 1.03f, kReach) : reach;
    }

    // The body of one placed stone, pure: `model` box to a box of the stone's size, turned with it, standing across the
    // ground's normal with `bury` of its height below. `scale`: world units per tile of the picture.
    static render::mat4 pose(const render::PictureStone& stone, const render::PlacedPictureStone& at, float scale, float y,
                             render::float3 normal, float bury, render::float3 boxMin, render::float3 boxMax);

private:
    struct Body { render::mat4 world; render::float3 at, tint; float size = 0, rise = 0; int model = 0; };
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
    float reach_ = kReach;
    render::NativePresentationRetirement retirement_;
};

inline render::mat4 GamePictureStones::pose(const render::PictureStone& s, const render::PlacedPictureStone& at, float scale, float y,
                             render::float3 n, float bury, render::float3 lo, render::float3 hi) {
    const float size = s.size * scale, tall = s.high * size / (1 - std::clamp(bury, 0.f, .9f));
    render::float3 along{std::cos(at.turn), 0, std::sin(at.turn)};
    along = render::normalize(along - n * render::dot(along, n));
    const render::float3 across = render::cross(along, n);
    const render::float3 box{std::max(hi.x - lo.x, 1e-6f), std::max(hi.y - lo.y, 1e-6f), std::max(hi.z - lo.z, 1e-6f)};
    const float kx = size / box.x, ky = tall / box.y, kz = size * s.wide / box.z;
    const render::float3 x = along * kx, up = n * ky, z = across * kz;
    // The middle of the box's foot goes `bury` of the height under the ground.
    const render::float3 foot = render::float3{float(at.x), y, float(at.z)} - n * (tall * bury) - x * ((lo.x + hi.x) / 2) - up * lo.y - z * ((lo.z + hi.z) / 2);
    render::mat4 m;
    const render::float3 columns[4] = {x, up, z, foot};
    for (int c = 0; c < 4; ++c) { m.at(0, c) = columns[c].x; m.at(1, c) = columns[c].y; m.at(2, c) = columns[c].z; }
    return m;
}

} // namespace aiverse::game
