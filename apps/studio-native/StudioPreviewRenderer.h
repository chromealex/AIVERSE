#pragma once
#include "StudioPreviewSessions.h"
#include "StudioPreviewReadback.h"
#include "StudioPreviewDelivery.h"
#include "StudioPreviewAssetVersions.h"
#include "engine/data/Json.h"
#include <array>
#include <functional>
#include <memory>
#include <vector>

namespace aiverse::gfx { class Device; }
namespace aiverse::editor { class MapDoc; }
namespace aiverse::studio {
class StudioScene;

// All entry points run on the existing Studio render-owner thread.
// Source snapshots and the device factory are provided by the trusted host,
// never by an extension. Each busy slot owns its own offscreen StudioScene.
class StudioPreviewRenderer {
public:
    using Id=StudioPreviewSessions::Id;
    using Camera=StudioPreviewSessions::Camera;
    using DeviceFactory=std::function<std::unique_ptr<gfx::Device>()>;
    struct Snapshot {
        StudioSceneDocument document;
        std::shared_ptr<const editor::MapDoc> map;
        Json rules,gamePost;
        bool fpsProject=false;
        float levelHeight=1.5f;
    };
    struct Output {
        StudioPreviewSessions::Frame frame;
        StudioPreviewReadback::Result pixels;
        std::string error;
        // Metadata of the actual dependencies used for these pixels.
        StudioPreviewAssetVersions assets;
    };
    explicit StudioPreviewRenderer(DeviceFactory factory);
    ~StudioPreviewRenderer();
    StudioPreviewRenderer(const StudioPreviewRenderer&)=delete;
    StudioPreviewRenderer& operator=(const StudioPreviewRenderer&)=delete;
    Id open(Id owner,const StudioSceneDocument& document,const Camera& camera);
    void update(Id owner,Id session,const StudioSceneDocument& document,const Camera& camera);
    void invalidate(Id owner,Id session);
    // Returns a ticket only if the global and per-session budgets allow it.
    std::optional<Id> submit(Id owner,Id session,int width,int height,Snapshot source);
    // Render-owner maintenance and owner-scoped delivery are separate.
    void service();
    bool needsService()const;
    std::vector<Output> take(Id owner);
    std::vector<Output> takeSession(Id owner,Id session);
    struct FrameStatus {bool pending=false,current=false;};
    FrameStatus frameStatus(Id owner,Id session,Id displayedTicket)const;
    // Normalized top-left coordinates on a delivered, still-resident frame.
    // A stale frame returns available=false, distinct from an empty hit.
    Json pick(Id owner,Id session,Id ticket,Id generation,double u,double v)const;
    Json select(Id owner,Id session,Id ticket,Id generation,double u,double v);
    // Discard invalidated tickets without starting new work. Retry on the
    // render owner if a device cannot yet confirm retirement.
    void retireInvalidated();
    void close(Id owner,Id session);
    void closeOwner(Id owner);
    void closeProject(const std::string& project);
    // Must run before render-owner shutdown. False means keep the owner
    // alive: GPU retirement is not proven. No new submissions after shutdown.
    bool shutdown();
    size_t inFlightCount()const{return sessions_.inFlightCount();}
    // Submitted tickets not yet retired; this is not a GPU fence.
    size_t submittedCount()const;
private:
    std::vector<Output> collect();
    struct Slot;
    DeviceFactory factory_;
    StudioPreviewSessions sessions_;
    StudioPreviewDelivery<Output> delivery_;
    std::array<std::unique_ptr<Slot>,StudioPreviewSessions::maxFrames> slots_;
    bool stopping_=false;
};
}
