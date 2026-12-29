// PHYSIS nature cues (2026-11-21): pure, device-free planners that turn
// NaturePresentationFrame into SpectraFX emitter commands and audio voice
// commands, plus the built-in fallback effect/sound definitions.
//
// Thin adapters apply the commands: PhysisNatureFxHost.h (fx::ParticleSystem)
// and PhysisNatureAudioHost.h (audio::AudioEngine). Splitting the decision
// logic from the device keeps it testable headless and lets other renderers
// (web, Vulkan clients, studio) reuse the same choices.
//
// The choices are in Fledge: engine/fledge/nature_cues.fdg, the built-in looks and sounds in nature_looks.fdg.
// Presentation-only: floats, render-frame time, never touches ECS.
#pragma once
#include "engine/world/PhysisNaturePresentation.h"
#include "engine/data/Json.h"
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::world {

// What a planner has running (Cue in nature_cues.fdg), by layer and key.
struct NatureCue {
    std::uint64_t key = 0;
    std::int32_t what = 0, layer = 0, level = 0;
    float x = 0, y = 0, z = 0, scale = 1;
    float tint[4] = {1, 1, 1, 1};
};

// ---------------------------------------------------------------- VFX plan

enum class NatureFxLayer : std::uint8_t { Flame = 0, Smoke = 1 };
enum class NatureFxOp : std::uint8_t { Start, Move, Stop };

struct NatureFxCommand {
    NatureFxOp op = NatureFxOp::Start;
    NatureFxLayer layer = NatureFxLayer::Flame;
    std::uint64_t key = 0;       // flame point key (stable)
    float x = 0, y = 0, z = 0;
    float scale = 1;             // quantized intensity -> effect scale
    float tint[4] = {1, 1, 1, 1};
};

struct NatureFxPolicy {
    std::uint32_t maxFlames = 160;
    std::uint32_t maxSmoke = 64;
    std::uint32_t levels = 4;          // intensity quantization (restart on change)
    float flameMinScale = 0.45f, flameMaxScale = 1.6f;
    float smokeMinScale = 0.7f, smokeMaxScale = 2.2f;
    float smokeEvery = 2;              // ~1 smoke column per N flame points
};

class NatureFxPlanner {
public:
    explicit NatureFxPlanner(NatureFxPolicy policy = {}) : policy_(policy) {}
    const NatureFxPolicy& policy() const { return policy_; }
    std::size_t active(NatureFxLayer layer) const;
    // Emits Stop for every tracked instance (map change, disable, rollback).
    std::vector<NatureFxCommand> clear();
    std::vector<NatureFxCommand> plan(const NaturePresentationFrame& frame);

private:
    NatureFxPolicy policy_;
    std::vector<NatureCue> cues_;
};

// Built-in fallback effects. A project overrides them by shipping
// fx/physis_flame.json / fx/physis_smoke.json (same names). Flames and smoke
// use "externalForces", so ParticleSystem::setWind (PHYSIS wind) bends them.
std::string physisFlameEffectJson();
std::string physisSmokeEffectJson();

// --------------------------------------------------------------- audio plan

enum class NatureAudioOp : std::uint8_t { Start, Update, Stop };
enum class NatureSound : std::uint8_t { FireLoop = 0, WindLoop = 1 };

struct NatureAudioCommand {
    NatureAudioOp op = NatureAudioOp::Start;
    NatureSound sound = NatureSound::FireLoop;
    std::uint64_t key = 0;     // cluster key; wind uses key 1
    bool positional = true;
    float x = 0, y = 0, z = 0;
    float volume = 0, pitch = 1;
};

struct NatureAudioPolicy {
    std::uint32_t maxFireVoices = 4;
    float fireAudibleMeters = 140;   // clusters beyond are not voiced
    float hysteresis = 1.25f;        // a voiced cluster keeps its slot unless
                                     // a rival is this much stronger
    float windMinSpeed = 2, windFullSpeed = 18;
    float volumeSlewPerSecond = 1.5f;
};

class NatureAudioPlanner {
public:
    explicit NatureAudioPlanner(NatureAudioPolicy p = {}) : policy_(p) {}
    std::size_t fireVoices() const;
    bool windVoice() const;
    std::vector<NatureAudioCommand> clear();
    // listener: scene metres. dt: render seconds since previous call.
    std::vector<NatureAudioCommand> plan(const NaturePresentationFrame& frame, float lx, float ly, float lz, float dt);

private:
    NatureAudioPolicy policy_;
    std::vector<NatureCue> cues_;
};

inline const char* natureSoundName(NatureSound s) {
    return s == NatureSound::FireLoop ? "physis_fire_loop" : "physis_wind_loop";
}

// Adds synthesized fallback loops to an audio bank (audio.json) unless the
// project already defines sounds with these names (real recordings win).
// Returns the number of sounds added.
int addPhysisNatureSounds(Json& bank);

} // namespace nemi::world
