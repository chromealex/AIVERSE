#include "FaceCard.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/vivid.h"
#include "engine/fledge/Call.h"

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
using Row=std::array<std::int64_t,20>;
fl_arr_long own(const Row& row) {return {const_cast<std::int64_t*>(row.data()),std::int64_t(row.size())};}
std::int64_t address(const void* p) {return std::int64_t(reinterpret_cast<std::intptr_t>(p));}

bool well(::FaceFault fault,const gfx::Device& device,const char* who,std::string& error) {
    if(fault==FaceFault_Fine)return true;
    const std::string reason=text(nemi_fdg_face_card_text(fault));
    error=who+(": "+reason);
    if(reason.ends_with(": "))error+=device.lastError();
    return false;
}
} // namespace

bool FaceCard::share(gfx::Device& device,const Shared& d,bool moves,bool packs,const char* who,std::string& error) {
    const auto morph=compute::vivid::morph(),pack=compute::vivid::packVertices();
    std::int64_t from[]={address(d.points),address(d.rows),address(d.offsets),address(d.links),address(d.vertices)};
    std::int64_t counts[]={std::int64_t(d.vertexCount),std::int64_t(d.shapes),std::int64_t(d.rowCount),std::int64_t(d.offsetCount),std::int64_t(d.linkCount)};
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return well(nemi_fdg_face_card_share(door.door(),vivid::own(row_),{from,5},{counts,5},moves?address(&morph):0,packs?address(&pack):0),device,who,error);
}
bool FaceCard::own(gfx::Device& device,std::size_t vertices,std::size_t shapes,bool moves,bool packs,bool alone,const char* who,std::string& error) {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return well(nemi_fdg_face_card_own(door.door(),vivid::own(row_),std::int64_t(vertices),std::int64_t(shapes),moves,packs,alone),device,who,error);
}
bool FaceCard::move(gfx::Device& device,std::span<const float> weights,bool normalized,const char* who,std::string& error) {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return well(nemi_fdg_face_card_move(door.door(),vivid::own(row_),vivid::own(row_),items(weights),normalized),device,who,error);
}
bool FaceCard::pack(gfx::Device& device,gfx::BufferHandle moved,std::size_t count,const char* who,std::string& error) {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return well(nemi_fdg_face_card_pack(door.door(),vivid::own(row_),vivid::own(row_),moved.id,std::int64_t(count)),device,who,error);
}
bool FaceCard::turn(gfx::Device& device,const char* who,std::string& error) const {
    gfx::DeviceDoor door(device);
    const SmallMemory memory;
    return well(nemi_fdg_face_card_turn(door.door(),vivid::own(row_)),device,who,error);
}
bool FaceCard::face(gfx::Device& device,const FaceCard& shared,std::span<const float> weights,std::span<float> last,bool normalized,const char* who,
                    std::string& error) {
    gfx::DeviceDoor door(device);
    const SmallMemory memory;
    return well(nemi_fdg_face_card_face(door.door(),vivid::own(shared.row_),vivid::own(row_),items(weights),items(last),normalized),device,who,error);
}
bool FaceCard::isNow(gfx::Device& device) const {
    gfx::DeviceDoor door(device);
    return nemi_fdg_face_card_now(door.door(),vivid::own(row_));
}
bool FaceCard::isSure(gfx::Device& device) const {
    gfx::DeviceDoor door(device);
    return nemi_fdg_face_card_sure(door.door(),vivid::own(row_));
}
void FaceCard::drop(gfx::Device& device) noexcept {
    gfx::DeviceDoor door(device);
    const SmallMemory memory;
    nemi_fdg_face_card_drop(door.door(),vivid::own(row_));
}
} // namespace nemi::vivid
