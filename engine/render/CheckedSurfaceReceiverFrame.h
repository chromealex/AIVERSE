// CPU-only contract for one explicitly admitted opaque receiver group.
// No resource ownership, genre, lighting algorithm or GPU allocation.
#pragma once
#include <cstdint>

namespace aiverse::render {
struct CheckedSurfaceReceiverPlan {
    uint64_t sceneToken=0,geometryRevision=0;
    constexpr bool valid()const noexcept{return sceneToken&&geometryRevision;}
    bool operator==(const CheckedSurfaceReceiverPlan&)const=default;
};
enum class CheckedSurfacePass:uint8_t {Colour=1,Material=2,Surface=4};
class CheckedSurfaceReceiverFrame {
public:
    bool begin(CheckedSurfaceReceiverPlan plan)noexcept{
        if(!plan.valid()||plan_.valid())return false;
        plan_=plan;seen_=0;failed_=false;return true;
    }
    void encoded(CheckedSurfacePass pass,bool ok)noexcept{
        const auto bit=uint8_t(pass);
        if(!plan_.valid()||(bit!=1&&bit!=2&&bit!=4)||(seen_&bit)||!ok){
            failed_=true;return;
        }
        seen_|=bit;
    }
    bool complete()const noexcept{return plan_.valid()&&seen_==7&&!failed_;}
    bool failed()const noexcept{return failed_;}
    CheckedSurfaceReceiverPlan plan()const noexcept{return plan_;}
    void clear()noexcept{plan_={};seen_=0;failed_=false;}
private:
    CheckedSurfaceReceiverPlan plan_{};
    uint8_t seen_=0;
    bool failed_=false;
};
} // namespace aiverse::render
