// Hall space of a museum room published in scene.json museum.halls[] (tools/renderbench/
// museum_showcase.py hall_frame): S = (x = -v, y up from the hall floor, z = u), origin at the hall
// origin. Right-handed; +Z runs into the room. Content data from museum_rooms/<id>.py is in S.
#pragma once
#include "engine/data/Json.h"
#include "engine/render/Math3D.h"
#include <cmath>
#include <string>

namespace aiverse::bench {
struct HallSpace {
    bool valid = false;
    render::float3 origin{}, forward{0, 0, 1}, right{1, 0, 0};
    float yaw = 0;              // rotation about +Y taking S +Z onto forward
    Json data;                  // museum.halls[i].data (copy)
    render::mat4 toWorld() const { return render::mat4::trs(origin, render::quat::axisAngle({0, 1, 0}, yaw), {1, 1, 1}); }
    render::float3 point(render::float3 s) const { return origin + forward * s.z - right * s.x + render::float3{0, s.y, 0}; }
    render::float3 direction(render::float3 s) const { return forward * s.z - right * s.x + render::float3{0, s.y, 0}; }
    render::float3 local(render::float3 w) const {
        const render::float3 d = w - origin;
        return {-render::dot(d, right), d.y, render::dot(d, forward)};
    }
    render::float3 localDirection(render::float3 w) const { return {-render::dot(w, right), w.y, render::dot(w, forward)}; }
    static HallSpace find(const Json& config, const std::string& id) {
        HallSpace h;
        for (const auto& hall : config["museum"]["halls"].items()) {
            if (hall.getStr("id") != id) continue;
            auto v3 = [](const Json& j, render::float3 f) {
                return j.isArray() && j.size() == 3 ? render::float3{float(j[0].toDouble()), float(j[1].toDouble()), float(j[2].toDouble())} : f;
            };
            h.origin = v3(hall["origin"], {});
            h.origin.y = float(hall["floorY"].toDouble(h.origin.y));
            h.forward = render::normalize(v3(hall["forward"], {0, 0, 1}));
            h.right = render::normalize(v3(hall["right"], {1, 0, 0}));
            h.yaw = std::atan2(h.forward.x, h.forward.z);
            h.data = hall["data"];
            h.valid = h.data.isObject();
            break;
        }
        return h;
    }
    static render::float3 vec(const Json& j, render::float3 f = {}) {
        return j.isArray() && j.size() == 3 ? render::float3{float(j[0].toDouble()), float(j[1].toDouble()), float(j[2].toDouble())} : f;
    }
};
}
