// Made by tools/fledge/shaders.py from selection_outline.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::selection_outline {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
struct Outline {
    vec4 step_;
};
layout(std140) uniform U0 { Outline u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float strength(vec3 c) {
    return max(c.x, max(c.y, c.z));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec3 nearest = vec3(0.0);
    float most = 0.0;
    int x = -2;
    int y = 0;
    Outline outline = u0;
    vec2 uv = vec2(corner.uv.x, ((outline.step_.z > 0.5) ? (1.0 - corner.uv.y) : corner.uv.y));
    vec4 _e20 = textureLod(tex0, vec2(uv), 0.0);
    float _e22 = strength(_e20.xyz);
    if ((_e22 > 0.03)) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e64 = x;
            x = (_e64 + 1);
        }
        loop_init = false;
        int _e36 = x;
        if ((_e36 < 3)) {
        } else {
            break;
        }
        {
            y = -2;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e61 = y;
                    y = (_e61 + 1);
                }
                loop_init_1 = false;
                int _e41 = y;
                if ((_e41 < 3)) {
                } else {
                    break;
                }
                {
                    int _e45 = x;
                    int _e47 = y;
                    vec4 _e55 = textureLod(tex0, vec2((uv + (vec2(float(_e45), float(_e47)) * outline.step_.xy))), 0.0);
                    vec3 candidate = _e55.xyz;
                    float _e57 = strength(candidate);
                    float _e58 = most;
                    if ((_e57 > _e58)) {
                        most = _e57;
                        nearest = candidate;
                    }
                }
            }
        }
    }
    float _e66 = most;
    if ((_e66 < 0.04)) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec3 _e72 = nearest;
    _fs2p_location0 = vec4(_e72, 0.94);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct Outline {
    float4 step_;
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float strength(float3 c) {
    return max(c.x, max(c.y, c.z));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Outline& outline [[buffer(1)]], texture2d<float> mask [[texture(0)]], sampler mask_sampler [[sampler(0)]]) {
    float2 uv = float2(corner.uv.x, select(corner.uv.y, 1.0f - corner.uv.y, outline.step_.z > 0.5f));
    if (strength(mask.sample(mask_sampler, uv, level(0.0f)).xyz) > 0.03f) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float3 nearest = float3(0.0f);
    float most = 0.0f;
    for (int x = (-2), x_end1 = 3; x < x_end1; x++) {
        for (int y = (-2), y_end2 = 3; y < y_end2; y++) {
            float3 candidate = mask.sample(mask_sampler, uv + float2(float(x), float(y)) * outline.step_.xy, level(0.0f)).xyz;
            float power = strength(candidate);
            if (power > most) {
                most = power;
                nearest = candidate;
            }
        }
    }
    if (most < 0.04f) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return float4(nearest, 0.94f);
}
)");

} // namespace nemi::render::selection_outline
