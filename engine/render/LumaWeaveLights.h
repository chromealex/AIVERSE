// LumaWeave: stable, game-independent source registry for mass dynamic direct lighting.
// This is a PRESENTATION snapshot, not an authoritative ECS/save/replication store.
// Direct lighting and GI share source identity, but never share accumulated radiance.
// The old LightSystem is deliberately unchanged; adoption is explicit and opt-in.
#pragma once
#include "Math3D.h"
#include "ShadowVisibilityProvider.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::render {

// Sphere / Tube are area sources shaded with a representative point (the
// tube's closest axis point; a sphere's diffuse equals its centre's) and a
// GGX lobe widened by the source's angular size.
enum class LumaLightKind : uint8_t { Point=0, Spot=1, Sphere=2, Tube=3 };

// The same fields in the same order as SceneLamp of engine/fledge/lamp_cells.fdg.
struct LumaLight {
    uint64_t key=0;                        // stable ECS/scene source, MUST NOT be frame index
    uint64_t virtualShadowLifetime=0; // zero keeps the existing ray-only path
    float3 position{};
    float3 direction{0,-1,0};              // normalized for Spot; ignored for Point
    float3 color{1,1,1};                   // linear RGB, NO baked/mapped contribution
    float radius=4;                        // world metres, finite extent
    float intensity=1;                     // linear nonnegative energy scale
    float cosInner=1, cosOuter=0;           // Spot inner/outer cone cosines
    float sourceRadius=0;                  // Sphere / Tube emitter radius (metres)
    float halfLength=0;                    // Tube half length along `direction`
    float importanceBias=1;                // sampling weight ONLY, never brightness
    LumaLightKind kind=LumaLightKind::Point;
    bool castsShadows=true;
    bool contributesToGi=false;           // ONLY if this light was NOT baked as static
    ShadowVisibilityMode shadowMode=ShadowVisibilityMode::Auto;
};

struct LumaLightBounds {
    float3 min{},max{};
};

LumaLightBounds lumaLightBounds(const LumaLight& light);
bool lumaSameLight(const LumaLight& a,const LumaLight& b);
bool lumaValidLight(const LumaLight& light);

struct LumaLightEdit {
    uint64_t key=0;
    LumaLightBounds previous{},current{}; // both ends of a moved light must invalidate GI
    bool hadPrevious=false,hasCurrent=false;
    bool affectGi=false;
};

struct LumaPublishResult {
    bool changed=false;
    uint64_t revision=0;
    size_t inserted=0,removed=0,updated=0;
    std::vector<LumaLightEdit> edits;  // stable-key ordered, source-change notifications
};

class LumaWeaveRegistry {
public:
    static constexpr size_t kMaxSources=4096;

    LumaPublishResult publish(std::vector<LumaLight> next);

    const std::vector<LumaLight>& lights() const {return lights_;}
    uint64_t revision() const {return revision_;}
    const LumaLight* find(uint64_t key) const {
        auto it=std::lower_bound(lights_.begin(),lights_.end(),key,
                                 [](const LumaLight& l,uint64_t k){return l.key<k;});
        return it!=lights_.end() && it->key==key ? &*it : nullptr;
    }
private:
    std::vector<LumaLight> lights_;
    uint64_t revision_=0;
};

} // namespace nemi::render
