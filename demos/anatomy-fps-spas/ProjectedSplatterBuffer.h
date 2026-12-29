#pragma once
// Data-driven TargetVisualStyle (Humanoid/Mech/Spider/Structural) and bounded projected
// exit-wound wall/crate/floor splatter decal buffer reusing engine/render/ImpactMarks.h.

#include "OrganicGoreMeshes.h"
#include "SofArenaLevel.h"
#include "VividEnemyTypes.h"
#include "engine/render/ImpactMarks.h"
#include "engine/render/Renderer3D.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <map>
#include <vector>

namespace nemi::demo::anatomy_fps {

enum class TargetVisualStyle : uint8_t {
    OrganicBlood = 0,
    MechOilSparks = 1,
    SpiderIchor = 2,
    StructuralDust = 3
};

// Bounded projected splatter decal buffer reusing Nemi's canonical render::ImpactMarkBuffer.
// Supports parent IDs (0 = static arena walls/crates/floor; >0 = breakable props cleared on shatter),
// face-edge clamping (zero corner overhang), grazing elongation, and serial depth bias (zero Z-fighting).
class ProjectedSplatterBuffer final {
public:
    static constexpr std::size_t kDefaultCapacity = 256u;

    explicit ProjectedSplatterBuffer(std::size_t capacity = kDefaultCapacity)
        : marks_(capacity) {}

    void clear() {
        marks_.clear();
        metaBySerial_.clear();
    }

    void clearParent(uint32_t parentId) {
        marks_.clearParent(parentId);
        std::map<uint64_t, EntryMeta> kept;
        for (const auto& m : marks_.marks()) {
            if (const auto it = metaBySerial_.find(m.serial); it != metaBySerial_.end()) {
                kept[m.serial] = it->second;
            }
        }
        metaBySerial_ = std::move(kept);
    }

    void projectExitSplatter(const SofArenaLevel& level,
                             render::float3 exitOrigin,
                             render::float3 outgoingDir,
                             TargetVisualStyle style,
                             Random& rng,
                             int rayCount = 2,
                             uint32_t parentId = 0u) {
        using namespace render;
        if (style == TargetVisualStyle::StructuralDust) return;
        std::vector<float> stains;
        {
            called::Dice dice(rng);
            const fl_arr_f32 made = nemi_anatomy_stains(dice, level.boxes(), exitOrigin.x, exitOrigin.y, exitOrigin.z,
                                                        outgoingDir.x, outgoingDir.y, outgoingDir.z, rayCount);
            stains.assign(made.ptr, made.ptr + made.len);
        }
        for (const float* row = stains.data(); row < stains.data() + stains.size(); row += 9) {
            const uint64_t serial = marks_.add(parentId, called::vec(row), called::vec(row + 3), row[6], row[7]);
            metaBySerial_[serial] = {style, row[8] != 0.0f};
            pruneMetadataIfOversized(serial);
        }
    }

    void draw(render::Renderer3D& renderer, const OrganicGoreMeshSet& assets) const {
        using namespace render;
        for (const auto& m : marks_.marks()) {
            const auto it = metaBySerial_.find(m.serial);
            const EntryMeta meta = (it != metaBySerial_.end()) ? it->second : EntryMeta{};
            const Model* decalModel = selectDecalModel(assets, meta);
            if (!decalModel) continue;

            // Serial-indexed normal lift prevents Z-fighting across overlapping wall/crate splatters.
            const float lift = kBaseNormalLift + static_cast<float>(m.serial % kLiftBuckets) * kNormalLiftStep;
            ModelDraw drawCmd;
            drawCmd.model = decalModel;
            drawCmd.world = ImpactMarkBuffer::markMatrix(m, lift);
            renderer.drawModel(drawCmd);
        }
    }

    std::size_t count() const noexcept { return marks_.marks().size(); }

private:
    static constexpr float kBaseNormalLift = 0.0045f;
    static constexpr float kNormalLiftStep = 0.00045f;
    static constexpr uint64_t kLiftBuckets = 16u;
    static constexpr std::size_t kMetadataSlack = 16u;

    struct EntryMeta final {
        TargetVisualStyle style = TargetVisualStyle::OrganicBlood;
        bool elongated = false;
    };

    static const render::Model* selectDecalModel(const OrganicGoreMeshSet& assets,
                                                 const EntryMeta& meta) noexcept {
        if (meta.style == TargetVisualStyle::MechOilSparks) {
            return assets.mechOilSplatModel.get();
        }
        if (meta.style == TargetVisualStyle::SpiderIchor) {
            return assets.spiderIchorSplatModel.get();
        }
        if (meta.elongated && assets.wallBloodStreakModel) {
            return assets.wallBloodStreakModel.get();
        }
        return assets.wallBloodBurstModel.get();
    }

    void pruneMetadataIfOversized(uint64_t latestSerial) {
        if (metaBySerial_.size() <= marks_.capacity() + kMetadataSlack) {
            return;
        }
        const uint64_t oldestKeep = latestSerial > marks_.capacity()
            ? (latestSerial - marks_.capacity())
            : 0u;
        std::erase_if(metaBySerial_, [oldestKeep](const auto& kv) {
            return kv.first < oldestKeep;
        });
    }

    render::ImpactMarkBuffer marks_;
    std::map<uint64_t, EntryMeta> metaBySerial_;
};

} // namespace nemi::demo::anatomy_fps
