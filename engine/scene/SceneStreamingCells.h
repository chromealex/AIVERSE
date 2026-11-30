// Distance/portal residency policy for streamed presentation content cells.
//
// A cell is a box of world space (a room, a hall, a district block) with the
// SceneResourceBackend keys of its content. update() pins a cell's keys when
// any observer (or its position predicted `lookaheadSeconds` ahead) comes
// within prefetchDistance of the box, and unpins them when every observer is
// farther than unloadDistance (unloadDistance > prefetchDistance: the band is
// the hysteresis), but never before minResidentSeconds after the cell became
// resident (after the request while it is still loading): a slow load does not
// use up the dwell time.
// The backend prepares pinned keys on workers, publishes them at the owner
// barrier and retires them (frees memory) on the last unpin.
//
// Optional portal: a cell seen only through an opening (door) declares the
// opening's plane, normal pointing to the viewer side. An observer outside the
// box and more than exitMargin behind that plane cannot see the cell at all:
// it counts as infinitely far; it is visible again only within enterMargin
// (plane hysteresis). Inside the box the distance is always 0. With
// portal.releaseBehind = false the plane only stops requests: a resident cell
// behind it stays until its box is farther than unloadDistance (cells that are
// expensive to publish again, e.g. stacked halls sharing one door plane).
// releaseDelaySeconds: the release condition must hold without a break for
// this long before the keys are unpinned (time hysteresis: a camera turn, a
// head bob or a lookahead spike across a threshold never releases and
// re-requests a cell; 0 = release at once, the earlier behaviour).
//
// Host-side presentation residency only, like world::ChunkStreamer: never
// ECS/simulation state, never deterministic. All calls on the owner thread.
#pragma once
#include "SceneResourceBackend.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace aiverse::scene {

struct StreamingVec3 { float x = 0, y = 0, z = 0; };

struct StreamingPortal {
    bool enabled = false;
    StreamingVec3 point;        // any point on the opening's plane
    StreamingVec3 normal;       // towards the viewers (out of the cell)
    float enterMargin = 0.5f;   // visible again at signed distance >= -enterMargin
    float exitMargin = 1.5f;    // hidden at signed distance < -exitMargin
    bool releaseBehind = true;  // false: behind the plane only blocks requests, release goes by box distance
};

struct StreamingCellDesc {
    std::string id;
    StreamingVec3 boundsMin, boundsMax;
    float prefetchDistance = 16;
    float unloadDistance = 24;
    float minResidentSeconds = 2;
    float retrySeconds = 5;      // after a failed load
    float releaseDelaySeconds = 0;  // release condition held continuously this long (time hysteresis)
    StreamingPortal portal;
    std::vector<std::string> resources;   // SceneResourceBackend keys (defined by the host)
};

struct StreamingObserver {
    StreamingVec3 position;
    StreamingVec3 velocity;      // metres per second
    float lookaheadSeconds = 0;  // also test position + velocity * lookahead
};

enum class StreamingCellState : uint8_t { Unloaded, Loading, Resident, Failed };
enum class StreamingEventKind : uint8_t { Requested, Resident, Released, Failed };

inline const char* streamingStateName(StreamingCellState s) {
    switch(s) {
        case StreamingCellState::Unloaded: return "unloaded";
        case StreamingCellState::Loading: return "loading";
        case StreamingCellState::Resident: return "resident";
        case StreamingCellState::Failed: return "failed";
    }
    return "unknown";
}
inline const char* streamingEventName(StreamingEventKind k) {
    switch(k) {
        case StreamingEventKind::Requested: return "requested";
        case StreamingEventKind::Resident: return "resident";
        case StreamingEventKind::Released: return "released";
        case StreamingEventKind::Failed: return "failed";
    }
    return "unknown";
}

struct StreamingEvent {
    StreamingEventKind kind = StreamingEventKind::Requested;
    std::string cell;
    double time = 0;
    double loadSeconds = 0;     // Resident: request -> all keys published
    float distance = 0;         // effective distance at the event
    std::string error;
};

struct StreamingCellStatus {
    StreamingCellDesc desc;
    StreamingCellState state = StreamingCellState::Unloaded;
    bool wanted = false;        // keys pinned
    bool behindPortal = false;
    float distance = std::numeric_limits<float>::infinity();
    float boxDistance = std::numeric_limits<float>::infinity();   // nearest observer to the box, portal ignored
    double requestedAt = 0, residentAt = 0, failedAt = -1e30;
    double releaseSince = -1;   // first time of the current unbroken release condition, -1 = not met
    uint32_t releasesAvoided = 0;   // release conditions that ended inside releaseDelaySeconds
    uint32_t loads = 0, releases = 0, failures = 0;
    double lastLoadSeconds = 0, maxLoadSeconds = 0;
};

class SceneStreamingCells {
public:
    static constexpr float kInfinity = std::numeric_limits<float>::infinity();

    bool add(StreamingCellDesc desc, std::string* error = nullptr) {
        auto fail = [&](const char* why) {
            if(error) *error = "streaming cell '" + desc.id + "': " + why;
            return false;
        };
        if(!SceneAsset::validKey(desc.id)) return fail("invalid id");
        for(const auto& c : cells_) if(c.desc.id == desc.id) return fail("duplicate id");
        const float values[] = {desc.boundsMin.x, desc.boundsMin.y, desc.boundsMin.z,
                                desc.boundsMax.x, desc.boundsMax.y, desc.boundsMax.z,
                                desc.prefetchDistance, desc.unloadDistance,
                                desc.minResidentSeconds, desc.retrySeconds, desc.releaseDelaySeconds};
        for(float v : values) if(!std::isfinite(v)) return fail("nonfinite value");
        if(desc.boundsMin.x > desc.boundsMax.x || desc.boundsMin.y > desc.boundsMax.y ||
           desc.boundsMin.z > desc.boundsMax.z) return fail("bounds min > max");
        if(desc.prefetchDistance < 0 || desc.unloadDistance <= desc.prefetchDistance)
            return fail("need 0 <= prefetchDistance < unloadDistance");
        if(desc.minResidentSeconds < 0 || desc.retrySeconds < 0 || desc.releaseDelaySeconds < 0) return fail("negative time");
        if(desc.resources.empty()) return fail("no resources");
        for(const auto& key : desc.resources)
            if(!SceneAsset::validKey(key)) return fail("invalid resource key");
        if(desc.portal.enabled) {
            const auto& n = desc.portal.normal;
            const float len = std::sqrt(n.x * n.x + n.y * n.y + n.z * n.z);
            if(!std::isfinite(len) || len < 1e-6f || !std::isfinite(desc.portal.point.x) ||
               !std::isfinite(desc.portal.point.y) || !std::isfinite(desc.portal.point.z) ||
               !(desc.portal.enterMargin >= 0) || !(desc.portal.exitMargin >= desc.portal.enterMargin))
                return fail("invalid portal (normal, point, 0 <= enterMargin <= exitMargin)");
            desc.portal.normal = {n.x / len, n.y / len, n.z / len};
        }
        StreamingCellStatus status;
        status.desc = std::move(desc);
        cells_.push_back(std::move(status));
        return true;
    }

    // Euclidean distance from p to the box (0 inside).
    static float boxDistance(const StreamingVec3& p, const StreamingVec3& lo, const StreamingVec3& hi) {
        const float dx = std::max({lo.x - p.x, 0.f, p.x - hi.x});
        const float dy = std::max({lo.y - p.y, 0.f, p.y - hi.y});
        const float dz = std::max({lo.z - p.z, 0.f, p.z - hi.z});
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

    // Decide residency for this frame. `now`: host monotonic seconds.
    void update(SceneResourceBackend& backend, std::span<const StreamingObserver> observers, double now) {
        for(auto& cell : cells_) {
            refresh(backend, cell, now);
            cell.distance = effectiveDistance(cell, observers);
            if(!cell.wanted) {
                const bool retryOk = cell.state != StreamingCellState::Failed ||
                                     now - cell.failedAt >= cell.desc.retrySeconds;
                if(retryOk && cell.distance <= cell.desc.prefetchDistance) request(backend, cell, now);
            } else {
                const float releaseDistance = cell.desc.portal.enabled && !cell.desc.portal.releaseBehind
                    ? cell.boxDistance : cell.distance;
                const double since = cell.state == StreamingCellState::Resident ? cell.residentAt : cell.requestedAt;
                if(releaseDistance > cell.desc.unloadDistance) {
                    if(cell.releaseSince < 0) cell.releaseSince = now;
                    if(now - since >= cell.desc.minResidentSeconds &&
                       now - cell.releaseSince >= cell.desc.releaseDelaySeconds) {
                        cell.releaseSince = -1;
                        release(backend, cell, now);
                    }
                } else if(cell.releaseSince >= 0) {
                    cell.releaseSince = -1;
                    ++cell.releasesAvoided;
                }
            }
            if(!cell.wanted) cell.releaseSince = -1;
        }
    }
    // Release everything (shutdown, or switching streaming off).
    void releaseAll(SceneResourceBackend& backend, double now) {
        for(auto& cell : cells_) if(cell.wanted) release(backend, cell, now);
    }
    // True when no wanted cell is still loading (all wanted content published or failed).
    bool settled(const SceneResourceBackend& backend) const {
        for(const auto& cell : cells_)
            if(cell.wanted && !backend.ready(cell.desc.resources) && !anyFailed(backend, cell)) return false;
        return true;
    }

    const std::vector<StreamingCellStatus>& cells() const { return cells_; }
    const StreamingCellStatus* find(const std::string& id) const {
        for(const auto& c : cells_) if(c.desc.id == id) return &c;
        return nullptr;
    }
    std::vector<StreamingEvent> takeEvents() { return std::exchange(events_, {}); }

private:
    float effectiveDistance(StreamingCellStatus& cell, std::span<const StreamingObserver> observers) const {
        const auto& d = cell.desc;
        float best = kInfinity, signedMax = -kInfinity;
        bool inside = false;
        for(const auto& o : observers) {
            const StreamingVec3 points[2] = {o.position,
                {o.position.x + o.velocity.x * o.lookaheadSeconds,
                 o.position.y + o.velocity.y * o.lookaheadSeconds,
                 o.position.z + o.velocity.z * o.lookaheadSeconds}};
            const int count = o.lookaheadSeconds > 0 && std::isfinite(points[1].x) &&
                              std::isfinite(points[1].y) && std::isfinite(points[1].z) ? 2 : 1;
            for(int i = 0; i < count; ++i) {
                const auto& p = points[i];
                const float dist = boxDistance(p, d.boundsMin, d.boundsMax);
                if(!std::isfinite(dist)) continue;
                if(dist == 0) inside = true;
                best = std::min(best, dist);
                if(d.portal.enabled) {
                    const auto& q = d.portal.point; const auto& n = d.portal.normal;
                    signedMax = std::max(signedMax, (p.x - q.x) * n.x + (p.y - q.y) * n.y + (p.z - q.z) * n.z);
                }
            }
        }
        cell.boxDistance = inside ? 0.f : best;
        if(inside) { cell.behindPortal = false; return 0; }
        if(d.portal.enabled) {
            if(!cell.behindPortal && signedMax < -d.portal.exitMargin) cell.behindPortal = true;
            else if(cell.behindPortal && signedMax >= -d.portal.enterMargin) cell.behindPortal = false;
            if(cell.behindPortal) return kInfinity;
        }
        return best;
    }
    static bool anyFailed(const SceneResourceBackend& backend, const StreamingCellStatus& cell) {
        for(const auto& key : cell.desc.resources)
            if(backend.phase(key) == SceneResourcePhase::Failed) return true;
        return false;
    }
    void request(SceneResourceBackend& backend, StreamingCellStatus& cell, double now) {
        size_t pinned = 0;
        std::string error;
        for(const auto& key : cell.desc.resources) {
            if(!backend.pin(key, &error)) break;
            ++pinned;
        }
        if(pinned != cell.desc.resources.size()) {
            for(size_t i = pinned; i-- > 0;) backend.unpin(cell.desc.resources[i]);
            fail(cell, now, error.empty() ? "pin refused" : error);
            return;
        }
        cell.wanted = true;
        cell.state = StreamingCellState::Loading;
        cell.requestedAt = now;
        events_.push_back({StreamingEventKind::Requested, cell.desc.id, now, 0, cell.distance, {}});
        refresh(backend, cell, now);   // keys already published by another cell
    }
    void release(SceneResourceBackend& backend, StreamingCellStatus& cell, double now) {
        for(auto it = cell.desc.resources.rbegin(); it != cell.desc.resources.rend(); ++it) backend.unpin(*it);
        cell.wanted = false;
        cell.state = StreamingCellState::Unloaded;
        ++cell.releases;
        events_.push_back({StreamingEventKind::Released, cell.desc.id, now, 0, cell.distance, {}});
    }
    void fail(StreamingCellStatus& cell, double now, std::string error) {
        cell.state = StreamingCellState::Failed;
        cell.failedAt = now;
        ++cell.failures;
        events_.push_back({StreamingEventKind::Failed, cell.desc.id, now, 0, cell.distance, std::move(error)});
    }
    void refresh(SceneResourceBackend& backend, StreamingCellStatus& cell, double now) {
        if(!cell.wanted || cell.state != StreamingCellState::Loading) return;
        std::string error;
        if(backend.errorFor(cell.desc.resources, error)) {
            for(auto it = cell.desc.resources.rbegin(); it != cell.desc.resources.rend(); ++it) backend.unpin(*it);
            cell.wanted = false;
            fail(cell, now, std::move(error));
            return;
        }
        if(!backend.ready(cell.desc.resources)) return;
        cell.state = StreamingCellState::Resident;
        cell.residentAt = now;
        cell.lastLoadSeconds = now - cell.requestedAt;
        cell.maxLoadSeconds = std::max(cell.maxLoadSeconds, cell.lastLoadSeconds);
        ++cell.loads;
        events_.push_back({StreamingEventKind::Resident, cell.desc.id, now, cell.lastLoadSeconds, cell.distance, {}});
    }

    std::vector<StreamingCellStatus> cells_;
    std::vector<StreamingEvent> events_;
};

} // namespace aiverse::scene
