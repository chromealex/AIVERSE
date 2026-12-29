// Up to 8 fields in one box and one ray (engine/fledge/flame_batch.fdg), and which of them a scene draws (flame_scene.fdg).
#pragma once
#include "SpectraFunctionalAssetTypes.h"
#include "SpectraFunctionalQuality.h"
#include <map>
#include <string>
#include <vector>

namespace nemi::spectra::functional {
inline constexpr unsigned kBatchEffects = 8, kBatchParts = 128, kBatchMasks = 64;
inline constexpr unsigned kBatchRows = 2 + 3 * kBatchEffects + 5 * kBatchEffects + 8 * kBatchParts;
inline constexpr unsigned kBatchTileCount = 256, kBatchTileRows = 64, kBatchCapacityRows = kBatchRows + kBatchTileRows;

struct BatchSource {
    const Definition* definition = nullptr;
    float seconds = 0, level = 3;
    bool filtered = false;
};
struct BatchPacket {
    std::array<render::float4, kBatchCapacityRows> parts{};
    std::array<GpuMask, kBatchMasks> masks{};
    uint32_t count = 0, partCount = 0, maskCount = 0, rowCount = 0;
    float3 lo{}, hi{};
    float minFeature = 0;
};
// What does not fit, or is not right, changes nothing.
bool compileBatch(const BatchSource* sources, size_t count, BatchPacket& out);

// Which fields each of 16*16 tiles of the picture may show, a bit for each. Shadows go through all fields.
struct BatchTiles {
    std::array<uint8_t, kBatchTileCount> masks{};
    unsigned occupied() const { return unsigned(kBatchTileCount - std::count(masks.begin(), masks.end(), uint8_t(0))); }
    // x and y in 0..1.
    unsigned at(float x, float y) const {
        if (!(x >= 0 && x <= 1 && y >= 0 && y <= 1)) return 255;
        return masks[std::min(unsigned(x * 16), 15u) + 16 * std::min(unsigned(y * 16), 15u)];
    }
};
bool buildBatchTiles(const BatchPacket& packet, const render::mat4& viewProjection, unsigned width, unsigned height, BatchTiles& out);
bool appendBatchTiles(BatchPacket& packet, const BatchTiles& tiles);
bool selectBatchScreenQuality(const BatchSource* sources, size_t count, const ScreenQualityPolicy& policy, const render::mat4& viewProjection,
                              unsigned width, unsigned height, unsigned steps, unsigned shadows, std::array<BatchSource, kBatchEffects>& selected,
                              unsigned& primary, unsigned& shadow);

struct BatchOptical {
    float density = 0, scatter = 0;
    float3 emission{};
};
// A ray through a packet on the processor. `candidates`: a bit for each field that it may meet; shadows ask all.
bool sampleBatch(const BatchPacket& packet, float3 place, BatchOptical& out, unsigned candidates = 255);
bool marchBatch(const BatchPacket& packet, float3 eye, float3 direction, float nearDistance, float farDistance, unsigned steps, float extinction,
                volume::RayResult& out, const Lighting& light = {}, unsigned candidates = 255);

struct SceneFunctionalSource {
    std::string identity, effect;
    uint32_t revision = 0;
    float3 anchor{};
    float scale = 1;
};
struct SceneFunctionalStats {
    size_t tracked = 0, inactive = 0, invalid = 0, candidates = 0, visible = 0, admitted = 0, deferred = 0;
    size_t worldCells = 0, visibleCells = 0;
    unsigned parts = 0, masks = 0;
};
struct SceneFunctionalPlan {
    std::array<Definition, kBatchEffects> definitions{};
    std::array<float, kBatchEffects> seconds{}, levels{};
    std::array<bool, kBatchEffects> filtered{};
    std::array<std::string, kBatchEffects> identities{};
    size_t count = 0;
    unsigned primarySteps = 0, shadowSteps = 0;
    SceneFunctionalStats stats{};
    // They point into this plan.
    std::array<BatchSource, kBatchEffects> sources() const {
        std::array<BatchSource, kBatchEffects> result{};
        for (size_t i = 0; i < count; ++i) result[i] = {&definitions[i], seconds[i], levels[i], filtered[i]};
        return result;
    }
};
// How much of a box is on the screen, 0..1.
float sceneFunctionalCoverage(float3 lo, float3 hi, const render::mat4& viewProjection);

// All fields of a scene. They go on in time whether they are drawn or not.
class SceneFunctionalScheduler {
public:
    static constexpr size_t maxSources = 4096, maxAssets = 256;
    bool registerAsset(const std::string& name, const SceneFunctionalAsset& asset);
    void unregisterAsset(const std::string& name);
    bool hasAsset(const std::string& name) const { return asset(name) != nullptr; }
    const SceneFunctionalAsset* asset(const std::string& name) const;
    void clear();
    size_t size() const { return entries_.size(); }
    // The whole picture of what is there now takes the place of the one before; a wrong one leaves nothing.
    bool synchronize(const std::vector<SceneFunctionalSource>& rows);
    void advance(float seconds);
    bool plan(const render::mat4& viewProjection, float3 camera, unsigned width, unsigned height, const ScreenQualityPolicy& policy, unsigned steps,
              unsigned shadows, SceneFunctionalPlan& out) const;

private:
    struct Entry {
        SceneFunctionalSource row;
        double start = 0;
        size_t kind = 0;
    };
    void find() const;
    std::map<std::string, size_t> names_; // their places in kinds_
    std::vector<SceneFunctionalAsset> kinds_;
    std::map<std::string, Entry> entries_;
    double clock_ = 0;
    mutable bool dirty_ = true;
    mutable std::vector<const Entry*> order_;
    mutable std::vector<float> placed_, bounds_, groups_;
    mutable std::array<int32_t, 4> found_{}; // there, groups, not there now, wrong
};
} // namespace nemi::spectra::functional
