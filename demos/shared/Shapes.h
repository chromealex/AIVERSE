// A frame of simple solid objects for the web demos: the picture that fledge/ makes, as a list of solids in metres (x right,
// y up, z towards the viewer) without a device, so tests read the same list. ShapeView draws the list with Renderer3D.
#pragma once
#include "demos/shared/fledge/generated/nemi_demos_fdg.h"
#include "engine/render/Math3D.h"
#include <cmath>
#include <cstdint>
#include <numbers>
#include <type_traits>
#include <vector>

namespace nemi::demo {
using render::float3;
using render::mat4;
inline constexpr float kPi = std::numbers::pi_v<float>;

// Colour 0xRRGGBB. `glow` 0..1 is light of its own, `alpha` below 1 is glass.
struct Paint { float rgb, glow, alpha, gloss; };
enum class Solid : uint8_t { Box, Rounded, Cylinder, Cone, Ball, Ring, Crystal, Wedge }; // numbers of fledge/solids.fdg
// As the rows of solids.fdg lie in memory.
struct Piece {
    mat4 world;
    float3 size; // Rounded: box size and the radius of its edges in `detail`. Ring: tube / radius in `detail`
    float detail;
    Paint paint;
    float solid, rest[3];
    Solid kind() const { return Solid(int(solid)); }
};
static_assert(sizeof(Piece) == 7 * 4 * sizeof(float) && std::is_trivially_copyable_v<Piece>);

struct Shapes {
    std::vector<Piece> pieces;

    Shapes() = default;
    Shapes(const fl_arr_vec4& rows) { add(rows); }
    void add(const fl_arr_vec4& rows) {
        const auto* first = reinterpret_cast<const Piece*>(rows.ptr);
        pieces.insert(pieces.end(), first, first + rows.len / 7);
    }
};

// Lists for a call into Fledge, which reads them only.
inline fl_arr_f32 row(const std::vector<float>& list) { return {const_cast<float*>(list.data()), int64_t(list.size())}; }
inline fl_arr_int row(const std::vector<int32_t>& list) { return {const_cast<int32_t*>(list.data()), int64_t(list.size())}; }
// Rows of four that stay after later calls.
inline render::float4 four(const vec4& v) { return {v.x, v.y, v.z, v.w}; }
inline std::vector<render::float4> fours(const fl_arr_vec4& rows) {
    std::vector<render::float4> out;
    for (int64_t i = 0; i < rows.len; ++i) out.push_back(four(rows.ptr[i]));
    return out;
}
} // namespace nemi::demo
