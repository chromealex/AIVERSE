// Recipe model entries may draw one loaded model several times:
//   {"id": ..., "path": ..., "bake": false, "instances": [{"translation": [x,y,z], "yawDegrees": 25,
//     "persistentId": 1234}, ...]}
// Each instance is translation * rotateY(yaw) * entry scale; a nonzero persistentId gives the draw a
// stable identity (Renderer3D LOD report, motion tracking). Without "instances" the entry keeps its
// single translation/scale transform. Used by SceneAssets (eager) and BenchStreaming (streamed).
#pragma once
#include "engine/render/Math3D.h"
#include "engine/render/Renderer3D.h"
#include "engine/data/Json.h"
#include <cmath>
#include <stdexcept>
#include <vector>

namespace aiverse::bench {
struct ModelInstance { render::mat4 world; uint64_t persistentId = 0; };

inline std::vector<ModelInstance> parseModelInstances(const Json& entry, render::float3 scale) {
    std::vector<ModelInstance> out;
    constexpr float deg = 0.0174532925199433f;
    for (const auto& i : entry["instances"].items()) {
        const auto& t = i["translation"];
        if (!t.isArray() || t.size() != 3) throw std::runtime_error("model instances need a translation xyz");
        const double yaw = i["yawDegrees"].toDouble(0), id = i["persistentId"].toDouble(0);
        if (!std::isfinite(yaw) || !(id >= 0 && id < 9007199254740992.0) || id != std::floor(id))
            throw std::runtime_error("model instance: finite yawDegrees, integer persistentId >= 0");
        ModelInstance m;
        m.world = render::mat4::translate({float(t[0].toDouble()), float(t[1].toDouble()), float(t[2].toDouble())}) *
                  render::mat4::rotateY(float(yaw) * deg) * render::mat4::scale(scale);
        m.persistentId = uint64_t(id);
        out.push_back(m);
    }
    return out;
}
inline void drawModelInstances(render::Renderer3D& r, const render::Model& model, const render::mat4& single,
                               const std::vector<ModelInstance>& instances,
                               const std::vector<render::mat4>* nodeWorld = nullptr) {   // per-node override (switch rockers)
    if (nodeWorld && nodeWorld->size() != model.nodes.size()) nodeWorld = nullptr;
    if (instances.empty()) { render::ModelDraw md; md.model = &model; md.world = single; md.nodeWorld = nodeWorld; r.drawModel(md); return; }
    for (const auto& i : instances) {
        render::ModelDraw md; md.model = &model; md.world = i.world; md.persistentId = i.persistentId; md.nodeWorld = nodeWorld;
        r.drawModel(md);
    }
}
}
