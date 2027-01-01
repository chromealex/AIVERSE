// A checkpoint with the moment of the preview it belongs to.
#pragma once
#include "SpectraCheckpointFile.h"
namespace nemi::spectra {
inline constexpr size_t kTimelineCheckpointHeaderBytes=24;
bool encodeTimelineCheckpoint(const std::vector<uint8_t>& payload,uint32_t tick,uint32_t bursts,std::vector<uint8_t>& out);
bool decodeTimelineCheckpoint(const std::vector<uint8_t>& bytes,uint32_t& tick,uint32_t& bursts,std::vector<uint8_t>& payload);
}
