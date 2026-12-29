// Trodden plants (docs/game-format.md § Ground cover): where bodies walked, small plants lie down and rise again.
// Presentation only: nothing here is simulation state, nothing is hashed, saved or read by a game.
//
// The code is engine/fledge/ground_tread.fdg.
//   TreadField     CPU map of one square window around the camera. A host reports every body that stands or moves on
//                  the ground (a unit, an animal, a player, a vehicle); the field knows no game types.
//   treadGraph()   the shared material ShaderGraph that bends vertices by that map (graph texture 0).
//
// A cell keeps a lean: the angle a plant is pushed over by (radians, up to kTreadFlat) as an X/Z vector, and the height
// of the body that did it. A plant turns about its root, so grass keeps its length; above the height of the body a plant
// is only carried along, so a hedgehog does not fell a tree.
//
// The bytes of the map are the contract between bend() in ground_tread.fdg and shaders/ground_tread.fdg: keep both the same
// (tests/ground_tread_test.cpp checks bend(), tests/ground_tread_glsl_test.cpp compiles the shader).
//
// GPU-TWIN: exempt — control path over the few cells under moving bodies; the per-vertex work is on the GPU already.
// SIMD: exempt — sparse list of touched cells, tens to a few thousand, visited at most kTreadHz times a second.
#pragma once
#include "engine/gfx/Gfx.h"
#include "engine/render/Math3D.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/render/shaders/generated/ground_tread.h"
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace nemi::render {

inline constexpr int kTreadSide = 256;          // cells along one side of the window
inline constexpr int kTreadSnap = 16;           // the window moves in steps of so many cells
inline constexpr float kTreadFlat = 1.42f;      // radians a trodden plant leans at most
inline constexpr float kTreadTallest = 16.f;    // world units; the height of a body is kept up to here
inline constexpr float kTreadHz = 20.f;         // uploads a second at most

struct TreadConfig {
    float recover = 45;                         // seconds until a trodden plant stands again
    float strength = 1;                         // 0..1 of kTreadFlat
};

// One body on the ground this frame. `id` ties it to the frame before: the ground between the two places is trodden too.
struct TreadBody {
    uint64_t id = 0;
    float3 pos;                                 // where it touches the ground
    float radius = .4f, height = 1;             // world units
};

class TreadField {
public:
    // `reach`: half the width that has to be covered, world units.
    void configure(const TreadConfig& config, float reach);
    void clear();
    float cell() const;
    size_t live() const;
    const std::vector<uint8_t>& bytes() const { return bytes_; }
    // `now`: presentation seconds. Going back in time (another match, a loaded save) forgets every trail.
    void step(const std::vector<TreadBody>& bodies, float focusX, float focusZ, double now);
    // Everything between two places of one body: plants give way to the sides and along the way it went.
    void press(const float3& from, const float3& to, float radius, float height);
    // How far a point of a plant moves, `high` above the root of the plant (world). The same as shaders/ground_tread.fdg.
    float3 bend(const float3& root, float high, float amount = 1) const;
    bool upload(gfx::Device& dev);
    // The owner releases after every model that borrows the texture has been retired.
    gfx::TextureHandle texture() const { return texture_; }
    gfx::TextureHandle releaseTexture() { auto t = texture_; texture_ = {}; return t; }

private:
    struct State;                               // the window and its cells, for ground_tread.fdg
    struct Seen { float3 pos; uint64_t frame = 0; };
    TreadConfig config_;
    uint64_t frame_ = 0;
    std::shared_ptr<State> state_;
    std::unordered_map<uint64_t, Seen> bodies_;
    std::vector<uint8_t> bytes_;
    gfx::TextureHandle texture_;
};

// Shared program of every material that gives way; the picture of the material is unchanged. Works for rotated, scaled
// and node-placed parts (axes of the object at right angles).
inline const std::shared_ptr<const graph::Program>& treadGraph() {
    static const auto program = [] {
        auto p = std::make_shared<graph::Program>();
        p->domain = "material";
        p->minQuality = 0;
        p->textures = {"aiverse:ground-tread"};
        p->outputs["color"] = "sg_input";
        p->outputs["vertexOffset"] = "td_offset";
        // sg_anim = {world height of the root, share of the lean, reach, up axis} (TreadModel::parameters): the last two say how to
        // read the way to the root of the plant out of the texture coordinates (GroundTreadModel.h).
        const std::string call = " td_offset=tread_offset(SG_PICTURE0," + std::to_string(kTreadSide) + "," + std::to_string(kTreadFlat) + "," +
            std::to_string(kTreadTallest) + ",sg_world,sg_uv0,sg_c0,sg_c1,sg_c2,sg_anim);\n";
        p->glslFunctions = ground_tread::kGlsl;
        p->vertexGlsl = "vec4" + call;
#if !defined(__EMSCRIPTEN__)
        p->mslFunctions = ground_tread::kMetal;
        p->vertexMsl = "float4" + call;
#endif
        return std::shared_ptr<const graph::Program>(std::move(p));
    }();
    return program;
}

} // namespace nemi::render
