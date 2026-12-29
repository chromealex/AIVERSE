#pragma once
// The particles of engine/fx/ParticleSystem.h over fx_step.fdg, fx_spawn.fdg, fx_world.fdg and particle_program.fdg: their memory and what is
// done with it. The rows below are read and written in place by Fledge; fx_world.fdg has the same.
#include "engine/render/Math3D.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::fx {
struct EffectDef;
}

namespace nemi::fledge {

// ---- programs of particles

enum class ParticleStage { Spawn, Update, Death, Collision, Trigger };
constexpr size_t kProgramFields = 33;                                  // the numbers that a program can reach, in the order of struct Particle
std::string particleProgramFault(const std::string& json);             // empty: it is good
std::vector<float> particleProgram(const std::string& json);           // as steps to run
std::string particleProgramCardFault(const std::string& json, bool birthRandom);   // empty: a graphics card can run it
bool isProgramField(std::string_view name);
// False if a number left its limits; the field keeps what it had then.
bool runParticleProgram(const std::vector<float>& program, ParticleStage stage, std::array<float, kProgramFields>& fields);

// ---- particles

struct Particle {
    float age, lifeShare, step, uidNumber;   // the last three: only for programs
    render::float3 pos, vel;
    float size, rot;
    render::float4 tint;
    std::array<float, 8> customAttributes;   // of its own program
    std::array<float, 8> programParams;      // what the play had when it was born
    float birthNumber, invLife, spin, scale;
    render::float3 addVel;                   // "velocity" in world space
    float aspect;
    render::float3 vtot;                     // velocity for drawing: with what moved it in the last step alone
    render::float3 dir0;                     // direction at birth
    float depthK;                            // size z / size x (meshes)
    float rotX, rotY;                        // radians (meshes)
    float grav, nsize;                       // gravity scale, factor of the noise for the size
};
struct ParticleWords {
    uint32_t uid, owner;                     // owner: handle of the play
    int32_t effect, emitter, batch;
    int32_t trail;                           // -1: none
    int32_t frame0, depth, mesh, row;
    int32_t flags;                           // 1 flip U, 2 flip V, 4 inside a trigger, 8 inside known, 16 along its direction, 32 mirrored rotation
};
struct ParticlePlay {
    render::float3 pos{}, prev{}, dir{0, 1, 0};
    render::float3 bt{0, 0, 1}, bb{1, 0, 0};             // with dir: the axes of the effect in the world
    float scale = 1;
    render::float4 tint{1, 1, 1, 1};
    std::array<float, 8> programParams{};
    float time = 0;
    render::float3 delta{}, vel{};                       // moved in the last step; its velocity
    float sizeMul = 1, rotAdd = 0, lifeMul = 1, timeScale = 1;
    render::float3 toWorld(render::float3 v) const { return bt * v.x + dir * v.y + bb * v.z; }
};
struct ParticlePlayCounts { std::array<float, 16> accum{}, delay{}, arcPhase{}, alive{}; };   // of each emitter
struct ParticlePlayWords {
    int32_t gen = 1, effect = -1, live = 0, depth = 0, burstsDone = 0;
    bool used = false, stopped = false, finishing = false;
    bool emitting = true;                                // false: done; the slot lives on while it has particles
};
constexpr int kTrailPoints = 9;
struct ParticleTrail {
    std::array<render::float3, kTrailPoints> p;
    std::array<float, kTrailPoints> t;
    float head, count, time;
};
struct TrailWithoutParticle { float scale, headSize; render::float4 base; };
struct TrailWithoutParticleWords { int32_t trail, effect, emitter; };
// An effect that a sub-emitter starts.
struct ParticleStart { render::float3 pos; float scale; render::float4 tint; float sizeMul, rotAdd, lifeMul, seconds; };
struct ParticleStartWords { int32_t effect, emitter, sub, depth; };

render::float3 upright(render::float3 up, render::float3 v);   // v with y as up, turned so that y becomes `up`: the ground of a planet

struct ParticleMesh {
    std::vector<render::float3> normals;   // given, or filled in
    std::vector<float> areas;              // of the triangles, each with all before it
    float radius = 0;
};
ParticleMesh particleMesh(const std::vector<render::float3>& places, const std::vector<render::float3>& normals, const std::vector<uint32_t>& corners);

// How the particles of an emitter look, for drawing.
struct ParticlePicture { float u0 = 0, v0 = 0, u1 = 1, v1 = 1; int batch = 0; };
struct ParticleLook {
    ParticlePicture picture, trail;
    std::vector<ParticlePicture> sprites;                  // of a flipbook that is a list
    std::array<float, 4> frame{};                          // size of a frame of the sheet, half a pixel
    std::array<int32_t, 4> inputs{0, 1, 2, 3};             // what the graph of its shader gets
    std::vector<int32_t> meshes;                           // numbers among ParticleMeshes
};

// The shapes of particles, one after another: corners of place, normal and picture, triangles, and for each mesh its first triangle corner and
// how many it has.
struct ParticleMeshes {
    struct Corner { render::float3 pos, nrm; render::float2 uv; };
    std::vector<Corner> points;
    std::vector<int32_t> corners, parts;
    std::vector<float> radii;
    void add(const std::vector<render::float3>& places, const std::vector<render::float3>& normals, const std::vector<render::float2>& picture,
             const std::vector<uint32_t>& corners, float radius);
};

// Corners as the shaders of particles get them, and those that are drawn at once.
struct ParticleCorner { render::float3 pos; float uv[2]; uint32_t rgba; render::float4 graphData; };
struct ParticleRun { int32_t batch, first, count, mesh; };
struct ParticleView {                                      // the places of fx_draw.fdg, `view`
    render::mat4 viewProj;
    render::float3 eye, right, up, cameraSpeed, light;
    float scale, aspect, mostSize;                         // of a unit in the picture; the largest part of the picture
};
struct ParticleLive { float size = 1; std::array<float, 4> tint{1, 1, 1, 1}; };   // of each effect, while an editor changes it
struct ParticleDrawing {
    std::vector<ParticleRun> runs;
    std::vector<ParticleCorner> corners;                   // only the first `used` have something
    size_t used = 0;
    int records = 0, trailParts = 0, meshCorners = 0;
    float filled = 0;                                      // of the picture, 1: once all over
};
struct ParticleLight { render::float3 pos, color; float radius, intensity; uint32_t uid; };
struct ParticleNow { float size; render::float4 color; };

struct ParticleForm {
    const std::vector<render::float3>* places = nullptr;   // the mesh from which particles start
    const std::vector<render::float3>* normals = nullptr;
    const std::vector<uint32_t>* corners = nullptr;
    const std::vector<float>* areas = nullptr;
    std::string program;                                   // JSON
    ParticleLook look;
    float meshRadius = 0;                                  // of the largest mesh that its particles have
};

class Particles {
public:
    // What a particle hit on its way: normal, part of the way, depth.
    struct Contact { render::float3 normal; float fraction, penetration; };
    std::function<float(float, float)> ground;
    std::function<render::float3(render::float3)> up;
    std::function<float(render::float3)> altitude;
    std::function<bool(render::float3 from, render::float3 to, float radius, Contact&)> scene;

    // Takes over an effect (or changes it). `forms`: one for each emitter.
    void define(int effect, const fx::EffectDef& def, const std::vector<ParticleForm>& forms);
    void forget();                          // all effects
    bool endless(int effect) const;
    float emitEnd(int effect) const;
    float reach(int effect) const;          // how far its particles come

    void reserve(int most);                 // room for so many, and the limit
    void setQuality(int quality) { s_.quality = quality; }

    int size() const { return s_.particles; }
    Particle& particle(int i) { return p_[size_t(i)]; }
    const Particle& particle(int i) const { return p_[size_t(i)]; }
    const ParticleWords& words(int i) const { return q_[size_t(i)]; }
    int trails() const { return s_.orphans; }   // without their particles
    int plays() const { return s_.slots; }
    const ParticlePlay& play(int slot) const { return plays_[size_t(slot)]; }
    const ParticlePlayWords& playWords(int slot) const { return playWords_[size_t(slot)]; }
    ParticlePlay& play(int slot) { return plays_[size_t(slot)]; }
    ParticlePlayWords& playWords(int slot) { return playWords_[size_t(slot)]; }
    ParticlePlayCounts& playCounts(int slot) { return playCounts_[size_t(slot)]; }
    int find(uint32_t handle) const;        // the slot of a play, or -1
    int newPlay();                          // its slot, or -1 without room
    uint32_t handle(int slot) const { return uint32_t(playWords_[size_t(slot)].gen) << 16 | uint32_t(slot + 1); }
    void add(const Particle& p, ParticleWords w);   // gets a uid

    void update(float dt, float share);
    void warm(int slot, float seconds, float dt, float share);
    void endPlay(uint32_t handle);
    void endEffect(int effect);
    void endDownTo(int most);
    void callManual(uint32_t handle);
    void clear();
    void seed(uint32_t seed);
    std::vector<std::pair<ParticleStart, ParticleStartWords>> takeStarts();
    void draw(const ParticleView& view, bool farFirst, const std::vector<ParticleLive>& live, const ParticleMeshes& meshes, ParticleDrawing& out);
    std::vector<ParticleLight> lights(int most) const;
    std::vector<ParticleNow> looks() const;   // size and colour of each particle
    int takeDropped() { return std::exchange(s_.dropped, 0); }
    int takeHits() { return std::exchange(s_.hits, 0); }
    float chance();                         // the next random number, 0..1

    render::float3 wind{0, 0, 0};
    float clock = 0;

private:
    struct State {                          // the places of fx_world.fdg, S_*
        uint32_t random = 0x9E3779B9u, lastUid = 0;
        int32_t particles = 0, trails = 0, freeTrails = 0, slots = 0, freeSlots = 0, orphans = 0, waiting = 0, dropped = 0, most = 0, quality = 2, curved = 0,
                trailRoom = 0, orphanRoom = 0, hits = 0;
    };
    template <class F> void asking(F&& call);
    void run(int task, int id, float a = 0, float b = 0, float c = 0);
    bool answer(int question);
    void drop(int effect);
    void place();

    // Memory that is only touched where it is used.
    struct Freed { void operator()(void* rows) const { std::free(rows); } };
    template <class T> using Rows = std::unique_ptr<T[], Freed>;
    State s_;
    int room_ = 0;
    Rows<Particle> p_;
    Rows<ParticleWords> q_;
    Rows<ParticleTrail> trails_;
    Rows<int32_t> freeTrails_;
    Rows<TrailWithoutParticle> orphans_;
    Rows<TrailWithoutParticleWords> orphanWords_;
    std::vector<ParticlePlay> plays_;
    std::vector<ParticlePlayCounts> playCounts_;
    std::vector<ParticlePlayWords> playWords_;
    std::vector<int32_t> freePlays_;
    std::vector<ParticleStart> starts_;
    std::vector<ParticleStartWords> startWords_;
    std::vector<float> table_;              // the effects as numbers (fx_table.fdg)
    struct Place { int32_t table = -1, emitter = 0, emitters = 0, numbers = 0; };
    std::vector<Place> effects_;            // where each stands and how much it has
    std::vector<int32_t> places_;           // the first three numbers of each, for Fledge
    std::vector<std::byte> emitters_;       // rows of fx_table.fdg, Emitter
    std::array<float, 128> stack_{};
    std::array<float, 8> asked_{};
};

} // namespace nemi::fledge
