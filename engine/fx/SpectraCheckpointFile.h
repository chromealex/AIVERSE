// Same-build presentation checkpoint, not an authoritative savegame.
#pragma once
#include "SpectraCheckpointExport.h"
#include <string>
namespace nemi::spectra {
inline constexpr size_t kRestoreCheckpointMaxBytes=1024*1024;
bool encodeRestoreCheckpoint(const GpuCheckpoint& c,const std::string& identity,std::vector<uint8_t>& out);
bool decodeRestoreCheckpoint(const std::vector<uint8_t>& bytes,const std::string& expectedIdentity,GpuCheckpoint& out);
}
