#pragma once
#include "engine/game/ObjectDeformation.h"
#include "engine/render/PointDeformation.h"

namespace aiverse::game {
inline std::vector<render::PointPush> deformationPushes(const DeformationShape& shape,float hp){
    std::vector<render::PointPush> out;
    const float amount=shape.byHealth?1.f-std::clamp(hp,0.f,1.f):1.f;
    for(const auto& p:shape.points){
        auto f=[](Real v){return float(v.toDouble());};
        const auto delta=render::float3{f(p.dx),f(p.dy),f(p.dz)}*(amount*f(p.strength));
        if(render::dot(delta,delta)>0)
            out.push_back({{f(p.x),f(p.y),f(p.z)},f(p.radius),delta});
    }
    return out;
}

// Interior anchors sample the actual combined field. Opposing pushes cancel.
inline bool interiorVisible(const Json& zone,const std::vector<render::PointPush>& pushes){
    auto f=[&](const char* name){return float(zone[name].toDouble(0));};
    auto delta=render::pointDisplacement({f("x"),f("y"),f("z")},pushes);
    const float threshold=std::max(0.f,float(zone["threshold"].toDouble(.01)));
    const float squared=render::dot(delta,delta);
    return squared>0&&squared>=threshold*threshold;
}

} // namespace aiverse::game
