// The figures of a picture, each of which has to be drawn once inside of a known box (engine/fledge/sun_sources.fdg).
#pragma once
#include "SunShadowProjection.h"
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace nemi::render {
struct SunVsmActorRoster {
    SunVsmWorldBounds domain{};
    std::vector<uint64_t> expected;
    std::vector<uint8_t> seen;
    std::vector<std::pair<uint64_t,uint32_t>> attachments;
    bool refused=false;
    bool begin(std::vector<uint64_t> ids,SunVsmWorldBounds bounds);
    bool consume(uint64_t id,const SunVsmWorldBounds& actual);
    bool consumeAttachment(uint64_t parent,uint32_t slot,const SunVsmWorldBounds& actual);
    bool complete()const;
};
} // namespace nemi::render
