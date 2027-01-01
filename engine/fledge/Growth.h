#pragma once
// Growth without players and prestige, for games with growing economies. The code is Fledge: growth.fdg and prestige.fdg; whole numbers only, so every platform gives the same result.
#include "BigNumber.h"
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace nemi::fledge {

// One tick: next[i] = constant[i] + sum of matrix[i][j] * current[j], all at once. Nothing is used up and there are no limits. 1 to 16 kinds.
struct ProductionLaw {
    std::vector<std::vector<BigNumber>> matrix;
    std::vector<BigNumber> constant;
};
struct OfflineState {
    uint64_t tick = 0;
    std::vector<BigNumber> amounts;
    bool operator==(const OfflineState&) const = default;
};
bool valid(const ProductionLaw& law);
bool valid(const OfflineState& s);
// Exact, in about 30 steps for a billion ticks. False changes nothing: `now` in the past or too far off, or an amount too long for a BigNumber.
bool advanceOffline(const ProductionLaw& law, OfflineState& state, uint64_t now, uint64_t maxTicks = 1000000000);

// Layered prestige graph for incremental games of any game (prestige-layers package).
//
// Layers are ordered: layer 0 is the ordinary run, every later layer is a prestige tier (prestige,
// ascension, transcendence...). Each layer holds named BigFloat values (currencies, upgrade levels,
// lifetime totals) and a reset counter. Prestiging layer L:
//   1. reads its source value (a value of a lower layer), requires it to reach the threshold,
//   2. computes the gain: floor(scale * (source/threshold)^(1/root))  or
//                         floor(scale * (log10(source/threshold) + 1)),
//   3. resets every layer L lists in `resets` (each must be lower than L): its values and reset
//      counter are dropped, except what a keep rule preserves (a whole layer, one value, or the
//      counter "@resets"), optionally only once L has been reset `after` times,
//   4. adds the gain to L's currency and increments L's counter.
// Everything is atomic (a failed prestige leaves the state untouched), uses only integer BigFloat
// arithmetic and ordered containers: identical results on every platform, safe in ECS ticks.
// Saving: nemilib/mechanics/prestige/Persistence.h.
enum class PrestigeGain : uint8_t { Root, Log10 };

struct PrestigeKeep {
    std::string layer;          // a layer this layer resets
    std::string value = "*";    // "*" keeps the whole layer, "@resets" keeps its counter, else one value
    uint64_t after = 0;         // only once this layer's counter (after the reset) reaches this
};

struct PrestigeLayerDef {
    std::string id;
    std::string currency;       // value of this layer that receives the gain
    std::string sourceLayer;    // lower layer whose value drives the gain (empty for layer 0)
    std::string sourceValue;
    BigFloat threshold{1};      // minimum source to prestige (> 0)
    PrestigeGain gain = PrestigeGain::Root;
    uint32_t root = 2;          // Root gain: n-th root (1..64)
    BigFloat scale{1};          // gain multiplier (> 0)
    std::vector<std::string> resets;
    std::vector<PrestigeKeep> keep;
};

struct PrestigeLayerState {
    uint64_t resets = 0;
    std::map<std::string, BigFloat> values;
    bool operator==(const PrestigeLayerState&) const = default;
};

struct PrestigeState {
    std::vector<PrestigeLayerState> layers;
    bool operator==(const PrestigeState&) const = default;
};

struct PrestigeResult {
    bool ok = false;
    BigFloat gained;
    std::string error;
    std::vector<std::string> dropped;   // layers whose values were cleared (fully or partly)
};

class PrestigeGraph {
public:
    static constexpr size_t maxLayers = 32, maxValues = 256, maxName = 64;

    // No graph and the reason in `error` where a definition is wrong.
    static std::optional<PrestigeGraph> make(std::vector<PrestigeLayerDef> layers, std::string* error = nullptr);

    const std::vector<PrestigeLayerDef>& layers() const { return layers_; }
    std::optional<size_t> find(const std::string& id) const;
    PrestigeState initial() const;
    bool valid(const PrestigeState& s) const;

    BigFloat value(const PrestigeState& s, const std::string& layer, const std::string& key) const;
    // Adds to a value, or takes from it with a negative amount. False changes nothing: unknown layer, a number that is too large, a result below 0, too many values.
    bool add(PrestigeState& s, const std::string& layer, const std::string& key, const BigFloat& amount) const;
    bool set(PrestigeState& s, const std::string& layer, const std::string& key, const BigFloat& v) const;

    // What a prestige of `layer` would give now; nothing below the threshold and for layer 0.
    std::optional<BigFloat> pending(const PrestigeState& s, const std::string& layer) const;
    // All or nothing. A gain of zero is refused.
    PrestigeResult prestige(PrestigeState& s, const std::string& layer) const;

private:
    std::optional<BigFloat> gain(const PrestigeState& s, size_t layer) const;
    std::vector<PrestigeLayerDef> layers_;
    std::map<std::string, size_t> index_;
};

} // namespace nemi::fledge
