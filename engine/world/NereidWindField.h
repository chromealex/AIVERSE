// NEREID Stage 33 — spatial presentation-only wind field.
// PHYSIS (or the host weather source) remains authoritative; the native
// host publishes immutable wind zones after its weather read barrier.
#pragma once
#include "engine/world/NereidWindPresentation.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::world {

struct NereidWindZone {
    double x=0, z=0;             // world X/Z, double for far-world precision
    double radius=100;           // metres; no allocation per tile or pixel
    NereidVisualWind wind{};     // local weather sample
    float influence=1.f;         // 0..1 relative weight of the wind zone
};

bool validNereidWindZone(const NereidWindZone& zone);

class NereidVisualWindField final {
public:
    static constexpr size_t kMaxZones=64;
    void setBase(NereidVisualWind wind) {
        base_=normalizeNereidWind(wind);
    }
    const NereidVisualWind& base()const{return base_;}
    void setZones(std::vector<NereidWindZone> incoming) {
        if(incoming.size()>kMaxZones)
            throw std::invalid_argument("nereid.wind: too many wind zones");
        for(auto& zone:incoming) {
            if(!validNereidWindZone(zone))
                throw std::invalid_argument("nereid.wind: invalid zone");
            zone.wind=normalizeNereidWind(zone.wind);
        }
        zones_=std::move(incoming);
    }
    const std::vector<NereidWindZone>& zones()const{return zones_;}
    NereidVisualWind sample(double x,double z)const;
private:
    NereidVisualWind base_{};
    std::vector<NereidWindZone> zones_;
};
} // namespace nemi::world
