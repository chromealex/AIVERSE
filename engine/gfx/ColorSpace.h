// Shared GLSL/MSL colour contract. Scene shaders keep radiance in RGBA16F;
// the compatibility variant preserves the original gamma-2/LDR output exactly.
#pragma once
#include <string>

namespace nemi::gfx {
inline std::string colorShaderPrefix(bool metal, bool hdr) {
    std::string s = hdr ? "#define NEMI_HDR 1\n" : "#define NEMI_HDR 0\n";
    s += metal ? "#include <metal_stdlib>\nusing namespace metal;\n#define NEMI_V3 float3\n#define NEMI_V4 float4\n#define NEMI_FN static\n"
               : "#define NEMI_V3 vec3\n#define NEMI_V4 vec4\n#define NEMI_FN\n";
    s += R"(
NEMI_FN NEMI_V3 rtsSrgbDecode(NEMI_V3 c) {
    c = max(c, NEMI_V3(0.0));
    NEMI_V3 lo = c / 12.92;
    NEMI_V3 hi = pow((c + 0.055) / 1.055, NEMI_V3(2.4));
    return NEMI_V3(c.r <= 0.04045 ? lo.r : hi.r, c.g <= 0.04045 ? lo.g : hi.g, c.b <= 0.04045 ? lo.b : hi.b);
}
NEMI_FN NEMI_V3 rtsSrgbEncode(NEMI_V3 c) {
    c = max(c, NEMI_V3(0.0));
    NEMI_V3 lo = c * 12.92;
    NEMI_V3 hi = 1.055 * pow(c, NEMI_V3(1.0 / 2.4)) - 0.055;
    return NEMI_V3(c.r <= 0.0031308 ? lo.r : hi.r, c.g <= 0.0031308 ? lo.g : hi.g, c.b <= 0.0031308 ? lo.b : hi.b);
}
NEMI_FN NEMI_V3 rtsDecodeScene(NEMI_V3 c) {
#if NEMI_HDR
    return rtsSrgbDecode(c);
#else
    return c * c;
#endif
}
NEMI_FN NEMI_V3 rtsEncodeScene(NEMI_V3 c) {
#if NEMI_HDR
    return max(c, NEMI_V3(0.0));
#else
    return sqrt(c);
#endif
}
NEMI_FN NEMI_V3 rtsToneScene(NEMI_V3 c, bool tonemap) {
#if NEMI_HDR
    return max(c, NEMI_V3(0.0));
#else
    return tonemap ? clamp((c * (2.51 * c + 0.03)) / (c * (2.43 * c + 0.59) + 0.14), 0.0, 1.0) : clamp(c, 0.0, 1.0);
#endif
}
// Display-authored sprites/overlays: decode RGB, keep coverage linear.
NEMI_FN NEMI_V4 rtsDisplay(NEMI_V4 c) {
#if NEMI_HDR
    return NEMI_V4(rtsSrgbDecode(c.rgb), c.a);
#else
    return c;
#endif
}
)";
    return s;
}
} // namespace nemi::gfx
