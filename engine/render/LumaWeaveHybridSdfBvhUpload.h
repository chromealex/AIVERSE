#pragma once
#include "LumaWeaveHybridSdfBvhController.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_make.h"
#include "LumaWeaveHybridSdfBvh.h"
#include "../gfx/Gfx.h"
#include <memory>
#include <optional>
#include <utility>
namespace nemi::render::hybrid {
// Owner-thread view of the existing storage, pinned through submissionFence.
struct SdfBvhSubmissionView {
 gfx::BufferHandle nodes{},triangles{};
 uint32_t nodeCount{},triangleCount{};
 uint64_t version{},submissionFence{};
 SdfVec3 origin{};
 double coordinateError{};
};
class SdfBvhUpload {
 struct Kept;
 std::unique_ptr<Kept> kept_; // engine/fledge/ao_ring.fdg
public:
 SdfBvhUpload();
 ~SdfBvhUpload();
 SdfBvhUpload(const SdfBvhUpload&)=delete;
 SdfBvhUpload& operator=(const SdfBvhUpload&)=delete;
 // Changes only the rows that differ from what is on the card. A failed update makes the storage invalid.
 bool upload(gfx::Device& dev,const SdfGpuBvhPacket& p,uint64_t budget,uint64_t completed);
 // Content version is independent of the scene revision. It never resets on
 // shutdown, so a certificate cannot silently bind a later upload.
 uint64_t contentVersion()const;
 // Independent of markUse/markSubmitted: never unpinned because a view is canceled or a dispatch fails.
 std::optional<SdfBvhSubmissionView> borrowForSubmission(gfx::Device& dev,uint64_t expectedVersion);
 bool markUse();
 void markSubmitted(uint64_t fence);
 gfx::BufferHandle nodes()const;
 gfx::BufferHandle triangles()const;
 bool shutdown(uint64_t completed);
 void shutdownAfterGpuIdle();
};
}
