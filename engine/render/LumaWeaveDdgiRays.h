#pragma once
#include "LumaWeaveDdgiVolume.h"
namespace nemi::render::hybrid {
struct DdgiUpdateBatch {uint32_t first{},probes{},raysPerProbe{};};
class DdgiUpdateCursor {
 uint32_t cursor_{};
public:
 DdgiUpdateBatch next(uint32_t count,uint32_t rays,uint64_t budget,uint32_t maxProbes);
 void reset(){cursor_=0;}
};
}
