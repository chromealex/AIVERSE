// Soft ground: snow, mud, sand and soil keep the tracks of what stood on them.
//
//   GroundField field({.size = {200, 200}, .cell = .05f, .material = "snow", .depth = .4f});
//   const GroundTrack t = field.press({.at = {5, 5}, .width = .1f, .length = .28f, .load = 800});   // a boot of a person of 80 kg
//   t.sink;                                                 // metres; the same step again goes no deeper
//   field.step();                                           // steep sides slide, mud flows back
//
// The ground is a height per cell on a hard floor. It carries a pressure of `soft + stiff * how deep it is pressed`, so a body sinks until
// the ground under it carries its load, and pressed ground stays firm. What gives way is packed or goes to the rim; volume() + packed()
// never changes. Integers only (1/65536 m): the same tracks on every machine, SIMD backend and on the GPU (GpuGround.h).
#pragma once
#include "engine/core/simd/Simd.h"
#include <array>
#include <bit>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace aiverse::ground {

struct GroundMaterial {
    const char* name;
    float soft;                       // Pa it carries before it gives way
    float stiff;                      // Pa more for every metre pressed
    float aside;                      // share that goes to the rim, the rest is packed
    float slope;                      // steepest slope that holds, height over length
    float wall;                       // metres: a vertical step that holds by itself
    int lazy;                         // ticks between two moves of a slope: 1 sand, more for mud
    uint32_t colour, packedColour;
};
std::span<const GroundMaterial> materials();
int findMaterial(std::string_view name);                      // -1: unknown

struct GroundConfig {
    std::array<int, 2> size{128, 128};                        // cells, x and z; at most kMaxCells
    float cell = .05f;                                        // metres
    std::string material = "snow";
    float depth = .4f;                                        // metres of soft matter on the hard floor, at most kMaxDepth
};
inline constexpr size_t kMaxCells = 1u << 20;
inline constexpr float kMaxDepth = 4;
inline constexpr int32_t kMetre = 1 << 16;

struct GroundTool {                                           // what presses, seen from above; its lowest point is the reference
    enum Shape : uint8_t { Box, Foot, Wheel, Ball };          // Foot: an ellipse; Wheel: a cylinder that rolls along `along`
    Shape shape = Box;
    std::array<float, 2> at{};                                // metres from the corner of the field
    std::array<float, 2> along{0, 1};                         // direction of `length`
    float width = .1f, length = .3f;                          // Box, Foot; Wheel: width of the tyre
    float radius = .3f;                                       // Wheel, Ball
    float load = 0;                                           // newtons
    float lowest = 0;                                         // the bottom never goes below this height above the floor, for a body held from above
};
struct GroundTrack {
    float height = 0;                                         // of the bottom of the tool above the floor, metres
    float sink = 0;                                           // below the highest ground under it before
    int cells = 0;                                            // that gave way
    bool carried = false;                                     // false: the load reached the hard floor or `lowest`
    bool operator==(const GroundTrack&) const = default;
};

class GroundField {
public:
    GroundField() : GroundField(GroundConfig{}) {}
    explicit GroundField(const GroundConfig& config);         // throws std::invalid_argument
    // A hill or a hollow (negative) before the game starts, or a load of new matter.
    void heap(float x, float z, float radius, float height);
    void fall(float height);                                  // fresh snow or sand everywhere
    GroundTrack press(const GroundTool& tool, simd::SimdBackend backend = simd::SimdBackend::Auto);
    bool step(simd::SimdBackend backend = simd::SimdBackend::Auto);     // one tick; false: at rest

    const GroundConfig& config() const { return config_; }
    const GroundMaterial& material() const { return *material_; }
    size_t cells() const { return height_.size(); }
    int32_t at(int x, int z) const { return inside(x, z) ? height_[size_t(x) + size_t(config_.size[0]) * size_t(z)] : 0; }
    bool inside(int x, int z) const { return x >= 0 && z >= 0 && x < config_.size[0] && z < config_.size[1]; }
    float heightAt(float x, float z) const;                   // metres above the floor, between cells
    float pressed(int x, int z) const;                        // metres this cell was pressed: colour, firmness
    int64_t volume() const;                                   // sum of the heights
    int64_t packed() const { return packed_; }                // what was pressed out of it for good
    uint32_t version() const { return version_; }
    // Version of the last change in a tile of kTile x kTile cells, for a picture that is made again in parts.
    static constexpr int kTile = 32;
    std::array<int, 2> tiles() const { return {(config_.size[0] + kTile - 1) / kTile, (config_.size[1] + kTile - 1) / kTile}; }
    uint32_t tileVersion(int x, int z) const { return tile_[size_t(x) + size_t(tiles()[0]) * size_t(z)]; }
    uint64_t checksum() const;

    std::span<const int32_t> heights() const { return height_; }
    std::span<const int32_t> tops() const { return top_; }
    int32_t straightLimit() const { return straight_; }
    int32_t cornerLimit() const { return corner_; }

    template <class Archive> friend void io(Archive& a, GroundField& f) {
        uint32_t cell = std::bit_cast<uint32_t>(f.config_.cell), depth = std::bit_cast<uint32_t>(f.config_.depth);
        a(f.config_.size[0], f.config_.size[1], cell, depth, f.config_.material, f.height_, f.top_, f.tile_, f.packed_, f.tick_, f.version_, f.busy_[0], f.busy_[1], f.busy_[2], f.busy_[3]);
        if (a.writing()) return;
        f.config_.cell = std::bit_cast<float>(cell); f.config_.depth = std::bit_cast<float>(depth);
        if (!f.restore()) a.fail();
    }

private:
    bool restore();
    void prepare();
    void touch(int x0, int z0, int x1, int z1);               // cells [x0, x1) x [z0, z1) changed
    GroundConfig config_;
    const GroundMaterial* material_ = nullptr;
    std::vector<int32_t> height_, top_, old_;                 // top_: where the ground stood unpressed; old_ has a border of one cell
    std::vector<uint32_t> tile_;
    int64_t packed_ = 0;
    int32_t straight_ = 0, corner_ = 0;
    uint32_t tick_ = 0, version_ = 1;
    std::array<int32_t, 4> busy_{};                           // cells that may still slide: x0, z0, x1, z1
};

// One move of the slopes for the rows [from, to). `old` has a border of one cell that repeats the edge. Returns whether a cell changed.
bool groundSlide(std::span<const int32_t> old, std::array<int, 2> size, std::array<int32_t, 4> area, int32_t straight, int32_t corner,
                 std::span<int32_t> height, std::span<int32_t> top, simd::SimdBackend backend = simd::SimdBackend::Auto, std::vector<uint8_t>* rows = nullptr);

} // namespace aiverse::ground
