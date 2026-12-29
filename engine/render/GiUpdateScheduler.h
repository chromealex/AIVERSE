// Which light probes are worked out next. Presentation only: no ECS state and no calls of the graphics card.
// A stable lattice of probes serves static caches, moving lights and changes of the world. The code is Fledge: engine/fledge/gi_lattice.fdg.
#pragma once
#include "Math3D.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>

namespace nemi::render {

enum class GiDirtyReason : uint8_t {
    Lighting = 1, Geometry = 2, Material = 4, Environment = 8
};
constexpr uint8_t giDirtyBit(GiDirtyReason reason) { return static_cast<uint8_t>(reason); }

struct GiBounds {
    float3 min{}, max{};
};

struct GiProbeTicket {
    uint32_t index = 0;
    uint64_t revision = 0;
    uint8_t reasons = 0;
    float3 position{};
};

// A changed box and the bits of what changed, as gi_lattice.GiRegion in memory.
struct GiDirtyRegion { GiBounds bounds{}; uint32_t bits = 0; };

// For one thread. ECS systems tell of changed boxes after their structural barrier; the renderer takes tickets on its thread.
// A ticket counts as done only when the new light of its probe is published. A change meanwhile keeps the probe waiting, and the
// late ticket does not clear it.
class GiUpdateScheduler {
public:
    struct Slot { int64_t revision = 0; int32_t reasons = 0, taken = 0; };
    struct Lattice { float3 origin{}; float spacing = 1; int size[3] = {0, 0, 0}, ring[3] = {0, 0, 0}; };

    void configure(float3 origin, float spacing, int nx, int ny, int nz);
    bool configured() const { return !slots_.empty(); }
    size_t size() const { return slots_.size(); }
    size_t pending() const;
    size_t inFlight() const;

    // After loading a cache that is up to date. Tickets that are out are void.
    void resetClean();
    void invalidateAll(GiDirtyReason reason);

    // influenceRadius makes the box larger by how far light goes from there: a changed voxel touches more than itself.
    size_t invalidate(GiBounds bounds, GiDirtyReason reason, float influenceRadius = 0,
                      std::vector<uint32_t>* affectedIndices = nullptr);
    // Each reason of each region for itself; sorts the regions.
    size_t invalidateRegions(std::vector<GiDirtyRegion>& regions, std::vector<uint32_t>* affectedIndices = nullptr);

    // Three batches take what is near the focus, the fourth what waits longest, so changes near the camera do not starve the rest.
    // Equal ones go by their place in the lattice.
    std::vector<GiProbeTicket> claim(size_t budget, float3 focus) { return claim(budget, focus, {}); }
    // weight(position) is how much a probe matters: more is sooner, then the distance to the focus, then the place in the lattice.
    std::vector<GiProbeTicket> claim(size_t budget, float3 focus, const std::function<float(float3)>& weight);

    // False: the ticket is late or was given back. A late one frees its probe, which still waits.
    bool complete(const GiProbeTicket& ticket);
    bool abort(const GiProbeTicket& ticket);
    float3 position(uint32_t i) const;

    // Moves the origin by whole cells. The slots keep their cell of the world (slot = (cell + ring) % size), so only cells that come in
    // new are marked with `reason`; gives their slots. Tickets for them are late. A shift by a whole side takes all.
    std::vector<uint32_t> scroll(int dx, int dy, int dz, GiDirtyReason reason);
    float3 origin() const { return lattice_.origin; }
    // The shift per axis (0 for a lattice that never moved).
    int ring(int axis) const { return lattice_.ring[axis]; }

    const Lattice& lattice() const { return lattice_; }

private:
    friend class GiDynamicProbeReference;
    size_t take(const int32_t* ids, size_t count, std::vector<uint32_t>* affected);

    Lattice lattice_;
    int64_t serial_ = 0;
    uint64_t batches_ = 0;
    std::vector<Slot> slots_;
};

} // namespace nemi::render
