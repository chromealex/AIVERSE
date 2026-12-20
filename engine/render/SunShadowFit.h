#pragma once
#include "Math3D.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render {

// GPU-TWIN: exempt — per-view configuration of the existing GPU shadow pass.
// SIMD: exempt — eight corners of one host-selected inspection subject.
// All lengths are in renderer units. Rebuild from receiver bounds each frame.
struct SunShadowFit {
    float3 lo{}, hi{};
    float sunward = 40.f, behind = 10.f;
    float padding = .01f, normalBias = 1.35f, filterTexels = 2.f;

    bool validDepth() const {
        return std::isfinite(sunward) && sunward>=.01f && sunward<=40000.f;
    }

    static bool validBox(float3 a, float3 b) {
        return std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(a.z) &&
               std::isfinite(b.x) && std::isfinite(b.y) && std::isfinite(b.z) &&
               a.x<=b.x && a.y<=b.y && a.z<=b.z;
    }

    // Directional rays keep the same light-space UV. Include complete model
    // bounds on tilt, including parts outside the main camera's frustum.
    bool includeCaster(float3 a, float3 b, const mat4& world) {
        if (!validBox(a,b) || !validBox(lo,hi)) return false;
        auto lower=lo, upper=hi;
        for (int i=0;i<8;++i) {
            const float3 p=world.transformPoint({i&1?b.x:a.x,i&2?b.y:a.y,i&4?b.z:a.z});
            if (!validBox(p,p)) return false;
            lower=min3(lower,p);
            upper=max3(upper,p);
        }
        lo=lower;
        hi=upper;
        return true;
    }

    // Stable near plane for a bounded inspection orbit. Pass the minimum
    // guaranteed clearance over the orbit, not the current tilted height.
    static float inspectionNear(float orbitRadius,float minimumClearance) {
        return std::min(.1f*orbitRadius,.6f*minimumClearance);
    }
};
}
