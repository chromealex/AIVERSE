#pragma once

#include <algorithm>
#include "engine/data/Json.h"
#include "engine/render/Math3D.h"

namespace nemi::render {

struct CameraEdgeScroll {
    float zonePx = 3, delaySeconds = 0, speed = 1;

    static CameraEdgeScroll fromManifest(const Json& manifest) {
        const auto& block = manifest["edgeScroll"];
        auto setting = [&](const char* name, float fallback) {
            return block[name].isNumber() ? std::max(0.f, float(block[name].toDouble())) : fallback;
        };
        return {setting("zonePx", 3), setting("delaySeconds", 0), setting("speed", 1)};
    }
};

class EdgeScrollPointer {
public:
    struct Axis { // EdgeWait in Fledge
        float elapsed = 0;
        int direction = 0;
    };

private:
    Axis x_, y_;

public:
    void reset() { x_ = {}; y_ = {}; }

    // engine/fledge/camera_ground.fdg, edge
    float2 sample(const CameraEdgeScroll& settings, float x, float y, float w, float h, float dt, bool enabled);
};

} // namespace nemi::render
