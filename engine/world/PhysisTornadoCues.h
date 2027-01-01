// PHYSIS tornado cues (2026-11-22): pure, device-free planners that turn the
// tornadoes and debris of a NaturePresentationFrame into SpectraFX emitter
// commands (dust funnel, ground skirt, flying debris) and a positional roar,
// plus the built-in effect / sound definitions. Applied by
// PhysisNatureFxHost / PhysisNatureAudioHost; floats, presentation only.
// The choices are in Fledge: engine/fledge/nature_cues.fdg, the built-in looks and sounds in nature_looks.fdg.
#pragma once
#include "engine/world/PhysisNatureCues.h"
#include "engine/data/Json.h"
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::world {

// Funnel = dust funnel, FireFunnel = flames/glow/embers/smoke of a fire whirl,
// Spray = waterspout column + base cascade + ring on the water, Ember = one
// flying ember, Scar = ground scour mark. The funnel look blends from dust to
// fire (or spray) by quantized levels: the old emitter fades while the new one
// starts, so the change is gradual.
enum class TornadoFxLayer : std::uint8_t { Funnel = 0, Debris = 1, FireFunnel = 2, Spray = 3, Ember = 4, Scar = 5 };
constexpr std::size_t kTornadoFxLayers = 6;
enum class TornadoFxOp : std::uint8_t { Start, Move, Stop };

struct TornadoFxCommand {
    TornadoFxOp op = TornadoFxOp::Start;
    TornadoFxLayer layer = TornadoFxLayer::Funnel;
    std::uint64_t key = 0;
    float x = 0, y = 0, z = 0;
    float scale = 1;
    float tint[4] = {1, 1, 1, 1};
};

struct TornadoFxPolicy {
    std::uint32_t maxFunnels = 4;
    std::uint32_t maxDebris = 96;
    std::uint32_t maxEmbers = 96;
    std::uint32_t maxScars = 160;
    std::uint32_t levels = 4;          // intensity quantization (restart on change)
    std::uint32_t fireLevels = 6;      // fireness quantization
    std::uint32_t sprayLevels = 4;
    float minFireness = 0.05f, minSpray = 0.05f, minScarDepth = 0.03f;
    float funnelScalePerCoreMeter = 1; // built-in funnel: scale 1 = 1 m core
    float minFunnelScale = 0.5f, maxFunnelScale = 60;
};

// Per render frame. `since` = seconds since the frame's tick was committed:
// positions are extrapolated with the last tick's motion so the funnel and
// debris glide instead of stepping at the simulation rate.
class TornadoFxPlanner {
public:
    explicit TornadoFxPlanner(TornadoFxPolicy p = {}) : policy_(p) {}
    std::size_t active(TornadoFxLayer l) const;
    std::vector<TornadoFxCommand> clear();
    std::vector<TornadoFxCommand> plan(const NaturePresentationFrame& f, float since, double secondsPerTick);

private:
    TornadoFxPolicy policy_;
    std::vector<NatureCue> cues_;
};
// Built-in funnel: scale 1 = 1 m core radius; the column is ~14 core radii
// tall and widens upward. Local space, so ps.move carries the live particles
// with the vortex. A project overrides it with fx/physis_tornado.json.
std::string physisTornadoEffectJson();
// One flying debris piece.
std::string physisTornadoDebrisEffectJson();
// Fire whirl; tint alpha = fireness share.
std::string physisTornadoFireEffectJson();
std::string physisTornadoSprayEffectJson();
std::string physisTornadoEmberEffectJson();
std::string physisTornadoScarEffectJson();

enum class TornadoAudioOp : std::uint8_t { Start, Update, Stop };
enum class TornadoSound : std::uint8_t { Roar = 0, FireRoar = 1 };
struct TornadoAudioCommand {
    TornadoAudioOp op = TornadoAudioOp::Start;
    TornadoSound sound = TornadoSound::Roar;
    std::uint64_t key = 0;
    float x = 0, y = 0, z = 0, volume = 0, pitch = 1;
};
struct TornadoAudioPolicy {
    std::uint32_t maxVoices = 2;
    float audibleMeters = 260;
    float volumeSlewPerSecond = 1.2f;
};

class TornadoAudioPlanner {
public:
    explicit TornadoAudioPlanner(TornadoAudioPolicy p = {}) : policy_(p) {}
    std::size_t voices() const { return cues_.size(); }
    std::size_t fireVoices() const;
    float fireVolume(std::uint64_t key) const;
    std::vector<TornadoAudioCommand> clear();
    std::vector<TornadoAudioCommand> plan(const NaturePresentationFrame& f, float lx, float ly, float lz, float dt);

private:
    TornadoAudioPolicy policy_;
    std::vector<NatureCue> cues_;
};

inline const char* tornadoSoundName() { return "physis_tornado_loop"; }
inline const char* tornadoFireSoundName() { return "physis_firestorm_loop"; }

// Adds the synthesized roars unless the project ships "physis_tornado_loop"
// / "physis_firestorm_loop". Returns how many were added.
int addPhysisTornadoSounds(Json& bank);

} // namespace nemi::world
