// PHYSIS Stage 9: fixed-point gravity-field policy. No physics solver dependency.
// Gravity is acceleration in m/s^2, X/Z horizontal and Y up.
#pragma once
#include "PhysisWind.h"
#include <cstdint>

namespace nemi::physis {

struct GravitySettings {
    // Standard earth baseline, independent of the optional Box3D default.
    Vec3 baseline{Real{}, Real::fromRatio(-981, 100), Real{}};
    Real maxAcceleration = Real::fromInt(200);
};

enum class GravityMode : std::uint8_t { Uniform = 0, Attract = 1, Repel = 2 };

struct GravityField {
    GravityMode mode = GravityMode::Uniform;
    Vec3 center{};
    Real radiusMeters{}; // zero => global for Uniform only
    Vec3 acceleration{};   // Uniform: m/s^2; radial modes use radialMagnitude
    Real radialMagnitude = Real::fromInt(10); // m/s^2
    std::int32_t priority = 0;
    bool overrideBaseline = false;  // e.g. moon/planet local field
    bool enabled = true;
};

// Gravity fields as the lists of numbers that winds.fdg reads.
struct GravityRows {
    std::vector<Real> fields;
    std::vector<std::int32_t> words;
    std::vector<std::uint64_t> ids;
    GravitySettings settings{};

    void add(Entity entity, const GravityField& f) {
        if (!f.enabled) return;
        fields.insert(fields.end(), {f.center.x, f.center.y, f.center.z, f.radiusMeters, f.acceleration.x, f.acceleration.y, f.acceleration.z, f.radialMagnitude});
        words.insert(words.end(), {std::int32_t(f.mode), f.priority, f.overrideBaseline ? 1 : 0});
        ids.push_back(entity.packed());
    }
    fledge::GravityFields<Real> view() const { return {fields, words, ids, settings.baseline, settings.maxAcceleration}; }
};

// The sphere fades linearly to zero acceleration at its boundary.
// For a global Uniform field (radius=0), no fade is applied.
inline Real gravityWeight(const GravityField& field, Vec3 position) {
    GravityRows rows;
    rows.add({}, field);
    return rows.ids.empty() ? Real{} : fledge::gravityShare(rows.view(), position);
}

// Point gravity is a bounded authored field, not a Newtonian N-body solver.
inline Vec3 gravityContribution(const GravityField& field,
                                Vec3 position, Real weight) {
    GravityField on = field;
    on.enabled = true;
    GravityRows rows;
    rows.add({}, on);
    return fledge::gravityOf(rows.view(), position, weight);
}

inline GravityRows emptyGravityRows(const World& world) {
    GravityRows rows;
    if (const auto* settings = world.resourceConst<GravitySettings>()) rows.settings = *settings;
    return rows;
}
inline GravityRows gravityRows(const World& world) {
    GravityRows rows = emptyGravityRows(world);
    world.eachExistingConst<GravityField>([&](Entity entity, const GravityField& field) { rows.add(entity, field); });
    return rows;
}
inline Vec3 gravityAt(const GravityRows& rows, Vec3 position) {
    Vec3 out{};
    fledge::gravityAt<Real>(rows.view(), std::span(&position, 1), std::span(&out, 1));
    return out;
}

// Deterministic field selection: strongest override priority wins; ties are
// broken with the smallest generation-safe Entity ID (not ECS iteration order).
// Additive fields are superimposed.
template<class FieldVisitor>
inline Vec3 gravityAtWith(const World& world, Vec3 position, FieldVisitor&& visitFields) {
    GravityRows rows = emptyGravityRows(world);
    visitFields([&](Entity entity, const GravityField& field) { rows.add(entity, field); });
    return gravityAt(rows, position);
}
inline Vec3 gravityAt(const World& world, Vec3 position) { return gravityAt(gravityRows(world), position); }

} // namespace nemi::physis
