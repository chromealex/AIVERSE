#pragma once
// LIQUA volumetric liquids: CPU reference of the Position Based Fluids solver (Macklin and Mueller 2013).
//
// The solver works in kernel units: every length is divided by the kernel radius h, so h == 1 inside the solver
// and particle positions, distances and kernel values stay near 1. That keeps the deterministic mode (Real = Fixed,
// Q47.16) accurate without special scaling. Positions are stored relative to the container's low corner, so
// they are never negative.
//
// Determinism: every per-particle value is a sum over neighbours of terms that depend only on the pair. In the
// deterministic mode the sum is integer addition, so its order does not matter, and the GPU twin
// (engine/fluid/GpuLiqua.h) returns the same bits. Neighbour lists come from SPATIUM's fixed-radius neighbour grid
// (engine/spatial/GpuNeighborGrid.h): the CPU reference here and the GPU twin use the same lists, including the
// same truncation at maxNeighbors. In the float mode the twin is checked by a stated tolerance.
//
// The rules are in engine/fledge/liquid.fdg; this file has the memory of the liquid and calls them.
//
// The template parameter is the scalar (Fixed or FloatReal); simulation code uses LiquaSolver = BasicLiquaSolver<Real>.
#include "engine/core/Fixed.h"
#include "engine/fledge/Liquid.h"
#include "engine/spatial/GpuNeighborGrid.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <vector>

namespace nemi::fluid {

// Quantisation of kernel-unit positions to the integer points of the neighbour grid.
inline constexpr int32_t kLiquaGridScale = 4096;          // integer units per kernel radius
inline constexpr int32_t kLiquaGridRadius = kLiquaGridScale + 16; // query radius: a superset of r < 1
inline constexpr uint32_t kLiquaMaxNeighborsLimit = 128;

// A liquid's behaviour. Viscosity (XSPH smoothing) follows temperature between hotTemp (viscosity) and coldTemp
// (viscosityCold) when hotTemp > coldTemp; solidifying materials freeze in place below solidTemp (lava crust).
// cohesion lets the density constraint pull particles together down to -cohesion (surface tension, sticky mud).
// yieldSpeed stops particles slower than it (mud and wet sand stop flowing on gentle slopes).
inline constexpr uint32_t kLiquaMaxMaterials = 8;
template <class S>
struct BasicLiquaMaterial {
    S viscosity = S::fromRatio(1, 50);    // XSPH c when hot (or always)
    S viscosityCold{};                    // XSPH c at coldTemp and below
    S hotTemp{};                          // degrees C
    S coldTemp{};
    S cohesion{};                         // lower bound of the density constraint, 0..0.5
    S coolRate{};                         // 1/s, Newton cooling toward the ambient temperature
    S diffusion{};                        // heat exchange with neighbours, 0..1 per substep
    S solidTemp{};                        // freezes below this when solidifies
    S yieldSpeed{};                       // kernel units/s
    bool solidifies = false;
};

enum class LiquaPreset : uint32_t { Water, Oil, Honey, Mud, Lava };
template <class S>
inline BasicLiquaMaterial<S> liquaPreset(LiquaPreset preset) {
    BasicLiquaMaterial<S> m;
    switch (preset) {
    case LiquaPreset::Water: break;
    case LiquaPreset::Oil: m.viscosity = S::fromRatio(1, 10); break;
    case LiquaPreset::Honey: m.viscosity = S::fromRatio(45, 100); m.cohesion = S::fromRatio(5, 100); break;
    case LiquaPreset::Mud:
        m.viscosity = S::fromRatio(35, 100); m.cohesion = S::fromRatio(8, 100); m.yieldSpeed = S::fromInt(1); break;
    case LiquaPreset::Lava:
        m.viscosity = S::fromRatio(25, 100); m.viscosityCold = S::fromRatio(9, 10);
        m.hotTemp = S::fromInt(1150); m.coldTemp = S::fromInt(700); m.solidTemp = S::fromInt(700);
        m.coolRate = S::fromRatio(15, 100); m.diffusion = S::fromRatio(2, 10); m.solidifies = true; break;
    }
    return m;
}

template <class S>
struct BasicLiquaParams {
    S h = S::fromRatio(1, 10);                // kernel radius, metres
    S spacing = S::fromRatio(1, 2);           // rest spacing between particles, kernel units
    S dt = S::fromRatio(1, 120);              // substep, seconds
    BasicVec3<S> gravity{S{}, S::fromRatio(-981, 100), S{}}; // m/s^2
    BasicVec3<S> boxLo{S{}, S{}, S{}};        // container, metres
    BasicVec3<S> boxHi{S::fromInt(1), S::fromInt(1), S::fromInt(1)};
    int iterations = 3;                       // density constraint iterations per substep
    S relaxation = S::fromRatio(1, 100);      // epsilon of the lambda denominator (constraint softness)
    S tensileK = S::fromRatio(1, 1000);       // artificial pressure k (anti-clumping)
    S tensileDq = S::fromRatio(1, 5);         // artificial pressure reference distance, kernel units
    S particleRadius = S::fromRatio(1, 4);    // distance kept from the container walls, kernel units
    uint32_t maxNeighbors = 64;
    S density = S::fromInt(1000);             // liquid rest density, kg/m^3 (particle mass and body forces)
    S ambientTemp = S::fromInt(20);           // degrees C, target of material cooling
    std::array<BasicLiquaMaterial<S>, kLiquaMaxMaterials> materials{}; // index 0 is the default (water)
    // Open volume ("bounds": "open"): no container walls. The box only anchors the coordinates (origin boxLo) and
    // where fills and emitters start; the liquid is held by the SDF (terrain), bodies and its own pressure, and the
    // neighbour grid is hashed, so the area it covers is unbounded. Particles that leave limitLo..limitHi (world
    // metres; e.g. the map's extents) are removed (removeOutsideLimit, once per tick in liquaRun).
    bool open = false;
    BasicVec3<S> limitLo{S::fromInt(-100000), S::fromInt(-100000), S::fromInt(-100000)};
    BasicVec3<S> limitHi{S::fromInt(100000), S::fromInt(100000), S::fromInt(100000)};
    // Particle zone (open volumes only; LiquaZone.h moves it every tick): a vertical cylinder around (zoneX, zoneZ)
    // of zoneRadius metres, from zoneBottom up to zoneTop (world y, the water surface). Its side below zoneTop and
    // its floor act as liquid at rest outside the zone (the same boundary density as a wall), so the particles
    // inside behave like part of a larger body of water, and above zoneTop splashes may leave it.
    bool zone = false;
    S zoneX{}, zoneZ{}, zoneRadius = S::fromInt(4), zoneTop{}, zoneBottom = S::fromInt(-1);
};

// Parameters / SDF in another scalar (e.g. a view-only float copy of a deterministic volume). Exact when S == T.
template <class T, class S>
inline T liquaScalarCast(S v) {
    if constexpr (std::is_same_v<T, S>) return v;
    else return T::fromDouble(v.toDouble());
}
template <class T, class S>
inline BasicVec3<T> liquaVecCast(const BasicVec3<S>& v) {
    return {liquaScalarCast<T>(v.x), liquaScalarCast<T>(v.y), liquaScalarCast<T>(v.z)};
}
template <class T, class S>
inline BasicLiquaParams<T> liquaParamsCast(const BasicLiquaParams<S>& p) {
    auto c = [](S v) { return liquaScalarCast<T>(v); };
    BasicLiquaParams<T> o;
    o.h = c(p.h); o.spacing = c(p.spacing); o.dt = c(p.dt); o.gravity = liquaVecCast<T>(p.gravity);
    o.boxLo = liquaVecCast<T>(p.boxLo); o.boxHi = liquaVecCast<T>(p.boxHi); o.iterations = p.iterations;
    o.relaxation = c(p.relaxation); o.tensileK = c(p.tensileK); o.tensileDq = c(p.tensileDq);
    o.particleRadius = c(p.particleRadius); o.maxNeighbors = p.maxNeighbors; o.density = c(p.density);
    o.ambientTemp = c(p.ambientTemp);
    for (size_t i = 0; i < p.materials.size(); ++i) {
        const auto& m = p.materials[i];
        auto& n = o.materials[i];
        n.viscosity = c(m.viscosity); n.viscosityCold = c(m.viscosityCold); n.hotTemp = c(m.hotTemp);
        n.coldTemp = c(m.coldTemp); n.cohesion = c(m.cohesion); n.coolRate = c(m.coolRate); n.diffusion = c(m.diffusion);
        n.solidTemp = c(m.solidTemp); n.yieldSpeed = c(m.yieldSpeed); n.solidifies = m.solidifies;
    }
    o.open = p.open; o.limitLo = liquaVecCast<T>(p.limitLo); o.limitHi = liquaVecCast<T>(p.limitHi);
    o.zone = p.zone; o.zoneX = c(p.zoneX); o.zoneZ = c(p.zoneZ); o.zoneRadius = c(p.zoneRadius);
    o.zoneTop = c(p.zoneTop); o.zoneBottom = c(p.zoneBottom);
    return o;
}

// The numbers of the parameters as liquid.fdg reads them.
template <class S>
inline fledge::LiquidSetup<S> liquaSetup(const BasicLiquaParams<S>& p) {
    fledge::LiquidSetup<S> o{{p.h, p.spacing, p.dt, p.gravity.x, p.gravity.y, p.gravity.z, p.boxLo.x, p.boxLo.y, p.boxLo.z, p.boxHi.x, p.boxHi.y, p.boxHi.z,
                              p.relaxation, p.tensileK, p.tensileDq, p.particleRadius, p.density, p.ambientTemp,
                              p.limitLo.x, p.limitLo.y, p.limitLo.z, p.limitHi.x, p.limitHi.y, p.limitHi.z, p.zoneX, p.zoneZ, p.zoneRadius, p.zoneTop, p.zoneBottom},
                             {p.iterations, int32_t(std::min(p.maxNeighbors, 1u << 30)), p.open, p.zone}};
    size_t at = 29;
    for (size_t i = 0; i < p.materials.size(); ++i) {
        const auto& m = p.materials[i];
        for (S v : {m.viscosity, m.viscosityCold, m.hotTemp, m.coldTemp, m.cohesion, m.coolRate, m.diffusion, m.solidTemp, m.yieldSpeed}) o.setup[at++] = v;
        o.counts[4 + i] = m.solidifies;
    }
    return o;
}

// Validation of user parameters; the solver refuses to run with invalid ones.
template <class S>
inline bool validLiquaParams(const BasicLiquaParams<S>& p) { return fledge::liquidPossible(liquaSetup(p)); }

// Density that a solid wall adds to a particle at distance k / kLiquaBoundarySamples (kernel units) from it. Used for the container
// walls and for SDF geometry, so liquid rests against them at rest density instead of compressing.
inline constexpr int kLiquaBoundarySamples = 16;

// Static solid geometry as a signed distance grid in world units (negative inside the solid). Values are sampled
// at origin + cell * (x, y, z), x fastest. Build it from a baked SDF volume (engine/spatial/MeshSdf.h SdfVolume) or
// from analytic shapes; in the deterministic mode keep the baked values as data so every machine loads the same.
template <class S>
struct BasicLiquaSdf {
    std::array<uint32_t, 3> dims{};   // samples per axis, each >= 2
    BasicVec3<S> origin{};            // metres
    S cell{};                         // metres between samples
    std::vector<S> values;            // metres, dims[0]*dims[1]*dims[2]
    bool valid() const {
        return dims[0] >= 2 && dims[1] >= 2 && dims[2] >= 2 && cell > S{} &&
               uint64_t(dims[0]) * dims[1] * dims[2] == values.size() && values.size() <= (uint64_t(1) << 26);
    }
};

// A solid body the liquid collides with: a sphere or an oriented box, posed in world units at the end of the
// substep by its owner (Box3D, a kinematic animation or an own integrator). The liquid pushes back: after each
// substep bodyImpulse / bodyAngularImpulse give what the liquid did to it, which yields buoyancy and drag.
inline constexpr uint32_t kLiquaMaxBodies = 16;
enum class LiquaShape : uint32_t { Sphere = 0, Box = 1 };
template <class S>
struct BasicLiquaBody {
    LiquaShape shape = LiquaShape::Sphere;
    BasicVec3<S> center{};          // metres
    BasicVec3<S> halfExtents{};     // box half extents; sphere radius in x (metres)
    std::array<BasicVec3<S>, 3> axes{{{S::fromInt(1), S{}, S{}}, {S{}, S::fromInt(1), S{}}, {S{}, S{}, S::fromInt(1)}}};
                                    // world directions of the body's local x, y, z (orthonormal)
};

// A nozzle: emits a disc of particles on the rest lattice each time the stream has travelled one spacing, so a jet
// or fountain comes out as a continuous column. State (travel) lives in the emitter; the owner keeps it in ECS.
template <class S>
struct BasicLiquaEmitter {
    BasicVec3<S> position{};        // metres, centre of the nozzle
    BasicVec3<S> velocity{};        // m/s, also the direction of the stream (must not be zero)
    S radius = S::fromRatio(5, 100);// metres
    uint32_t material = 0;
    S temperature = S::fromInt(20);
    bool enabled = true;
    S travel{};                     // metres travelled since the last layer (state)
};

// Derived constants shared by the CPU reference and the GPU twin (uploaded once).
template <class S>
struct BasicLiquaConstants {
    S invD0;            // 1 / rest density
    S kg;               // spiky gradient scale (64/7)
    S invWdq;           // 1 / poly6(tensileDq^2)
    S invDt;            // 1 / dt
    BasicVec3<S> gravityDt; // gravity * dt in kernel units per second
    BasicVec3<S> lo, hi;    // clamp box in kernel units
    BasicVec3<S> size;      // container size in kernel units (walls at 0 and size)
    std::array<S, kLiquaBoundarySamples + 1> boundary{}; // wall density by distance
    S zoneX{}, zoneZ{}, zoneR{}, zoneTop{}, zoneBottom{}; // particle zone in kernel units; zoneR 0 = no zone
    std::array<uint32_t, 3> gridDims{}; // neighbour grid cells per axis
    std::span<const S, fledge::kLiquidNumbers> numbers() const { return std::span<const S, fledge::kLiquidNumbers>(&invD0, fledge::kLiquidNumbers); }
};

// Zone constants (kernel units relative to boxLo); also refreshed alone when the zone moves (setZone).
template <class S>
inline void liquaZoneConstants(const BasicLiquaParams<S>& p, BasicLiquaConstants<S>& c) {
    const auto z = fledge::liquidZone(liquaSetup(p));
    c.zoneX = z[0]; c.zoneZ = z[1]; c.zoneR = z[2]; c.zoneTop = z[3]; c.zoneBottom = z[4];
}

template <class S>
inline BasicLiquaConstants<S> liquaConstants(const BasicLiquaParams<S>& p) {
    static_assert(offsetof(BasicLiquaConstants<S>, gridDims) == fledge::kLiquidNumbers * sizeof(S));
    BasicLiquaConstants<S> c{};
    const auto numbers = fledge::liquidNumbers(liquaSetup(p), c.gridDims);
    std::copy(numbers.begin(), numbers.end(), &c.invD0);
    return c;
}

template <class S>
class BasicLiquaSolver {
public:
    using V3 = BasicVec3<S>;
    using Affine = std::array<S,9>; // APIC velocity gradient, row-major
    bool apic() const { return apic_; }
    void setApic(bool on) {
        if (on == apic_) return;
        apic_ = on;
        affine_.assign(on ? x_.size() : 0, {});
    }
    const auto& affine() const { return affine_; }
    Affine& affineAt(size_t i) { return affine_[i]; }

    bool configure(const BasicLiquaParams<S>& p) {
        if (!validLiquaParams(p)) return false;
        params_ = p;
        c_ = liquaConstants(p);
        const uint64_t cells = uint64_t(c_.gridDims[0]) * c_.gridDims[1] * c_.gridDims[2];
        if (!p.open && cells > spatial::kGpuNeighborMaxCells) return false;
        configured_ = true;
        return true;
    }
    bool configured() const { return configured_; }
    const BasicLiquaParams<S>& params() const { return params_; }
    const BasicLiquaConstants<S>& constants() const { return c_; }
    // Moves the particle zone of an open volume (world metres); false when the volume is not open or the zone is
    // invalid. Only the zone constants change, so a move costs nothing.
    bool setZone(bool on, S x, S z, S radius, S top, S bottom) {
        if (!configured_ || !params_.open) return false;
        BasicLiquaParams<S> p = params_;
        p.zone = on; p.zoneX = x; p.zoneZ = z; p.zoneRadius = radius; p.zoneTop = top; p.zoneBottom = bottom;
        if (!validLiquaParams(p)) return false;
        params_ = p;
        liquaZoneConstants(params_, c_);
        return true;
    }

    // Adds a particle at a world position (metres) with a world velocity (m/s). Positions outside the container
    // are clamped into it. Returns false when the solver is not configured or the grid limit is reached.
    bool addParticle(V3 worldPos, V3 worldVel = {}, uint32_t material = 0) {
        return addParticle(worldPos, worldVel, material, params_.ambientTemp);
    }
    bool addParticle(V3 worldPos, V3 worldVel, uint32_t material, S temperature) {
        if (!configured_ || x_.size() >= spatial::kMaxGpuQueryEntries || material >= kLiquaMaxMaterials) return false;
        x_.push_back(fledge::placeInLiquid(liquaSetup(params_), c_.numbers(), worldPos));
        const S invH = S::fromInt(1) / params_.h;
        if (apic_) affine_.push_back({});
        v_.push_back(worldVel * invH);
        mat_.push_back(material);
        temp_.push_back(temperature);
        return true;
    }
    // Advances an emitter by one substep; returns the particles added.
    uint32_t emit(BasicLiquaEmitter<S>& e) {
        if (!configured_ || !e.enabled || e.material >= kLiquaMaxMaterials) return 0;
        uint32_t added = 0;
        for (const V3& at : fledge::emitLiquid(liquaSetup(params_), e.position, e.velocity, e.radius, e.travel))
            if (addParticle(at, e.velocity, e.material, e.temperature)) ++added;
        return added;
    }
    // Removes every particle inside a world box (a drain, or liquid handed over to NEREID); returns the count.
    uint32_t drainBox(V3 lo, V3 hi) {
        return drainIf([&](const V3& w) {
            return !(w.x < lo.x || hi.x < w.x || w.y < lo.y || hi.y < w.y || w.z < lo.z || hi.z < w.z);
        });
    }
    // Open volumes: removes the particles that left limitLo..limitHi (they fell off the world). Returns the count.
    uint32_t removeOutsideLimit() {
        if (!configured_ || !params_.open) return 0;
        const V3 lo = params_.limitLo, hi = params_.limitHi;
        return drainIf([&](const V3& w) {
            return w.x < lo.x || hi.x < w.x || w.y < lo.y || hi.y < w.y || w.z < lo.z || hi.z < w.z;
        });
    }
    // Removes every particle whose world position satisfies inside(pos); highest index first, so the order of
    // the survivors is deterministic. Returns the count.
    template <class F>
    uint32_t drainIf(F&& inside) {
        uint32_t removed = 0;
        for (size_t i = x_.size(); i-- > 0;) {
            if (!inside(worldPosition(i))) continue;
            removeParticle(i);
            ++removed;
        }
        return removed;
    }
    // Replaces all particles (kernel units, as positions()/velocities() return them), for loading saved state.
    // Positions are clamped into the container; false (and no change) for mismatched sizes or bad materials.
    bool setState(const std::vector<V3>& x, const std::vector<V3>& v, const std::vector<uint32_t>& mat,
                  const std::vector<S>& temp) {
        if (!configured_ || v.size() != x.size() || mat.size() != x.size() || temp.size() != x.size() ||
            x.size() > spatial::kMaxGpuQueryEntries) return false;
        for (uint32_t m : mat) if (m >= kLiquaMaxMaterials) return false;
        x_ = x; v_ = v; mat_ = mat; temp_ = temp;
        if (apic_) affine_.assign(x_.size(),{});
        fledge::keepInLiquid(c_.numbers(), std::span(x_));   // not the zone: saved particles may sit just past a moved zone
        return true;
    }
    // Takes one substep computed elsewhere (the GPU twin, GpuLiquaSolver::step on this state and bodies): new
    // positions, velocities and temperatures plus the per-body push and moment sums (BasicLiquaSolver::bodyPush /
    // bodyTorquePush). Bit-identical to step() in the deterministic mode. Contacts of that substep are not known
    // (contacts() reads empty). False (and no change) for mismatched sizes.
    bool adoptSubstep(std::vector<V3> x, std::vector<V3> v, std::vector<S> temp, std::span<const V3> pushMoments) {
        if (!configured_ || x.size() != x_.size() || v.size() != x_.size() || temp.size() != x_.size() ||
            pushMoments.size() != bodies_.size() * 2) return false;
        x_ = std::move(x); v_ = std::move(v); temp_ = std::move(temp);
        bodyPush_.resize(bodies_.size()); bodyTorque_.resize(bodies_.size());
        for (size_t b = 0; b < bodies_.size(); ++b) { bodyPush_[b] = pushMoments[b * 2]; bodyTorque_[b] = pushMoments[b * 2 + 1]; }
        contact_.assign(x_.size(), {}); contactBody_.assign(x_.size(), 0);
        return true;
    }
    // Removes particle i (the last particle takes its index; deterministic). Returns false for a bad index.
    bool removeParticle(size_t i) {
        if (i >= x_.size()) return false;
        x_[i] = x_.back(); v_[i] = v_.back(); mat_[i] = mat_.back(); temp_[i] = temp_.back();
        if (apic_) { affine_[i] = affine_.back(); affine_.pop_back(); }
        x_.pop_back(); v_.pop_back(); mat_.pop_back(); temp_.pop_back();
        return true;
    }
    // Fills an axis-aligned world box with particles on the rest lattice. Returns the number added.
    uint32_t fillBox(V3 lo, V3 hi, uint32_t material = 0) { return fillBox(lo, hi, material, params_.ambientTemp); }
    uint32_t fillBox(V3 lo, V3 hi, uint32_t material, S temperature) {
        if (!configured_) return 0;
        uint32_t n = 0;
        for (const V3& at : fledge::fillLiquid(liquaSetup(params_), lo, hi, spatial::kMaxGpuQueryEntries - x_.size())) {
            if (!addParticle(at, {}, material, temperature)) break;
            ++n;
        }
        return n;
    }

    // Static solid geometry (world units). Liquid is kept particleRadius outside it and rests against it.
    // An empty or invalid grid removes the geometry. Returns false for an invalid grid.
    bool setSdf(const BasicLiquaSdf<S>& world) {
        sdf_ = {};
        if (!configured_) return false;
        if (world.values.empty()) return true;
        if (!world.valid()) return false;
        const S invH = S::fromInt(1) / params_.h;
        sdf_.dims = world.dims;
        sdf_.origin = (world.origin - params_.boxLo) * invH;
        sdf_.cell = world.cell * invH;
        sdf_.values.resize(world.values.size());
        for (size_t k = 0; k < world.values.size(); ++k) sdf_.values[k] = world.values[k] * invH;
        sdfInvCell_ = S::fromInt(1) / sdf_.cell;
        return true;
    }
    // Bodies for the next substeps (world units), at most kLiquaMaxBodies; replaces the previous set.
    bool setBodies(const std::vector<BasicLiquaBody<S>>& world) {
        bodies_.clear();
        if (!configured_ || world.size() > kLiquaMaxBodies) return false;
        const S invH = S::fromInt(1) / params_.h;
        for (const auto& b : world) {
            if (b.shape != LiquaShape::Sphere && b.shape != LiquaShape::Box) { bodies_.clear(); return false; }
            BasicLiquaBody<S> k = b;
            k.center = (b.center - params_.boxLo) * invH;
            k.halfExtents = b.halfExtents * invH;
            bodies_.push_back(k);
        }
        bodyPush_.assign(bodies_.size(), {});
        bodyTorque_.assign(bodies_.size(), {});
        return true;
    }
    const std::vector<BasicLiquaBody<S>>& bodies() const { return bodies_; }
    // What the liquid did to body b during the last substep: the sum of the position corrections it gave to the
    // particles (kernel units) and their moments about the body centre. bodyImpulse converts to world N*s.
    const BasicVec3<S>& bodyPush(size_t b) const { return bodyPush_[b]; }
    const BasicVec3<S>& bodyTorquePush(size_t b) const { return bodyTorque_[b]; }
    S particleMass() const { const S e = params_.spacing * params_.h; return params_.density * e * e * e; }
    // Linear impulse on body b over the last substep, world N*s: -mass * push * h / dt.
    BasicVec3<S> bodyImpulse(size_t b) const { return bodyPush_[b] * (-(particleMass() * params_.h * c_.invDt)); }
    // Angular impulse about the body centre, world N*m*s.
    BasicVec3<S> bodyAngularImpulse(size_t b) const {
        return bodyTorque_[b] * (-(particleMass() * params_.h * params_.h * c_.invDt));
    }

    // Kernel-unit SDF (relative to the container's low corner), empty when there is none.
    const BasicLiquaSdf<S>& sdf() const { return sdf_; }
    S sdfInvCell() const { return sdfInvCell_; }

    // Distance (kernel units) and outward unit normal of the SDF at a kernel-unit point; false outside the grid,
    // without geometry or where the gradient vanishes.
    bool sampleSdf(const V3& k, S& dist, V3& normal) const {
        return fledge::liquidGround(solid(), k, dist, normal);
    }

    size_t size() const { return x_.size(); }
    // Kernel-unit state (relative to the container's low corner) for tests, the GPU twin and renderers.
    const std::vector<V3>& positions() const { return x_; }
    const std::vector<V3>& velocities() const { return v_; }
    std::vector<V3>& mutablePositions() { return x_; }
    std::vector<V3>& mutableVelocities() { return v_; }
    V3 worldPosition(size_t i) const { return params_.boxLo + x_[i] * params_.h; }
    V3 worldVelocity(size_t i) const { return v_[i] * params_.h; }
    const std::vector<uint32_t>& materials() const { return mat_; }
    const std::vector<S>& temperatures() const { return temp_; }
    std::vector<S>& mutableTemperatures() { return temp_; }
    bool frozen(size_t i) const {
        const auto& m = params_.materials[mat_[i]];
        return m.solidifies && temp_[i] < m.solidTemp;
    }
    // Density ratio rho / rho0 of each particle from the last constraint pass (diagnostics).
    const std::vector<S>& densityRatio() const { return density_; }
    const std::vector<uint32_t>& neighborRows() const { return rows_; }

    // One substep: predict, neighbour lists, density constraint iterations, velocity update, XSPH viscosity.
    void step() {
        if (!configured_ || x_.empty()) return;
        const size_t n = x_.size();
        p_.resize(n); lambda_.resize(n); density_.resize(n); points_.resize(n);
        contact_.assign(n, {}); contactBody_.assign(n, 0);
        pairW_.resize(n * params_.maxNeighbors); pairG_.resize(n * params_.maxNeighbors);
        shapes_.clear(); bodyNumbers_.clear();
        for (const auto& b : bodies_) {
            shapes_.push_back(uint32_t(b.shape));
            bodyNumbers_.insert(bodyNumbers_.end(), {b.center, b.halfExtents, b.axes[0], b.axes[1], b.axes[2]});
        }
        fledge::LiquidStep<S> s{.setup = liquaSetup(params_), .numbers = c_.numbers(), .place = x_, .speed = v_, .material = mat_, .heat = temp_, .next = p_, .rows = {},
                                .solid = solid(), .shapes = shapes_, .bodies = bodyNumbers_, .push = contact_, .pushed = contactBody_, .pressure = lambda_, .ratio = density_,
                                .pairs = pairW_, .slopes = pairG_};
        fledge::predictLiquid(s, std::span(points_));
        spatial::gpuNeighborReferenceInto(points_, neighborParams(), rows_, neighborScratch_);
        s.rows = rows_;
        std::vector<V3> push(bodies_.size() * 2);
        fledge::solveLiquid(s, std::span(push));
        for (size_t b = 0; b < bodies_.size(); ++b) { bodyPush_[b] = push[b * 2]; bodyTorque_[b] = push[b * 2 + 1]; }
    }
    // Per-particle body contact of the last substep: summed push (kernel units) and body index + 1 (0: none).
    const std::vector<V3>& contacts() const { return contact_; }
    const std::vector<uint32_t>& contactBodies() const { return contactBody_; }

    // Value bits of the whole state (positions and velocities), for replays and checksums.
    uint64_t hash() const {
        uint64_t h = 1469598103934665603ull;
        auto mix = [&](uint64_t v) { for (int b = 0; b < 8; ++b) { h ^= (v >> (b * 8)) & 0xffu; h *= 1099511628211ull; } };
        mix(x_.size());
        for (size_t i = 0; i < x_.size(); ++i) {
            mix(x_[i].x.bits()); mix(x_[i].y.bits()); mix(x_[i].z.bits());
            mix(v_[i].x.bits()); mix(v_[i].y.bits()); mix(v_[i].z.bits());
            mix(temp_[i].bits()); mix(mat_[i]);
            if (apic_) for (S c : affine_[i]) mix(c.bits());
        }
        return h;
    }

    // Neighbour grid parameters for the current particle count (shared with the GPU twin).
    spatial::GpuNeighborParams neighborParams() const { return neighborParamsFor(x_.size()); }
    // The same for `count` particles (GPU buffers reserved ahead of emitters). Open volumes use the hashed grid:
    // a table of at least twice the count (power of two, >= 1024); the lists do not depend on the table size.
    spatial::GpuNeighborParams neighborParamsFor(size_t count) const {
        spatial::GpuNeighborParams g{};
        if (params_.open) {
            uint32_t table = 1024;
            while (table < spatial::kGpuNeighborMaxCells / 2 && table < count * 2) table *= 2;
            g.origin = {0, 0, 0, 1};
            g.dims = {table, 1, 1, table};
            g.info = {uint32_t(count), uint32_t(kLiquaGridRadius), uint32_t(kLiquaGridRadius), params_.maxNeighbors};
            return g;
        }
        g.origin = {0, 0, 0, 0};
        g.dims = {c_.gridDims[0], c_.gridDims[1], c_.gridDims[2], c_.gridDims[0] * c_.gridDims[1] * c_.gridDims[2]};
        g.info = {uint32_t(count), uint32_t(kLiquaGridRadius), uint32_t(kLiquaGridRadius), params_.maxNeighbors};
        return g;
    }
    // Where the particles went in the last step, and their pressures, for tests of the GPU twin.
    const std::vector<V3>& predicted() const { return p_; }
    const std::vector<S>& lambdas() const { return lambda_; }

private:
    fledge::LiquidSolid<S> solid() const { return {sdf_.dims, {sdf_.origin.x, sdf_.origin.y, sdf_.origin.z, sdfInvCell_}, sdf_.values}; }

    BasicLiquaParams<S> params_{};
    BasicLiquaConstants<S> c_{};
    bool configured_ = false;
    bool apic_ = false;
    std::vector<Affine> affine_;
    std::vector<V3> x_, v_, p_, bodyNumbers_;
    BasicLiquaSdf<S> sdf_{};
    S sdfInvCell_{};
    std::vector<BasicLiquaBody<S>> bodies_;
    std::vector<V3> contact_, bodyPush_, bodyTorque_;
    std::vector<uint32_t> contactBody_, shapes_;
    std::vector<S> lambda_, density_, temp_;
    std::vector<S> pairW_, pairG_;   // per neighbour slot: poly6 and spiky/r of the current pass positions
    std::vector<uint32_t> mat_;
    std::vector<std::array<int32_t, 4>> points_;
    spatial::GpuNeighborScratch neighborScratch_;
    std::vector<uint32_t> rows_;
};

using LiquaParams = BasicLiquaParams<Real>;
using LiquaSolver = BasicLiquaSolver<Real>;

} // namespace nemi::fluid
