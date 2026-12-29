// SpectraFX data-driven entity effects: ONE mechanism for every host.
//
// Effects are declared in data (rules.json / map.json "spectraFx" block, or
// inline "spectraFx" objects on rules entries such as unit types, weapons or
// abilities). They spawn with an entity, follow it, react to its cues and die
// with it. Hosts only enumerate their presented entities each frame with a
// list of selector strings and forward named cues; the presenter owns every
// effect instance. No game knowledge here: every client and any
// other host use the same table and presenter (docs/spectrafx-entity-effects.md).
//
//   "spectraFx": {
//     "entities": {
//       "type:tank": {
//         "attach": [ {"effect": "engine_smoke", "offset": [0, 0.8, -0.6],
//                      "when": "moving", "direction": "backward"} ],
//         "on": { "spawned": "spawn_flash", "died": {"effect": "explosion", "scale": 1.4},
//                 "fired": "muzzle_flash" }
//       },
//       "unit": { "attach": [ {"effect": "smoke_damaged", "when": "damaged", "below": 0.4} ] }
//     }
//   }
//
// Effect names resolve to a SpectraFX GPU asset fx/gpu/<name>.gpu.json when it
// exists (GPU compute or the CPU twin, see SpectraFxHybridEmitter), otherwise
// to a CPU effect fx/<name>.json of ParticleSystem.
//
// Presentation only: reads poses, never writes gameplay state.
// The calculations are Fledge: engine/fledge/fx_entities.fdg.
#pragma once
#include "ParticleSystem.h"
#include "SpectraFxCueBridge.h"
#include "engine/data/Json.h"
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace nemi::fx {

struct SpectraFxEffectRef {
    enum class When : uint8_t { Always, Moving, Idle, Damaged };
    enum class Axis : uint8_t { Up, Forward, Backward };
    std::string effect;
    render::float3 offset{};   // x right, y up, z forward of the entity heading
    float scale = 1;
    When when = When::Always;
    float below = 0.5f;        // Damaged: health fraction under which it plays
    Axis axis = Axis::Up;      // emission axis
    bool kill = false;         // on stop: remove particles instead of fading
    float seconds = 3;         // GPU one-shot ownership (cues)
};

class SpectraFxEntityTable {
public:
    struct Resolved {
        std::vector<SpectraFxEffectRef> attach;
        std::unordered_map<std::string, SpectraFxEffectRef> on;
    };
    SpectraFxEntityTable();
    ~SpectraFxEntityTable();
    SpectraFxEntityTable(SpectraFxEntityTable&&) noexcept;
    SpectraFxEntityTable& operator=(SpectraFxEntityTable&&) noexcept;

    // `block` = the "spectraFx" object. Later reads override earlier ones
    // selector by selector (rules first, then map).
    bool read(const Json& block, std::string* error = nullptr);
    // Inline declarations on a data list: every element (array) or member
    // (object) with a "spectraFx" object becomes the rule of selector
    // prefix + element[idKey] (or the member key). Example: rules "types"
    // with prefix "type:" and id "id".
    bool readInline(const Json& list, const std::string& prefix, const char* idKey = "id", std::string* error = nullptr);
    bool empty() const { return size() == 0; }
    size_t size() const;
    // Every effect name mentioned (hosts may preload / probe GPU assets).
    std::vector<std::string> effectNames() const;
    // Merge every matching selector, general first: attach lists add up,
    // later cue bindings override earlier ones (null removes).
    int resolve(const std::vector<std::string>& selectors);
    Resolved resolved(int index) const;

private:
    friend class SpectraFxEntityEffects;
    struct State;
    std::unique_ptr<State> state_;
};

// Per-frame presenter. Host order each frame (render thread):
//   beginFrame(dt); entity(...) for every presented entity; cue(...) for
//   events; endFrame(); then at the host's GPU safe point flushGpu(...).
class SpectraFxEntityEffects {
public:
    struct Pose {
        render::float3 position{};
        render::float3 forward{0, 0, 1};
    };
    struct Backend {
        ParticleSystem* cpu = nullptr;
        // True when fx/gpu/<name>.gpu.json is a valid SpectraFX GPU asset.
        std::function<bool(const std::string&)> isGpuAsset;
        // Register cue id -> GPU asset (HybridPlayback::route).
        std::function<void(uint32_t id, const std::string& asset, float oneShotSeconds)> routeGpu;
    };
    // The first numbers of fx_entities.fdg.
    struct Stats {
        uint64_t spawned = 0, died = 0, despawned = 0, cues = 0;
        uint64_t attachedStarted = 0, attachedStopped = 0;
        uint64_t cpuPlays = 0, gpuPlays = 0, missingEffects = 0;
        uint64_t entities = 0, liveAttachments = 0;
    };
    static constexpr uint32_t kRouteBase = 0x5F000000u;

    SpectraFxEntityEffects() = default;
    ~SpectraFxEntityEffects() = default;
    SpectraFxEntityEffects(const SpectraFxEntityEffects&) = delete;
    SpectraFxEntityEffects& operator=(const SpectraFxEntityEffects&) = delete;

    // liveEdit (LivePatch fx-entities on a paused frame): live particles fade instead of vanishing, and the
    // entities re-adopted at the next frame keep their one-shot "spawned" cue silent (they did not just appear).
    void configure(SpectraFxEntityTable table, Backend backend, bool liveEdit = false);
    bool enabled() const;
    SpectraFxEntityTable& table() { return table_; }
    const SpectraFxEntityTable& table() const { return table_; }
    int rule(const std::vector<std::string>& selectors) { return table_.resolve(selectors); }

    void beginFrame(float dt);
    // health: 0..1, negative = unknown. alive=false keeps the entity known
    // (corpse) but stops its attachments and fires "died" once.
    void entity(uint64_t id, int rule, const Pose& pose, bool alive = true, float health = -1);
    // Named cue on a presented entity ("fired", "hit", "ability:heal" ...).
    // Unknown cue names without a binding are ignored. "died" marks the
    // entity dead (stops attachments) even when it vanishes this frame.
    void cue(uint64_t id, std::string_view name, const Pose& pose);
    // Same, at the entity's last presented pose.
    void cue(uint64_t id, std::string_view name);
    // Pose of a presented entity (false when unknown).
    bool pose(uint64_t id, Pose& out) const;
    // Cue without an entity (impact at a point) resolved by selectors.
    void cueAt(int rule, std::string_view name, const Pose& pose);
    // Entities not reported since beginFrame left the scene: "despawned"
    // (if still alive), attachments stop.
    void endFrame();
    // GPU cues queued since the last flush, for the host's safe point
    // (HybridPlayback::dispatch inside beginFrame, outside passes).
    template<class Dispatch>
    void flushGpu(Dispatch&& dispatch) {
        for (const auto& cue : pendingGpu_) dispatch(cue);
        pendingGpu_.clear();
    }
    size_t pendingGpu() const { return pendingGpu_.size(); }
    // New match / rollback / floating origin: forget entities. kill=true
    // removes CPU particles at once; GPU instances get Kill cues.
    void reset(bool killParticles = true);
    const Stats& stats() const;
    bool tracked(uint64_t id) const;

private:
    int64_t call(int what, int64_t a = 0, int64_t b = 0, const void* at = nullptr, std::string_view text = {}) const;

    SpectraFxEntityTable table_;
    Backend backend_;
    std::vector<SpectraFxCue> pendingGpu_;
};

} // namespace nemi::fx
