// The numbers of the passes as Prisma.cpp had them.
#include "engine/render/PrismaFrame.h"
#include <cstring>
namespace nemi::render {
static void put(float* d, float a, float b, float c, float e) { d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
struct ExtraU { float px[4], p0[4], p1[4], p2[4], p3[4], vp0[16], ivp0[16], cam[4]; };
static void fillExtra(ExtraU& x, const PrismaPassView& f, int tw, int th) {
    put(x.px, 1.0f / float(std::max(tw, 1)), 1.0f / float(std::max(th, 1)), f.flipped ? 1.f : 0.f, f.seed);
    std::memcpy(x.vp0, f.viewProj.m, 64); std::memcpy(x.ivp0, f.inverse.m, 64);
    put(x.cam, f.camera.x, f.camera.y, f.camera.z, f.depthZeroToOne ? 1.f : 0.f);
}
void prismaCornerRows(PrismaSpaceRows (&rows)[2], const PrismaEffect& e, const PrismaPassView& f) {
    const PrismaEffect* ao = &e; const int w = f.width, h = f.height;
    const AoPlan plan = aoPlan(f.quality);
    const int aw = std::max(1, w / plan.div), ah = std::max(1, h / plan.div);
    ExtraU x{}; fillExtra(x, f, aw, ah);
    put(x.p0, ao->get("radius"), ao->get("intensity"), ao->get("bias"), ao->get("power"));
    put(x.p1, float(plan.directions), float(plan.steps), ao->get("maxDistance"), ao->get("maxPixels"));
    put(x.p2, 1.0f / float(w), 1.0f / float(h), 0, 0);
    ExtraU a{}; fillExtra(a, f, w, h);
    put(a.p0, 1.0f / float(aw), 1.0f / float(ah), f.depthNear, f.depthFar);
    put(a.p1, f.orthographic ? 1.0f : 0.0f, 0, 0, 0);
    const float* c = ao->color("color"); put(a.p2, c[0], c[1], c[2], 0);
    std::memcpy(rows[0], &x, sizeof x); std::memcpy(rows[1], &a, sizeof a);
}
void prismaMirrorRows(PrismaSpaceRows& rows, const PrismaEffect& r, const PrismaPassView& f, int turn, bool plain, bool models) {
    const SsrPlan plan = ssrPlan(f.quality); const int w = f.width, h = f.height;
    ExtraU x{}; fillExtra(x, f, w, h);
    put(x.p0, r.get("intensity"), r.get("maxDistance"), r.get("thickness"), std::min(r.get("steps"), float(plan.maxSteps)));
    put(x.p1, r.get("minNormalY"), r.get("fresnel"), r.get("edgeFade"), float(plan.refine));
    put(x.p2, 1.0f / float(w), 1.0f / float(h), r.get("roughness"), float(turn));
    const float roughCutoff = std::clamp(r.get("roughCutoff"), 0.05f, 1.0f);
    put(x.p3, std::max(roughCutoff - 0.35f, 0.0f), roughCutoff, std::clamp(r.get("metallicBoost"), 0.0f, 1.0f), 1.0f);
    if (plain) x.p0[0] = 1.0f;
    if (!models) x.p3[3] = 0.0f;
    std::memcpy(rows, &x, sizeof x);
}
void prismaTracedTogetherRows(PrismaSpaceRows& rows, const PrismaPassView& f, const mat4& before, int pw, int ph, bool history) {
    ExtraU x{}; fillExtra(x, f, pw, ph);
    std::memcpy(x.vp0, before.m, 64);
    put(x.p0, 1.0f / float(pw), 1.0f / float(ph), history ? 1.0f : 0.0f, 0.85f);
    std::memcpy(rows, &x, sizeof x);
}
void prismaTracedRows(PrismaSpaceRows& rows, const PrismaPassView& f, const PrismaTraced& t) {
    ExtraU c{}; const int w = f.width, h = f.height; fillExtra(c, f, w, h);
    const float maxRough = t.maxRoughness;
    put(c.p0, std::clamp(t.intensity, 0.0f, 1.0f), maxRough, maxRough * 0.75f, t.fogDensity);
    if (t.denoised) put(c.p1, 1.0f / float(w), 1.0f / float(h), 1.0f, 0);
    else put(c.p1, 1.0f / float(t.width), 1.0f / float(t.height), 0, t.debugInstances ? 1.0f : 0.0f);
    std::memcpy(rows, &c, sizeof c);
}
void prismaMovementRows(float (&rows)[11][4], const PrismaPassView& f, const mat4& before, bool known) {
    struct { float px[4], p0[4], sun[4], inv0[16], prev0[16]; } v{};
    put(v.px, 1.0f / float(f.width), 1.0f / float(f.height), f.flipped ? 1.f : 0.f, 0);
    put(v.p0, f.depthZeroToOne ? 1.0f : 0.0f, known ? 1.0f : 0.0f, 0, 0);
    std::memcpy(v.inv0, f.inverse.m, 64); std::memcpy(v.prev0, before.m, 64); std::memcpy(rows, &v, sizeof v);
}
void prismaShutterRows(float (&rows)[5][4], const PrismaEffect& e, const PrismaPassView& f, bool validReactive) {
    const PrismaEffect* motionEffect = &e; struct { float px[4], p0[4], sun[4], depthInfo[4], tapInfo[4]; } blur{};
    put(blur.px, 1.0f / float(f.width), 1.0f / float(f.height), f.flipped ? 1.f : 0.f, 0);
    put(blur.p0, motionEffect->get("shutterScale"), motionEffect->get("maxPixels"), motionEffect->get("samples"), motionEffect->get("intensity"));
    put(blur.sun, motionEffect->get("depthThreshold"), motionEffect->get("reactiveStrength"), motionEffect->get("velocityDilation"), motionEffect->get("depthToleranceMeters"));
    const bool linearDepth = motionEffect->get("linearDepth") > 0.5f && f.depthFar > f.depthNear + 0.001f && (f.orthographic || f.depthNear > 0.0f);
    put(blur.depthInfo, f.depthNear, f.depthFar, f.orthographic ? 1.0f : 0.0f, linearDepth ? 1.0f : 0.0f);
    put(blur.tapInfo, validReactive ? motionEffect->get("reactiveTapRejection") : 0.0f, 0, 0, 0);
    std::memcpy(rows, &blur, sizeof blur);
}
PrismaFocused prismaFocusRows(float (&rows)[4][4], const PrismaEffect& e, const PrismaPassView& f, const Prisma::DepthOfFieldOverride* lens) {
    const PrismaEffect* dof = &e; struct { float px[4], p0[4], depthInfo[4], focusInfo[4]; } dofU{};
    const float dofMaxBlur = lens ? lens->maxBlur : dof->get("maxBlur");
    put(dofU.px, 1.0f / float(f.width), 1.0f / float(f.height), f.flipped ? 1.f : 0.f, 0);
    put(dofU.p0, dof->get("focusDepth"), dof->get("focusRange"), dofMaxBlur, dof->get("intensity"));
    const bool projectionValid = std::isfinite(f.depthNear) && std::isfinite(f.depthFar) && f.depthFar > f.depthNear + 0.0001f && (f.orthographic || f.depthNear > 0.0f);
    const bool metricRequested = lens || dof->get("metricFocus") > 0.5f, useMetricFocus = metricRequested && projectionValid;
    put(dofU.depthInfo, f.depthNear, f.depthFar, f.orthographic ? 1.0f : 0.0f, 0.0f);
    put(dofU.focusInfo, lens ? lens->focusDistance : dof->get("focusDistance"), lens ? lens->focusRangeMeters : dof->get("focusRangeMeters"),
        dof->get("occlusionToleranceMeters"), useMetricFocus ? 1.0f : 0.0f);
    std::memcpy(rows, &dofU, sizeof dofU);
    return {metricRequested, useMetricFocus};
}
void prismaTogetherRows(float (&rows)[13][4], const PrismaEffect& e, const PrismaPassView& f, const mat4& before, const PrismaTogether& t) {
    const PrismaEffect* temporalEffect = &e; struct { float px[4], p0[4], sun[4], inv0[16], prev0[16], jitter[4], inputPx[4]; } uniforms{};
    const bool local = t.local, useHistory = t.history;
    put(uniforms.px, 1.0f / float(t.width), 1.0f / float(t.height), f.flipped ? 1.f : 0.f, local && t.phases ? 1.f : 0.f);
    put(uniforms.inputPx, 1.0f / float(f.width), 1.0f / float(f.height), local ? 0.f : temporalEffect->get("reconstructionSharpness"),
        local ? (t.drawn ? 1.f : 0.f) : (useHistory && t.mapped ? 1.f : 0.f));
    put(uniforms.p0, f.depthZeroToOne ? 1.0f : 0.0f, useHistory ? 1.0f : 0.0f, temporalEffect->get("historyWeight"), temporalEffect->get("reactiveStrength"));
    put(uniforms.sun, temporalEffect->get("depthThreshold"), temporalEffect->get("motionScale"), t.reactive ? 1.0f : 0.0f, temporalEffect->get("historyConfidence"));
    put(uniforms.jitter, t.jitter.x, t.jitter.y, t.jitterBefore.x, t.jitterBefore.y);
    std::memcpy(uniforms.inv0, f.inverse.m, 64); std::memcpy(uniforms.prev0, before.m, 64); std::memcpy(rows, &uniforms, sizeof uniforms);
}
void prismaAdaptRows(float (&rows)[3][4], const PrismaEffect& a, bool flipped, float dt, bool before) {
    put(rows[0], a.get("darkAdaptation"), a.get("darkEV"), flipped ? 1.f : 0.f, 0);
    put(rows[1], dt, a.get("speedUp"), a.get("speedDown"), before ? 1.0f : 0.0f);
    put(rows[2], a.get("keyValue"), a.get("minEV"), a.get("maxEV"), a.get("compensation"));
}
void prismaScreenRows(PrismaSpaceRows& rows, PrismaScreenPass pass, const PrismaScreenInput& in) {
    put(rows[0], 1.0f / float(in.width), 1.0f / float(in.height), in.flipped ? 1.f : 0.f, 0); put(rows[1], 0, 0, 0, 0);
    const PrismaEffect* e = in.effect;
    switch (pass) {
        case PrismaScreenPass::SmaaEdges: put(rows[1], e->get("threshold"), 0, 0, 0); break;
        case PrismaScreenPass::SmaaWeights: put(rows[1], std::min(std::round(e->get("searchSteps")), float(smaaSearchSteps(in.quality))), e->get("cornerRounding"), 0, 0); break;
        case PrismaScreenPass::Fxaa: put(rows[1], e->get("subpixel"), 0, 0, 0); break;
        case PrismaScreenPass::FsrLarger: put(rows[1], float(in.fromWidth), float(in.fromHeight), float(in.width), float(in.height)); break;
        case PrismaScreenPass::FsrCrisp: put(rows[1], std::exp2(-(1.0f - std::clamp(e->get("sharpness"), 0.0f, 1.0f)) * 2.0f), 0, 0, 0); break;
        case PrismaScreenPass::Shrink: put(rows[1], float(in.width), float(in.height), float(in.samplesPerAxis), 0); break;
        default: break;
    }
}
}
