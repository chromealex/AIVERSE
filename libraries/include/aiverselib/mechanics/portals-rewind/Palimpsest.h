#pragma once
#include <aiverselib/mechanics/PortalsRewind.h>
#include "engine/core/ECS.h"
#include "engine/mechanics/StructureDestruction.h"

namespace aiverse::lib::mechanics {

// An absent piece has no reversible fields. Geometry, inventory, debris,
// template settings and counters remain with their current owners.
struct PalimpsestSample {
    bool present = false;
    int64_t health = 0, armor = 0;
    bool anchored = false;
    bool operator==(const PalimpsestSample&) const = default;
};

namespace palimpsest {
inline constexpr uint32_t maxTicks = 3600;
inline constexpr size_t sampleBytes = 18;

inline std::string encode(PalimpsestSample s) {
    std::string bytes;
    Archive out(&bytes);
    out(s.present, s.health, s.armor, s.anchored);
    return bytes;
}

inline std::optional<PalimpsestSample> decode(const std::string& bytes) {
    if (bytes.size() != sampleBytes) return std::nullopt;
    PalimpsestSample s;
    Archive in(bytes);
    in(s.present, s.health, s.armor, s.anchored);
    if (!in.ok() || in.remaining() || encode(s) != bytes) return std::nullopt;
    if (s.present ? s.health < 1 || s.health > 1000000000 || s.armor < 0
                  : s != PalimpsestSample{}) return std::nullopt;
    return s;
}
} // namespace palimpsest

// GPU-TWIN: exempt — single-piece snapshot admission and archive I/O.
// SIMD: exempt — one keyed lookup followed by a fixed size record.
class PalimpsestHistory {
    Entity owner_{};
    int64_t piece_ = 0;
    uint32_t window_ = 0;
    RewindHistory data_;

public:
    PalimpsestHistory() = default;
    PalimpsestHistory(Entity owner, int64_t piece, uint32_t window)
        : owner_(owner), piece_(piece), window_(window) {}

    bool record(const World& world, Entity owner, uint32_t tick) {
        if (owner != owner_ || !world.alive(owner) || piece_ <= 0 ||
            !window_ || window_ > palimpsest::maxTicks) return false;
        const auto* structure = world.tryGetConst<StructureState>(owner);
        if (!structure) return false;
        const auto it = structure->pieces.find(piece_);
        PalimpsestSample sample;
        if (it != structure->pieces.end()) {
            const auto& p = it->second;
            if (p.id != piece_ || p.health < 1 || p.health > 1000000000 || p.armor < 0) return false;
            sample = {true, p.health, p.armor, p.anchored};
        } else if (!data_.initialized) {
            return false;
        }
        // No rewindTo here. Reading a past object never spends energy or branches time.
        const RewindConfig config{window_, 0, 0, window_ * palimpsest::sampleBytes};
        return recordRewind(config, data_, tick, palimpsest::encode(sample));
    }

    [[nodiscard]] std::optional<PalimpsestSample> at(
            const World& world, Entity owner, int64_t piece, uint32_t tick) const {
        if (owner != owner_ || piece != piece_ || !world.alive(owner) ||
            !world.has<StructureState>(owner)) return std::nullopt;
        const auto it = data_.snapshots.find(tick);
        return it == data_.snapshots.end() ? std::nullopt : palimpsest::decode(it->second);
    }

    bool consistent() const {
        if (!owner_.valid() || piece_ <= 0 || !window_ || window_ > palimpsest::maxTicks ||
            !data_.initialized || data_.energy || data_.snapshots.empty() ||
            data_.snapshots.size() > window_ || data_.snapshots.rbegin()->first != data_.lastTick ||
            data_.lastTick - data_.snapshots.begin()->first >= window_ || !valid(data_)) return false;
        for (const auto& entry : data_.snapshots)
            if (!palimpsest::decode(entry.second)) return false;
        return true;
    }

    friend void io(Archive& ar, PalimpsestHistory& h) {
        ar(h.owner_.index, h.owner_.gen, h.piece_, h.window_, h.data_);
        if (!ar.ok() || !h.consistent()) ar.fail();
    }
};

inline bool valid(const PalimpsestHistory& history) { return history.consistent(); }
inline uint16_t stateKind(const PalimpsestHistory&) { return 177; }

} // namespace aiverse::lib::mechanics
