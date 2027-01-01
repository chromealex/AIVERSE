// Dynamic lights of the unit presentation: glowing types, projectiles, combat flashes, day/night.
//
// Per type (all optional, in the type's "view" block of rules.json):
//   "light":      { "color": [1, 0.6, 0.3], "radius": 4, "intensity": 1.5, "height": 1.2,
//                   "flicker": 0.2, "halo": 0.8, "whileBuilding": false }   constant light
//                   ("halo": world size of the glow sprite, false = none; default radius * 0.2)
//                 or an array of such lights (headlights + engine glow, ...). Spot lights:
//                   "type": "spot", "angle": 40 (cone, degrees), "softness": 0.35, "pitch": 35
//                   (degrees below the horizon), "yaw": 0 (degrees from the object's facing),
//                   "sweep": 45, "sweepSpeed": 25 (searchlight swing, degrees and degrees/s),
//                   "offset": [forward, side] (in the object's frame, e.g. headlights [0.5, ±0.2]),
//                   "beam": 0.45 (visible light shaft, 0 = none; default only for height >= 1.5).
//                 Behaviour (any light): "pattern": "steady" | "pulse" | "strobe" | "beacon" with
//                   "rate" (Hz; beacon spots rotate, beacon points blink); "electric": true dims and
//                   stutters when its owner lacks power, sputters when the object is badly damaged
//                   (default: spots are electric, fires are not); "nightOnly": true switches it on
//                   at dusk and off at dawn.
//                   Spot defaults: radius 9, intensity 2.2, height 1.5, white.
//   "attackLight":     { "color", "radius", "intensity", "time", "halo" }   muzzle flash
//   "projectileLight": { "color", "radius", "intensity", "halo" }           its projectiles
//   "hitLight":        { ... }                                              impact of its attacks
//   "deathLight":      { ... }                                              explosion when it dies
//   "abilityLights":   { "<ability id>": { "color", "radius", "intensity", "time", "halo" } | false }
//                      (default: colour from what the ability does — damage orange, heal green, ...)
//   "contactShadow":   0..1 strength of the soft ground shadow / AO under it, false = none
//                      (default: buildings always, units stronger when sun shadows are off/low)
//   "contactShape":    "box" | "round"  (default: round for 1x1 structures and resource nodes)
// A flash block may be `false` to switch the default off. Defaults: ranged weapons flash and
// their projectiles glow, splash weapons light the impact, every death flashes (structures big).
//
// Day/night: "lighting" block in game.json, overridden per map by the map's "lighting" block:
//   { "time": 0.5,        time of day at the start, 0..1 (0 midnight, 0.25 dawn, 0.5 noon, 0.75 dusk)
//     "dayLength": 600,   game seconds per full day (0 = the time of day stays)
//     "nightLevel": 1,    how dark the night gets, 0..1
//     "clouds": 0.5,      cloud shadow coverage 0..1 (0 = clear sky)
//     "cloudStrength": 0.45, "cloudScale": 1, "wind": [1.2, 0.5]   (world units / s)
//     "storm": 0,         0..1: overcast + lightning flashes (deterministic in game time)
//     "waterReflections": true,   planar reflections on water (High tier only)
//     "combatFlashes": true,      default attack / hit / death / ability flashes; set false when the
//                                 game's particle effects carry their own "light" modules (fx/*.json)
//     "preset": "desert" }   desert | snow | volcanic | overcast | cave (underground: permanent
//                         night, almost no ambient); sets palettes and defaults, fields still win
// Decorative lights (lanterns, lava, campfires) in the map's "lights" array:
//   [{ "x": 10, "z": 12, "height": 1, "color": [1, 0.6, 0.3], "radius": 4, "intensity": 1.5,
//      "flicker": 0.2, "halo": 0.8 }]   ("pos": [x, z] works too); shown once the cell is explored.
//   Spot fields as for types; "yaw" is absolute here (0 = +X, 90 = +Z).
//   "bake": "mixed" | "baked": the light baker (docs/lightbake.md) uses it; "baked" lights stop lighting in realtime.
// Without the block the scene keeps the renderer's default (noon) lighting.
// Testing: NEMI_TIME_OF_DAY=0..1 sets the start time, NEMI_NIGHT=0..1 forces a fixed night amount.
// At night emissive materials glow brighter (Renderer3D::lights.setNightGlow).
#pragma once
#include <cstdint>
#include "engine/core/ECS.h"
#include <string>
#include <vector>
#include "../../data/Json.h"
#include "../../render/Renderer3D.h"
#include "GameFlashLights.h"
#include "../../game/GameData.h"
#include "engine/nav/MapGrid.h"

namespace nemi::game {

struct GameScene;
class GameView;

class GameLights {
public:
    void init(const Rules& rules);
    // Day/night settings: game.json "lighting", then the map's "lighting" (either may be null).
    void configure(const Json& gameLighting, const Json& mapLighting);
    // ... plus the map's decorative "lights" array.
    void configure(const Json& gameLighting, const Json& mapLighting, const Json& mapLights);
    void setNight(float n) { rulesOfSky_.forcedNight = n; }          // < 0: follow the cycle
    // Editor preview: overrides time of day / clouds / storm until switched off.
    void setPreview(bool on, float timeOfDay, float clouds, float storm) { preview_ = {on, timeOfDay, clouds, storm}; }
    // The rows below are those of engine/fledge/scene_lights.fdg, field by field.
    // A constant light (an entry of a type's "light", or a map light): point or spot.
    struct Glow {
        enum class Pattern : int32_t { Steady, Pulse, Strobe, Beacon };
        render::float3 color{1, 0.62f, 0.32f};
        float radius = 4, intensity = 1.5f, height = 1, flicker = 0, halo = -1;
        int32_t whileBuilding = 0, spot = 0;
        float angle = 40, softness = 0.6f, pitch = 35, yaw = 0, sweep = 0, sweepSpeed = 25;
        float beam = 0.45f;            // spot: visible light shaft strength (0 = none)
        float forward = 0, side = 0;   // offset in the object's frame
        Pattern pattern = Pattern::Steady;
        float rate = 1;                // pattern frequency (Hz)
        int32_t electric = 0, nightOnly = 0;
    };
    // Brightness factor 0..1 of a light from its pattern, power, damage and the time of day
    // (night = max(night, dusk)); deterministic in (t, phase).
    static float glowLevel(const Glow& g, float t, float phase, float hp, bool powered, float night);
    // "bake": "mixed" (realtime light, its bounce goes into the baked lightmap) | "baked" (only in the lightmap and
    // the light probes: its realtime light and halo are off while a bake is loaded). agent-lightbake
    struct Light : Glow { float x = 0, z = 0; int32_t bake = 0, sourceIndex = 0; };
    using MapLight = Light;
    static Glow parseGlow(const Json& j);
    // The renderer light of a Glow standing on `ground`, facing `yaw` (radians, 0 = +X) at time t
    // (flicker, sweep; `phase` desynchronises objects). Intensity before day/night scaling.
    static render::PointLight glowLight(const Glow& g, render::float3 ground, float yaw, float scale, float t, float phase);
    static std::vector<MapLight> parseMapLights(const Json& lights);
    static World parseLightWorld(const Json& lights, size_t limit = SIZE_MAX);
    const World* lightWorld() const { return mapLights_.get(); }
    std::vector<MapLight> mapLights() const; // compatibility export, never stored beside ECS
    float night() const { return now_.night; }
    float lightning() const { return now_.lightning; }   // current lightning flash 0..1
    float timeOfDay() const { return now_.time; }
    // Adds this frame's lights to r.lights (call between beginScene and render).
    void draw(render::Renderer3D& r, const GameScene& s, double time, const std::vector<uint8_t>* vision, const MapGrid& grid, const GameView& view);

    struct Flash { int32_t on = 0; render::float3 color; float radius = 0, intensity = 0, time = 0, halo = -1; };
    struct TypeLights {
        std::vector<Glow> glows;         // constant lights ("light": object or array)
        int32_t firstGlow = 0;           // where they begin in the list of all types
        float scale = 1;                 // "scale" of the type's view
        float contact = -1;          // < 0 automatic
        bool contactBox = false;
        Flash attack, projectile, hit, death;
        std::vector<Flash> abilities;    // by ability index of the type
    };
    const TypeLights& typeLights(uint16_t type) const { return types_[type]; }

    // Day/night + weather on the renderer's lighting (pure; called by draw()).
    void updateSky(render::Lighting& l, double seconds, float cycle = -1);   // cycle >= 0: the sim's day phase
    // Lightning brightness 0..1 at a game time for a storm strength (pure function of its inputs).
    static float lightningAt(double seconds, float storm);
    // Towards the sun at a time of the day (0..1) that shines from `noon` at noon.
    static render::float3 sunDirection(render::float3 noon, float time);
    const std::string& preset() const { return preset_; }
    struct Palette { render::float3 sun{1, 1, 1}, sky, ground, fog; float sunK = -1; };   // sunK < 0: unset

private:
    // What the blocks "lighting" of the game and the map say; the words are above.
    struct SkyRules {
        Palette day, night;
        int32_t cycle = 0;              // a lighting block or a test override is present
        int32_t waterReflections = 1, combatFlashes = 1, tonemap = 1, srgbModels = 0;
        float time = 0.5f, dayLength = 0, nightLevel = 1, forcedNight = -1;
        float clouds = 0, cloudStrength = 0.45f, cloudScale = 1, windX = 1.2f, windZ = 0.5f, storm = 0;
        int32_t sunDirSet = 0;          // "sunDir": [x, y, z] towards the sun at noon (map > game)
        render::float3 sunDir;
        float shadowSoftness = -1;      // "shadowSoftness": sun shadow penumbra radius (world), < 0 = renderer default
        float fogDensity = -1;          // "fogDensity": distance fog, < 0 = renderer default
        // "skyDome": gradient sky behind the scene (render::Lighting::skyDome): true or {zenith, height, glow, glowStrength,
        // disc}; map > game per field. The zenith and glow follow day, dusk and night.
        int32_t dome = 0;
        render::float3 zenith{0.39f, 0.568f, 0.67f}, glow{1.0f, 0.702f, 0.318f};
        float zenithHeight = 0.73f, glowStrength = 1;
        int32_t disc = 1;
        // "snowFog": [r, g, b] the air (fog, and with it the sky dome horizon) takes in winter, weighted by
        // "snowFogAmount" (0.6) x render::Lighting::snowCoat (terrain.cover "models"); unset = the air keeps its palette.
        int32_t snowFogSet = 0;
        render::float3 snowFog{0.68f, 0.79f, 0.91f};
        float snowFogAmount = 0.6f;
    };
    // The part of render::Lighting that a day changes.
    struct SkyLight {
        render::float3 sunDir;
        float sunIntensity;
        render::float3 sun, sky, ground, fog;
        float fogDensity, shadowSoftness;
        render::float3 zenith;
        float zenithHeight;
        render::float3 glow;
        float glowStrength, snowCoat;
        int32_t tonemap, srgbModels, dome, disc;
    };
    struct SkyNow { float night = 0, dusk = 0, time = 0.5f, lightning = 0; int32_t haveBase = 0, touched = 0; };
    struct SkyPreview { int32_t on = 0; float time = 0.5f, clouds = 0, storm = 0; };
    // What the time of the day does to the rest of a picture.
    struct SkyMood { render::float3 tint; float nightGlow, cover, cloudStrength, cloudScale, driftX, driftZ, lamps, halos; };
    // Where a lamp stands in this picture; `step` more than `phase` for its pattern.
    struct LampPlace { render::float3 ground; float yaw, scale, phase, step, health; int32_t glow, powered; uint32_t key; int32_t dark; };

    static SkyLight skyLightOf(const render::Lighting& l);
    SkyMood mood(double seconds, double time, float cycle) const;
    static void addLamps(render::LightSystem& to, const std::vector<Glow>& glows, const std::vector<LampPlace>& places, float time, float night, const SkyMood& mood, bool ofMap);
    void consumeEvents(const GameScene& s, double time, const std::vector<uint8_t>* vision, const MapGrid& grid, const GameView& view);
    void addContactShadows(render::Renderer3D& r, const GameScene& s, const MapGrid& grid, const GameView& view);

    const Rules* rules_ = nullptr;
    std::vector<TypeLights> types_;
    std::vector<Glow> typeGlows_;        // of all types, one after another
    GameFlashLights active_;
    uint32_t lastTick_ = UINT32_MAX;
    SkyRules rulesOfSky_;
    SkyNow now_;
    SkyPreview preview_;
    SkyLight base_{};                    // the light before the first change
    std::string preset_;
    std::shared_ptr<const World> mapLights_;
    // of one picture, kept for their memory
    std::vector<LampPlace> places_;
    std::vector<Glow> mapGlows_;

    // GameView::lights() exposes a stable object. Exchange its state in
    // place so a failed prepared frame neither reallocates nor rebinds it.
    friend void swap(GameLights& a, GameLights& b) noexcept {
        const auto exchange = []<class T>(T& lhs, T& rhs) noexcept {
            static_assert(std::is_nothrow_swappable_v<T>);
            using std::swap;
            swap(lhs, rhs);
        };
        exchange(a.rules_, b.rules_);
        exchange(a.types_, b.types_);
        exchange(a.typeGlows_, b.typeGlows_);
        exchange(a.active_, b.active_);
        exchange(a.lastTick_, b.lastTick_);
        exchange(a.rulesOfSky_, b.rulesOfSky_);
        exchange(a.now_, b.now_);
        exchange(a.preview_, b.preview_);
        exchange(a.base_, b.base_);
        exchange(a.preset_, b.preset_);
        exchange(a.mapLights_, b.mapLights_);
    }
};

} // namespace nemi::game
