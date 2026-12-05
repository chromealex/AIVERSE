#pragma once
#include "engine/cloth/Volume.h"
#include "engine/data/Json.h"

namespace aiverse::medical {
struct Cue {
    float vibration=0,forceN=0;
    std::array<float,5> fingers{};
};
struct Calibration {
    float zeroN=0,gain=1,limitN=1;
    unsigned finger=1;
};
// Physical hosts must enforce expiry independently, even if this process stops.
struct HapticSink {
    virtual ~HapticSink()=default;
    virtual bool armWatchdog(unsigned expireMs) noexcept=0;
    virtual bool write(const Cue&) noexcept=0;
    virtual void disable() noexcept=0;
};
class Feedback {
public:
    explicit Feedback(HapticSink& sink):sink_(sink){}
    Feedback(const Feedback&)=delete;
    Feedback& operator=(const Feedback&)=delete;
    ~Feedback(){stop();}
    bool arm(Calibration);
    Cue sample(int64_t us,float contactN,bool connected);
    void stop() noexcept;
    bool active() const{return active_;}
private:
    HapticSink& sink_;
    Calibration calibration_;
    int64_t last_=-1;
    bool active_=false;
};
Json fingerRecording(const Json& packets,bool left);
Json captureFinger(bool left);
cloth::Vec sphereContact(cloth::Vec position,cloth::Probe probe);
Json softBody(const Json& request);
}
