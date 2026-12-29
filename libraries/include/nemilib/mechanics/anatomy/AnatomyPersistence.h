#pragma once
// anatomy-damage: deterministic binary persistence and FNV-1a state hashing.
// Reserves save record kinds 136..143 in docs/mechanics-packages.md.

#include "AnatomyBuilder.h"
#include "engine/core/Archive.h"
#include "engine/core/Hash.h"
#include "engine/core/NativeBytes.h"
#include <cstdint>
#include <string>

namespace nemi::lib::mechanics {

inline constexpr uint32_t kAnatomySaveVersion = 1;
inline constexpr uint32_t kAnatomySaveVersionV2 = 2;
inline constexpr std::size_t kAnatomyMaxSaveBytes = 512 * 1024;

inline void io(Archive& a, AnatomyZoneState& z) {
    a(z.detached, z.gibbed, z.fractured, z.exposedLayerIndex, z.layerIntegrity,
      z.accumulatedTraumaMilli);
}

inline void io(Archive& a, AnatomyActiveFragment& f) {
    a(f.fragmentId, f.rootZoneId, f.spawnTick, f.isGib);
}

inline void io(Archive& a, AnatomyWoundRecord& w) {
    a(w.woundId, w.zoneId, w.spawnTick, w.kind, w.damageType, w.exposedKind,
      w.localPoint, w.localNormal, w.exitLocalPoint, w.hasExit,
      w.radiusMilli, w.depthMilli, w.severityMilli);
}

inline void ioV1(Archive& a, AnatomyBodyState& s) {
    a(s.profileId, s.profileVersion, s.lastTick, s.initialized, s.dead,
      s.nextFragmentId, s.rngState, s.rngInc, s.zones, s.activeFragments);
    if (!a.writing()) {
        s.nextWoundId = 1;
        s.wounds.clear();
    }
}

inline void io(Archive& a, AnatomyBodyState& s) {
    a(s.profileId, s.profileVersion, s.lastTick, s.initialized, s.dead,
      s.nextFragmentId, s.rngState, s.rngInc, s.zones, s.activeFragments,
      s.nextWoundId, s.wounds);
}

inline uint16_t stateKind(const AnatomyBodyState&) noexcept {
    return kAnatomyRecordKindBody;
}

class AnatomySerializer final {
public:
    static std::string save(const AnatomyProfileDef& profile, AnatomyBodyState state) {
        if (!AnatomyProfileValidator::validateState(profile, state)) {
            return {};
        }
        std::string bytes;
        Archive archive(&bytes);
        const bool needsV2 = profile.maxPersistentWounds > 0 ||
                             !state.wounds.empty() || state.nextWoundId > 1;
        uint32_t version = needsV2 ? kAnatomySaveVersionV2 : kAnatomySaveVersion;
        uint16_t kind = kAnatomyRecordKindBody;
        archive(version, kind);
        if (needsV2) {
            io(archive, state);
        } else {
            ioV1(archive, state);
        }
        if (!archive.ok() || bytes.size() > kAnatomyMaxSaveBytes) {
            return {};
        }
        return bytes;
    }

    static bool load(const AnatomyProfileDef& profile,
                     const std::string& bytes,
                     AnatomyBodyState& destination) {
        if (bytes.empty() || bytes.size() > kAnatomyMaxSaveBytes) {
            return false;
        }
        Archive archive(bytes);
        uint32_t version = 0;
        uint16_t kind = 0;
        archive(version, kind);
        if (!archive.ok() ||
            (version != kAnatomySaveVersion && version != kAnatomySaveVersionV2) ||
            kind != kAnatomyRecordKindBody) {
            return false;
        }
        AnatomyBodyState copy;
        if (version == kAnatomySaveVersion) {
            ioV1(archive, copy);
        } else {
            io(archive, copy);
        }
        if (!archive.ok() || archive.remaining() != 0) {
            return false;
        }
        if (!AnatomyProfileValidator::validateState(profile, copy)) {
            return false;
        }
        // Verify canonical byte encoding at the loaded wire version (allows clean v1 -> v2 upgrade).
        std::string canonical;
        Archive recheck(&canonical);
        uint32_t ver = version;
        uint16_t recKind = kAnatomyRecordKindBody;
        recheck(ver, recKind);
        if (version == kAnatomySaveVersion) {
            ioV1(recheck, copy);
        } else {
            io(recheck, copy);
        }
        if (!recheck.ok() || canonical != bytes) {
            return false;
        }
        destination = std::move(copy);
        return true;
    }

    static uint64_t hash(const AnatomyProfileDef& profile, const AnatomyBodyState& state) {
        const std::string bytes = save(profile, state);
        if (bytes.empty()) {
            return 0;
        }
        Hasher h;
        h.str(bytes);
        return h.value();
    }

    template <class NativeState>
    static bool store(NativeState& nativeState,
                      const std::string& key,
                      const AnatomyProfileDef& profile,
                      const AnatomyBodyState& state) {
        const std::string bytes = save(profile, state);
        return !key.empty() && !bytes.empty() && runtime::storeBytes(nativeState, key, bytes);
    }

    template <class NativeState>
    static bool restore(const NativeState& nativeState,
                        const std::string& key,
                        const AnatomyProfileDef& profile,
                        AnatomyBodyState& state) {
        const auto bytes = runtime::loadBytes(nativeState, key);
        return bytes.has_value() && load(profile, *bytes, state);
    }
};

inline std::string saveAnatomy(const AnatomyProfileDef& profile, const AnatomyBodyState& state) {
    return AnatomySerializer::save(profile, state);
}

inline bool loadAnatomy(const AnatomyProfileDef& profile,
                        const std::string& bytes,
                        AnatomyBodyState& state) {
    return AnatomySerializer::load(profile, bytes, state);
}

inline uint64_t anatomyHash(const AnatomyProfileDef& profile, const AnatomyBodyState& state) {
    return AnatomySerializer::hash(profile, state);
}

template <class NativeState>
inline bool storeAnatomy(NativeState& nativeState,
                         const std::string& key,
                         const AnatomyProfileDef& profile,
                         const AnatomyBodyState& state) {
    return AnatomySerializer::store(nativeState, key, profile, state);
}

template <class NativeState>
inline bool restoreAnatomy(const NativeState& nativeState,
                           const std::string& key,
                           const AnatomyProfileDef& profile,
                           AnatomyBodyState& state) {
    return AnatomySerializer::restore(nativeState, key, profile, state);
}

} // namespace nemi::lib::mechanics
