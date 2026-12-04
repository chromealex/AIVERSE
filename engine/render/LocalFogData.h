#pragma once
#include "LocalFog.h"
#include "../data/Json.h"
#include <vector>

namespace aiverse::render {
// A map replaces the complete project atmosphere. Never publish a partial list.
inline bool readLocalFog(const Json& game, const Json& map, LocalFogSettings& settings,
                         LocalFogScene& scene, std::vector<std::string>* issues = nullptr) {
    const Json& block = (map.has("localFog") ? map : game)["localFog"];
    auto reject = [&](const char* message) {
        if (issues) issues->push_back(std::string("localFog: ") + message);
        return false;
    };
    LocalFogScene next;
    LocalFogSettings options;
    if (!block.isNull()) {
        if (!block.isObject() || block["enabled"].type() != Json::Type::Bool)
            return reject("expected an object with boolean enabled");
        options.enabled = block.getBool("enabled");
        if (block.has("ambient")) {
            const auto& value = block["ambient"];
            if (!value.isNumber() || !std::isfinite(value.toDouble()) || value.toDouble()<0 || value.toDouble()>10)
                return reject("ambient outside [0,10]");
            options.ambient = float(value.toDouble());
        }
        const auto& list = block["volumes"];
        if ((options.enabled || block.has("volumes")) && (!list.isArray() || list.size() > LocalFogScene::capacity))
            return reject("expected at most eight volumes");
        auto vec = [](const Json& a, float3& out) {
            if (!a.isArray() || a.size() != 3) return false;
            for (const auto& value : a.items()) if (!value.isNumber()) return false;
            out = {float(a[size_t(0)].toDouble()), float(a[size_t(1)].toDouble()), float(a[size_t(2)].toDouble())};
            return std::isfinite(out.x) && std::isfinite(out.y) && std::isfinite(out.z);
        };
        for (const auto& obj : list.items()) {
            FogVolume v;
            const auto id = obj.getInt("id");
            if (id <= 0 || id > UINT32_MAX || obj["id"].numberLiteral() != std::to_string(id))
                return reject("invalid volume id");
            v.id = uint32_t(id);
            for (const auto& old : next.volumes()) if (old.id == v.id) return reject("duplicate volume id");
            if (!vec(obj["center"],v.region.center) || !obj["density"].isNumber() ||
                (obj.has("color") && !vec(obj["color"],v.color))) return reject("invalid center, density or color");
            v.density = float(obj["density"].toDouble());
            if (obj.has("feather")) {
                if (!obj["feather"].isNumber()) return reject("invalid feather");
                v.region.feather = float(obj["feather"].toDouble());
            }
            if (obj.has("halfExtents")) {
                v.region.shape = FogShape::Obb;
                float3 r{};
                if (obj.has("radius") || !vec(obj["halfExtents"],v.region.halfExtents) ||
                    (obj.has("rotation") && !vec(obj["rotation"],r))) return reject("invalid box");
                constexpr float rad = .01745329252f;
                v.region.orientation = quat::axisAngle({0,1,0},r.y*rad) * quat::axisAngle({1,0,0},r.x*rad)
                                     * quat::axisAngle({0,0,1},r.z*rad);
            } else {
                if (!obj["radius"].isNumber() || obj.has("rotation")) return reject("invalid sphere");
                v.region.radius = float(obj["radius"].toDouble());
            }
            if (!next.upsert(v)) return reject("volume outside the supported range");
        }
    }
    settings = options;
    scene = next;
    return true;
}
} // namespace aiverse::render
