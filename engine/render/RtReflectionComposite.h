// RT reflections: PRISMA full-screen programs around the ray-query kernel (RtReflectionShaders.h).
// Same GLSL/MSL common subset as PrismaShadersExtra.h (TEX<n>(uv), TUV(p), RETURN, PF_FN, ExtraU block:
// px, p0..p3, vp0..vp3, ivp0..ivp3, cam).
//
//  kSsrHit (derived)  : the CURRENT screenSpaceReflections text (with the surface G-buffer normal) turned
//                       into "rgb = SSR radiance, a = hit confidence" without compositing. Derived at
//                       build time by anchors, so SSR changes (museum/ssr) flow in; missing anchors
//                       disable hybrid mode (reported, full mode is used).
//  kRtTemporal        : reflection history at the reflection resolution: depth reprojection with the
//                       previous view-projection, 3x3 neighbourhood clamp of the current sample.
//  kRtComposite       : stage 6 -- replaces the environment specular the model shader added:
//                       scene + (L_rt * W - E) * confidence * fade(maxRoughness) * intensity, with W / E
//                       from the specular G-buffer (SurfaceGBuffer.h) and a depth-aware 2x2 upsample.
#pragma once

#include <string>

namespace aiverse::render::rtrefl {

// ---- kSsrHit: TEX0 = colour, TEX1 = depth, TEX2 = surface G-buffer; uniforms as kSsrGbuffer.
inline const char* kSsrFinalAnchor =
    "RETURN(vec4(mix(color.rgb, reflected, clamp(reflectance * fade, 0.0, 1.0)), color.a));";
inline std::string ssrHitBody(const std::string& ssrGbufferBody) {
    if (ssrGbufferBody.empty()) return {};
    std::string b = ssrGbufferBody;
    const size_t fin = b.find(kSsrFinalAnchor);
    if (fin == std::string::npos) return {};
    b.replace(fin, std::string(kSsrFinalAnchor).size(), "RETURN(vec4(reflected, clamp(fade, 0.0, 1.0)));");
    const std::string keep = "RETURN(color);";
    size_t at = 0, n = 0;
    while ((at = b.find(keep, at)) != std::string::npos) { b.replace(at, keep.size(), "RETURN(vec4(0.0));"); ++n; }
    return n ? b : std::string();
}

// ---- kRtTemporal (reflection resolution). TEX0 = current reflection, TEX1 = history, TEX2 = depth.
// p0 = (1/reflection w, 1/reflection h, history valid, history weight)
// vp0..vp3 = PREVIOUS view-projection, ivp0..ivp3 = current inverse view-projection.
inline const char* kRtTemporal = R"(
    vec2 uv = TUV(s);
    vec4 cur = TEX0(uv);
    if (p0.z < 0.5) RETURN(cur);
    float d = TEX2(uv).r;
    if (d >= 0.99999) RETURN(cur);
    vec3 P = pxWorld(s, d, ivp0, ivp1, ivp2, ivp3, cam.w);
    vec3 q = pxProject(P, vp0, vp1, vp2, vp3, cam.w);
    if (q.x < 0.0 || q.y < 0.0 || q.x > 1.0 || q.y > 1.0) RETURN(cur);
    vec4 lo = cur, hi = cur;
    for (int y = -1; y <= 1; y++) {
        for (int x = -1; x <= 1; x++) {
            vec4 c = TEX0(TUV(s + vec2(float(x), float(y)) * p0.xy));
            lo = min(lo, c); hi = max(hi, c);
        }
    }
    vec4 hist = clamp(TEX1(TUV(q.xy)), lo, hi);
    RETURN(mix(cur, hist, p0.w));
)";

// ---- kRtComposite (scene resolution). TEX0 = scene colour, TEX1 = reflection (temporal output),
// TEX2 = surface G-buffer, TEX3 = specular weight W, TEX4 = environment specular E, TEX5 = depth,
// TEX6 = reflection aux (x hit distance, y roughness, z view distance).
// p0 = (intensity, maxRoughness, roughness fade start, fog density of the model shader)
// p1 = (1/reflection w, 1/reflection h, denoised: 1 = TEX1 is the scene-size premultiplied denoiser output,
//       debug: 1 = TEX1 holds instance debug colours, written unblended)
inline const char* kRtComposite = R"(
    vec2 uv = TUV(s);
    vec4 color = TEX0(uv);
    vec4 W = TEX3(uv);
    if (W.a < 0.5 || p0.x <= 0.0) RETURN(color);
    float rough = TEX2(uv).z;
    if (rough <= 0.02 || rough > p0.y) RETURN(color);
    float d = TEX5(uv).r;
    if (d >= 0.99999) RETURN(color);
    vec3 P = pxWorld(s, d, ivp0, ivp1, ivp2, ivp3, cam.w);
    float vd = length(P - cam.xyz);
    vec3 rgb = vec3(0.0);
    float conf = 0.0, wsum = 0.0;
    if (p1.z > 0.5) {
        // Denoised (RtDenoise.h): scene-size premultiplied rgb + confidence, already upsampled.
        vec4 r = TEX1(uv);
        if (r.a <= 1e-4) RETURN(color);
        rgb = r.rgb;   // premultiplied: rgb / conf below is the hit radiance
        conf = r.a;
        wsum = 1.0;
    } else {
    // Depth-aware 2x2 upsample from the reflection image (view distance in aux.z).
    vec2 t = s / p1.xy - vec2(0.5);
    vec2 f = fract(t);
    vec2 base = (floor(t) + vec2(0.5)) * p1.xy;
    for (int j = 0; j < 2; j++) {
        for (int i = 0; i < 2; i++) {
            vec2 q = clamp(base + vec2(float(i), float(j)) * p1.xy, vec2(0.0), vec2(1.0));
            vec4 r = TEX1(TUV(q));
            vec4 a = TEX6(TUV(q));
            float bil = (i == 0 ? 1.0 - f.x : f.x) * (j == 0 ? 1.0 - f.y : f.y);
            float w = bil * exp(-abs(a.z - vd) / max(vd * 0.03, 0.01)) + 1e-5;
            rgb += r.rgb * r.a * w;
            conf += r.a * w;
            wsum += w;
        }
    }
    }
    if (conf <= 1e-4) RETURN(color);
    rgb /= conf;
    conf /= wsum;
    if (p1.w > 0.5) RETURN(vec4(rgb, color.a));   // debug instance colours (rt/phantoms): shown as traced
    float fade = 1.0 - smoothstep(p0.z, p0.y, rough);
    float weight = clamp(conf * fade * p0.x, 0.0, 1.0);
    vec3 E = TEX4(uv).rgb;
    // The model shader fogs the pixel after adding E (mix with the fog colour by 1 - exp(-dist * density)):
    // the replaced term is scaled by the same transmittance (p0.w = fog density, 0 = no fog).
    float transmittance = p0.w > 0.0 ? exp(-vd * p0.w) : 1.0;
    // Never remove more than the pixel holds (rt/phantoms): where the captured E exceeds the colour the model
    // wrote (measured in the museum hall 4 mirror floor: E ~1.2x around box-probe reflections of bright LED
    // strips), `color - E` went negative and the max(0) clamp left black "tubes" under every reflected strip.
    // Consistent pixels (E <= colour) are unchanged.
    float k = weight * transmittance;
    RETURN(vec4(max(color.rgb - min(E, color.rgb) * k + rgb * W.rgb * k, vec3(0.0)), color.a));
)";

} // namespace aiverse::render::rtrefl
