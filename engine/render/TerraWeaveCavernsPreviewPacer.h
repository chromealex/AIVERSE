#pragma once
// Caverns Stage32: frame-paced GPU preview upload admission.
// Pure C++20 policy, no RHI ownership, timers or hidden background work.
// Called once at Editor Scene pre-render; at most one shard per frame.
// Failed staging is retried with bounded frame cooldown, never tight-looped.
#include <cstddef>
#include <cstdint>
#include <stdexcept>
namespace nemi::terraweave::caverns {
// Rules: engine/fledge/cave_show.fdg.
struct CavePreviewPace {
    uint64_t retryFrames=30,epoch=0,lastAttempt=UINT64_MAX,retryAfter=0,total=0,completed=0,failures=0;
};
class CavePreviewPacer {
public:
    explicit CavePreviewPacer(uint64_t retryFrames=30){
        if(!retryFrames || retryFrames>600)
            throw std::invalid_argument("Caverns preview retry frames");
        now_.retryFrames=retryFrames;
    }
    void reset(uint64_t authorEpoch,size_t shardCount){
        now_={.retryFrames=now_.retryFrames,.epoch=authorEpoch,.total=shardCount};
    }
    bool mayStage(uint64_t authorEpoch,uint64_t frameSerial)const noexcept;
    void staged(uint64_t frameSerial) {
        if(now_.completed>=now_.total || now_.lastAttempt==frameSerial)
            throw std::logic_error("Caverns preview upload budget exceeded");
        tried(frameSerial,true);
    }
    void failed(uint64_t frameSerial) noexcept {tried(frameSerial,false);}
    bool ready(uint64_t authorEpoch)const noexcept {
        return authorEpoch==now_.epoch && now_.total>0 && now_.completed==now_.total;
    }
    size_t total()const noexcept{return size_t(now_.total);}
    size_t completed()const noexcept{return size_t(now_.completed);}
    size_t remaining()const noexcept{return size_t(now_.total-now_.completed);}
    uint64_t retryAfterFrame()const noexcept{return now_.retryAfter;}
    uint64_t epoch()const noexcept{return now_.epoch;}
    size_t failures()const noexcept{return size_t(now_.failures);}
private:
    void tried(uint64_t frameSerial,bool good)noexcept;
    CavePreviewPace now_;
};
} // namespace nemi::terraweave::caverns
