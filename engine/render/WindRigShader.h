// GPU side of hierarchical wind masks (WindRig.h). One shared, first-party
// material ShaderGraph program for EVERY rigged object: graph texture 0 = the
// prototype's rig table, graph texture 1 = the global mask atlas. Uses the
// renderer's vertexOffset injection and exact texel fetches; no
// new vertex streams, RHI buffers or per-object shader variants.
//
// The code is engine/render/shaders/wind_rig.fdg; wind::PackedWindRig::offset() is its CPU twin.
#pragma once
#include "engine/render/WindRig.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/render/Math3D.h"
#include "engine/render/shaders/generated/wind_rig.h"
#include <memory>

namespace nemi::render::wind {

// Shared program for all rigged materials. Fragment colour is unchanged
// (sg_input); vertex colours carry wind data, so set vertexColors=false.
inline const std::shared_ptr<const graph::Program>& windRigGraph() {
    static const auto program = [] {
        auto p = std::make_shared<graph::Program>();
        p->domain = "material";
        p->minQuality = 0;
        p->textures = {"aiverse:wind-rig", "aiverse:wind-masks"};
        p->outputs["color"] = "sg_input";
        p->outputs["vertexOffset"] = "wr_offset";
        const std::string call = " wr_offset=wind_offset(SG_PICTURE0,SG_PICTURE1,sg_object,sg_c0,sg_c1,sg_c2,sg_normal,sg_color,sg_anim);\n";
        p->glslFunctions = wind_rig::kGlsl;
        p->vertexGlsl = "vec4" + call;
#if !defined(__EMSCRIPTEN__)
        p->mslFunctions = wind_rig::kMetal;
        p->vertexMsl = "float4" + call;
#endif
        return std::shared_ptr<const graph::Program>(std::move(p));
    }();
    return program;
}

// ---------------------------------------------------------- debug views
// Same vertex motion, fragment colour shows the rig. Selected globally with
// Renderer3D::setWindRigDebugView (editors); never used by games.
enum class WindDebugView : uint8_t { Off = 0, Parts = 1, Depth = 2, Weight = 3, Skeleton = 4 };

// Shared debug programs (Parts / Depth / Weight). Skeleton is drawn as lines
// by the host (windRigDebugLines) over the normal material.
inline std::shared_ptr<const graph::Program> windRigDebugGraph(WindDebugView view) {
    if (view != WindDebugView::Parts && view != WindDebugView::Depth && view != WindDebugView::Weight)
        return nullptr;
    static std::shared_ptr<const graph::Program> programs[3];
    auto& slot = programs[int(view) - 1];
    if (!slot) {
        auto p = std::make_shared<graph::Program>(*windRigGraph());
        const std::string call = " wd_color=wind_colour(SG_PICTURE0,SG_PICTURE1," + std::to_string(int(view)) + ",sg_object,sg_color);\n";
        p->glsl = "vec4" + call;
#if !defined(__EMSCRIPTEN__)
        p->msl = "float4" + call;
#endif
        p->outputs["color"] = "wd_color";
        p->outputs["emission"] = "(wd_color*0.6)";
        slot = std::move(p);
    }
    return slot;
}

// Scene-wide wind for every rigged draw that does not set its own vertex
// parameters (Renderer3D::setSceneWind). Wind is world m/s; the result is the
// object-local displacement the shader expects (sg_anim convention).
struct SceneWind {
    float x = 0, z = 0;              // world wind, m/s
    float seconds = 0;               // presentation time
    float gust = 0;                  // 0..1
    float metresPerMps = 0.035f;     // displacement at mask 1, flex 1, per m/s
    bool enabled() const { return std::isfinite(x) && std::isfinite(z) && (x != 0 || z != 0); }
};

inline WindDrawParams windRigParamsForDraw(const SceneWind& w, const render::mat4& world) {
    WindDrawParams p;
    if (!w.enabled()) return p;
    // d_obj = M3^-1 * d_world; for rotation * uniform scale: R^T / s.
    const render::float3 c0{world.at(0, 0), world.at(1, 0), world.at(2, 0)};
    const render::float3 c2{world.at(0, 2), world.at(1, 2), world.at(2, 2)};
    const render::float3 c1{world.at(0, 1), world.at(1, 1), world.at(2, 1)};
    const float dx = w.x * w.metresPerMps, dz = w.z * w.metresPerMps;
    const auto local = [&](render::float3 c) {
        const float l2 = c.x * c.x + c.y * c.y + c.z * c.z;
        return l2 > 1e-12f ? (c.x * dx + c.z * dz) / l2 : 0.f;
    };
    p.windX = local(c0);
    p.windZ = local(c2);
    (void)c1;
    const float speed = std::sqrt(w.x * w.x + w.z * w.z);
    p.phase = float(std::fmod(double(w.seconds) * (1.2 + 0.05 * speed), 6.283185307179586 * 64.0));
    p.gust = std::clamp(w.gust, 0.f, 1.f);
    return p;
}

// Conservative per-draw bound for culling (ModelDraw::maxVertexOffsetMetres):
// |wind| * max flex (2) * wave (1.25) per level, 4 levels, + flutter.
inline float windRigMaxOffsetMetres(const WindDrawParams& w) {
    const float s = std::sqrt(w.windX * w.windX + w.windZ * w.windZ);
    return s * (2.f * 1.25f * 1.25f * float(kMaxLevels) + 0.08f) + 0.01f;
}

inline render::float4 windRigVertexParameters(const WindDrawParams& w) {
    return {w.windX, w.windZ, w.phase, w.gust};
}

} // namespace nemi::render::wind
