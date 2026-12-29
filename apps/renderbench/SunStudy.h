#pragma once
#include "engine/render/StaticPointShadows.h"
#include "engine/data/Json.h"
#include "engine/render/fledge/BenchWalk.h"
namespace nemi::bench {
// Offline diagnostic: rank sun directions against artist-marked screen-space receivers.
// Uses the existing opaque BVH; candidates still require a real shader/shadow-map capture. The rules are in engine/fledge/bench_sun.fdg.
inline Json studySun(const render::StaticShadowGeometry& geometry,const render::Camera& camera,
                     float aspect,const Json& targets) {
    return Json::parse(fledge::benchSun(camera.eye(),camera.target,camera.fovY,aspect,targets.dump(-1),
        [&](render::float3 from,render::float3 way,render::float3& normal){return geometry.distance(from,way,500,&normal);}));
}
}
