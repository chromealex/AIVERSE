#pragma once
// PRISMA render graph: deterministic, GPU-free render-pass dependency and lifetime planner.
// This is a *planner*, not an RHI executor. Call compile() before allocating GPU targets.
// No game, world state, gfx::Device or gameplay ECS dependencies.
#include <cstdint>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace nemi::render {

enum class PrismaGraphFormat : uint8_t { RGBA8, RGBA16F, RG16F, R32F, Depth32F };
enum class PrismaGraphPassKind : uint8_t { Raster, Compute, Copy };
using PrismaGraphId = uint32_t;
inline constexpr PrismaGraphId kInvalidPrismaGraphId = std::numeric_limits<PrismaGraphId>::max();

struct PrismaGraphResource {
    std::string name;
    PrismaGraphFormat format = PrismaGraphFormat::RGBA16F;
    uint32_t width = 1, height = 1;
    bool external = false;    // supplied by caller, never allocated/aliased by the graph
    bool history = false;     // owned history persists across frames; external history is caller-managed
    bool allowAlias = true;
};
struct PrismaGraphPass {
    std::string name;
    PrismaGraphPassKind kind = PrismaGraphPassKind::Raster;
    std::vector<PrismaGraphId> reads, writes;
    std::vector<PrismaGraphId> after; // explicit pass ordering, not resource IDs
};
struct PrismaGraphLifetime {
    int first = -1, last = -1; // positions in the *sorted execution order*
    int slot = -1;             // external or unused resources have no internal slot
};
struct PrismaGraphSlot {
    PrismaGraphFormat format = PrismaGraphFormat::RGBA16F;
    uint32_t width = 0, height = 0;
    int lastUse = -1;
    bool dedicated = false;   // history or aliasing-disabled resource
    uint64_t bytes = 0;
};
struct PrismaGraphPlan {
    bool valid = false;
    std::string error;
    std::vector<PrismaGraphId> order; // pass IDs, stable topological order
    std::vector<PrismaGraphLifetime> resources;
    std::vector<PrismaGraphSlot> slots;
    uint64_t bytes = 0;             // peak physical allocations, excluding external targets
};

// Stable IDs: resources and passes never change indices unless clear() is called.
// Unique-writer SSA-style resources make read/write hazards explicit:
// read + write of the *same* resource in one pass is rejected (use ping-pong).
class PrismaRenderGraph {
public:
    PrismaGraphId addResource(PrismaGraphResource r) {
        const auto id = static_cast<PrismaGraphId>(resources_.size());
        resources_.push_back(std::move(r));
        return id;
    }
    PrismaGraphId addPass(PrismaGraphPass p) {
        const auto id = static_cast<PrismaGraphId>(passes_.size());
        passes_.push_back(std::move(p));
        return id;
    }
    void clear() { resources_.clear(); passes_.clear(); }
    const std::vector<PrismaGraphResource>& resources() const { return resources_; }
    const std::vector<PrismaGraphPass>& passes() const { return passes_; }

    // The order of the passes, and which resources share memory.
    PrismaGraphPlan compile() const;

    static constexpr uint32_t bytesPerPixel(PrismaGraphFormat f) {
        switch (f) {
            case PrismaGraphFormat::RGBA8: return 4;
            case PrismaGraphFormat::RGBA16F: return 8;
            case PrismaGraphFormat::RG16F: return 4;
            case PrismaGraphFormat::R32F: return 4;
            case PrismaGraphFormat::Depth32F: return 4;
        }
        return 0;
    }

private:
    std::vector<PrismaGraphResource> resources_;
    std::vector<PrismaGraphPass> passes_;
};
} // namespace nemi::render
