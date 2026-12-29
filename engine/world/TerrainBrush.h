// Terrain brushes: the shared CPU reference of the height and material brushes that every host uses
// (Studio Scene brush, editor ops / MCP terrain_sculpt and terrain_paint_material, LivePatch terrain edits in
// MARKUP on pause). It works on a plain height grid (int16, 1/16 world units per step, k samples per
// world unit) and an RGBA8 splat grid of the same size; the caller owns the storage and the undo snapshot.
//
// The work is in Fledge: engine/fledge/ground_brush.fdg.
// GPU twin: engine/world/GpuTerrainBrush.h (catalog rows world.terrain_sculpt / world.terrain_splat, Tolerance:
// authoring data, at most one height step (1/16 unit) and one splat step (1/255) per sample).
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::world::terrain_brush {

enum class Op : uint8_t { Raise, Lower, Smooth, Flatten, Noise, Set, Erode, Stamp };
bool parseOp(const std::string& s, Op& out);
std::string opName(Op o);

// Height grid view: sw x sh samples, row-major, k samples per world unit (sample i sits at x = i / k).
struct HeightGrid {
    int16_t* samples = nullptr;
    int sw = 0, sh = 0, k = 1;
    bool valid() const { return samples && sw > 0 && sh > 0 && k > 0; }
};
// RGBA8 weights of material layers 0..3 per sample (4 bytes per sample), same layout as HeightGrid.
struct SplatGrid {
    uint8_t* rgba = nullptr;
    int sw = 0, sh = 0, k = 1;
    bool valid() const { return rgba && sw > 0 && sh > 0 && k > 0; }
};
// A stamp image (0..1 heights), stampW x stampH, row-major.
struct Stamp {
    const float* v = nullptr;
    int w = 0, h = 0;
    bool valid() const { return v && w >= 2 && h >= 2; }
};

// One dab. x, z: centre in world units; radius in world units; strength: raise / lower / noise / stamp in world
// units, set = target height, smooth / flatten / erode 0..1; hardness 0..1 = flat core of the falloff;
// angle: stamp rotation in radians.
struct Dab {
    Op op = Op::Raise;
    float x = 0, z = 0, radius = 1, strength = 1, hardness = 0, angle = 0;
    uint32_t seed = 1;
};
// Touched sample rect, inclusive; empty when i1 < i0.
struct Rect {
    int i0 = 0, j0 = 0, i1 = -1, j1 = -1;
    bool empty() const { return i1 < i0 || j1 < j0; }
};

// Samples a dab can touch (clamped to the grid); the GPU twin dispatches over the same rect.
Rect dabRect(const HeightGrid& g, float x, float z, float radius);
// One dab in place. Smooth / erode read a snapshot of the rect taken before the dab. Returns the touched rect.
Rect applyDab(HeightGrid g, const Dab& d, const Stamp* stamp = nullptr);

// Built-in stamp brushes (0..1, 64x64): crater, mesa, dunes, rocks (any other name).
inline constexpr int kBuiltinStampSize = 64;
bool builtinStampName(const std::string& n);
std::vector<float> builtinStamp(const std::string& name, uint32_t seed);

// Splat rect of a paint dab (inclusive; the paint loop's bounds).
Rect splatRect(int sw, int sh, int k, float x, float z, float radius);
// Material paint: moves the weights of every sample under the brush towards layer (0..3), soft falloff.
Rect paintSplat(SplatGrid g, float x, float z, float radius, int layer, float strength, float hardness);

// Rect union helper for strokes.
inline void grow(Rect& acc, const Rect& r) {
    if (r.empty()) return;
    if (acc.empty()) { acc = r; return; }
    acc.i0 = std::min(acc.i0, r.i0); acc.j0 = std::min(acc.j0, r.j0);
    acc.i1 = std::max(acc.i1, r.i1); acc.j1 = std::max(acc.j1, r.j1);
}

} // namespace nemi::world::terrain_brush
