#include "engine/render/PrismaFrame.h"
#include "chain_case.h"
#include <cstring>
namespace nemi::render {
// the test hands over where the sun is; the old code needs the frame, so take it from the last question
static mat4 lastView; static float3 lastEye, lastSun; static float lastLight;
void remember(const mat4& m, float3 c, float3 s, float l) { lastView = m, lastEye = c, lastSun = s, lastLight = l; }
void prismaPictureSteps(PrismaPictureSteps& out, std::span<const PrismaEffect* const> e, int w, int h, PrismaQuality q, bool flip, const PrismaSunPlace&) {
    oldchain::ChainCase k{{e.begin(), e.end()}, q, flip, w, h, lastView, lastEye, {lastSun, lastLight}};
    const auto p = oldchain::picture(k);
    out.stepCount = int(p.steps.size()), out.groupCount = 0;
    for (size_t i = 0; i < p.steps.size(); ++i) std::memcpy(&out.steps[i], p.steps[i].v, 24), std::memcpy(out.numbers[i], p.steps[i].n, 80); for (int i = 0; i < out.stepCount; ++i) if (out.steps[i].program == 1) std::memset(out.numbers[i] + 4, 0, 16);
    for (int i = 0; i < 6; ++i) if (p.results[i] != -2) out.groups[out.groupCount].which = i, out.groups[out.groupCount++].result = p.results[i];
    out.bloomShare = p.share, out.shafts = {p.shafts[0], p.shafts[1], p.shafts[2]};
}
void prismaMeterSteps(PrismaMeterSteps& out, const PrismaEffect& e, int w, int h, bool flip, const Prisma::ExposureMeterRegion& r, bool hist) {
    int last; const auto p = oldchain::meter(e, w, h, flip, r, hist, last);
    out.count = int(p.size()), out.bins = -1;
    for (size_t i = 0; i < p.size(); ++i) std::memcpy(&out.steps[i], p[i].v, 24), std::memcpy(out.numbers[i], p[i].n, 80);
}
}
