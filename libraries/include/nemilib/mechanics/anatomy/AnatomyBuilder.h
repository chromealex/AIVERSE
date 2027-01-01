#pragma once
// anatomy-damage: Archon-style Profile Validator, Layer Factory, and Fluent Builder.
// The checks are in engine/fledge/anatomy.fdg.

#include "AnatomyTypes.h"
#include "engine/core/Random.h"
#include "engine/mechanics/PolicyCommon.h"
#include <cstdint>
#include <optional>
#include <string>
#include <utility>

namespace nemi::lib::mechanics {

class AnatomyProfileValidator final {
public:
    static bool validateLayer(const AnatomyLayerDef& layer, std::string* error = nullptr) { return anatomySound(layer, error); }
    static bool validateZone(const AnatomyZoneDef& zone, std::string* error = nullptr) { return anatomySound(zone, error); }
    static bool validate(const AnatomyProfileDef& profile, std::string* error = nullptr) { return anatomySound(profile, error); }
    static bool validateState(const AnatomyProfileDef& profile, const AnatomyBodyState& state, std::string* error = nullptr) {
        return anatomySound(profile, state, error);
    }
};

// Convenience factory for common FLESH / SoF / mechanical tissue layers.
class AnatomyLayerFactory final {
public:
    static AnatomyLayerDef makeArmor(int32_t id, int32_t integrity, int32_t cueTag = 1) noexcept {
        return anatomyUsualLayer(AnatomyUsualLayer::Armor, id, integrity, cueTag);
    }
    static AnatomyLayerDef makeSkin(int32_t id, int32_t integrity, int32_t cueTag = 2) noexcept {
        return anatomyUsualLayer(AnatomyUsualLayer::Skin, id, integrity, cueTag);
    }
    static AnatomyLayerDef makeFlesh(int32_t id, int32_t integrity, int32_t cueTag = 3) noexcept {
        return anatomyUsualLayer(AnatomyUsualLayer::Flesh, id, integrity, cueTag);
    }
    static AnatomyLayerDef makeBone(int32_t id, int32_t integrity, int32_t cueTag = 4) noexcept {
        return anatomyUsualLayer(AnatomyUsualLayer::Bone, id, integrity, cueTag);
    }
    static AnatomyLayerDef makeSingleZone(int32_t id, int32_t integrity, int32_t cueTag = 3) noexcept {
        return anatomyUsualLayer(AnatomyUsualLayer::SingleZone, id, integrity, cueTag);
    }
    static AnatomyLayerDef makeMechanical(int32_t id, int32_t integrity, int32_t cueTag = 5) noexcept {
        return anatomyUsualLayer(AnatomyUsualLayer::Mechanical, id, integrity, cueTag);
    }
};

// Fluent Builder pattern (Archon BridgeBuilder equivalent) for native C++ profile authoring.
class AnatomyProfileBuilder final {
public:
    AnatomyProfileBuilder& withId(int64_t id, uint32_t version = 1) noexcept {
        profile_.id = id;
        profile_.version = version;
        return *this;
    }

    AnatomyProfileBuilder& withFragmentBudget(uint32_t maxActive, uint32_t maxGibs = 4) noexcept {
        profile_.maxActiveFragments = maxActive;
        profile_.maxGibsPerSever = maxGibs;
        return *this;
    }

    AnatomyProfileBuilder& withWoundBudget(uint32_t maxPersistentWounds) noexcept {
        profile_.maxPersistentWounds = maxPersistentWounds;
        return *this;
    }

    AnatomyProfileBuilder& withDamageConfig(AnatomyDamageConfig config) noexcept {
        profile_.damageConfig = config;
        return *this;
    }

    AnatomyProfileBuilder& withCapabilityRules(AnatomyCapabilityRules rules) {
        profile_.rules = std::move(rules);
        return *this;
    }

    AnatomyProfileBuilder& addZone(AnatomyZoneDef zone) {
        const int64_t zoneId = zone.id;
        if (profile_.zones.contains(zoneId)) {
            hasDuplicateZoneId_ = true;
            return *this;
        }
        profile_.zones.emplace(zoneId, std::move(zone));
        return *this;
    }

    std::optional<AnatomyProfileDef> build(std::string* error = nullptr) const {
        if (hasDuplicateZoneId_) {
            if (error) *error = "duplicate zone id added to AnatomyProfileBuilder";
            return std::nullopt;
        }
        if (!AnatomyProfileValidator::validate(profile_, error)) {
            return std::nullopt;
        }
        return profile_;
    }

private:
    AnatomyProfileDef profile_;
    bool hasDuplicateZoneId_ = false;
};

// Constructs a fresh deterministic runtime state from a validated profile and seed.
inline std::optional<AnatomyBodyState> makeAnatomyBodyState(const AnatomyProfileDef& profile,
                                                            uint64_t seed = 1) {
    if (!AnatomyProfileValidator::validate(profile)) {
        return std::nullopt;
    }
    Random rng(seed, 0x9e3779b97f4a7c15ull);
    AnatomyBodyState state;
    state.profileId = profile.id;
    state.profileVersion = profile.version;
    state.nextFragmentId = 1;
    state.rngState = rng.state();
    state.rngInc = rng.inc();

    for (const auto& [zoneId, zoneDef] : profile.zones) {
        AnatomyZoneState zs;
        zs.layerIntegrity.reserve(zoneDef.layers.size());
        for (const auto& layer : zoneDef.layers) {
            zs.layerIntegrity.push_back(layer.maxIntegrity);
        }
        state.zones.emplace(zoneId, std::move(zs));
    }
    return state;
}

} // namespace nemi::lib::mechanics
