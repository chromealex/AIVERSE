// Planar mirror surface (Renderer3DMirror.cpp): the mirror rectangle in the main pass shows the
// reflection target, sampled at the fragment's screen position. The reflection was drawn with
// clip-space x flipped (keeps the triangle winding of the mirrored view), so u is flipped back.
// The target holds the same colour space as the main scene (linear HDR or display LDR): no encode.
#pragma once

namespace aiverse::render::planar_mirror_shader {

inline constexpr const char* kVertex = R"(
layout(std140) uniform U0 { mat4 u_viewProj; vec4 u_tint; vec4 u_screen; };
layout(location = 0) in vec3 a_pos;
void main() {
    gl_Position = u_viewProj * vec4(a_pos, 1.0);
}
)";

inline constexpr const char* kFragment = R"(
layout(std140) uniform U0 { mat4 u_viewProj; vec4 u_tint; vec4 u_screen; };
uniform mediump sampler2D tex0;
out vec4 o_color;
void main() {
    vec2 uv = gl_FragCoord.xy * u_screen.xy;
    uv.x = 1.0 - uv.x;
    o_color = vec4(texture(tex0, uv).rgb * u_tint.rgb, 1.0);
}
)";

inline constexpr const char* kMetal = R"(
#include <metal_stdlib>
using namespace metal;
struct VIn { float3 pos [[attribute(0)]]; };
struct VOut { float4 position [[position]]; };
struct U0 { float4x4 viewProj; float4 tint; float4 screen; };
vertex VOut vs_main(VIn in [[stage_in]], constant U0& u [[buffer(1)]]) {
    VOut out;
    out.position = u.viewProj * float4(in.pos, 1.0);
    return out;
}
fragment float4 fs_main(VOut in [[stage_in]],
                        constant U0& u [[buffer(1)]],
                        texture2d<float> tex0 [[texture(0)]],
                        sampler samp [[sampler(0)]]) {
    float2 uv = in.position.xy * u.screen.xy;
    uv.x = 1.0 - uv.x;
    return float4(tex0.sample(samp, uv).rgb * u.tint.rgb, 1.0);
}
)";

} // namespace aiverse::render::planar_mirror_shader
