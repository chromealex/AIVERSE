// SpectraFX Stage 39 — bounded, *diagnostic-only* in-memory GPU checkpoint
// binary. This is NOT an ECS/savegame format or portable GPU serializer.
// Only current-revision, complete, kill-fence-safe captures may be exported.
#pragma once

#include "SpectraGpuCheckpoint.h"
#include "../data/Checksums.h"
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>

namespace nemi::spectra {

// Native build ABI, little-endian on current supported Metal platforms.
// V2 adds payload CRC32. This is diagnostic-only, not portable savegame IO.
struct GpuCheckpointExportHeader {
    uint32_t magic=0x58465053u; // little-endian "SPFX"
    uint32_t version=2;
    uint32_t headerBytes=48; // exact version-2 header, asserted below
    uint32_t physicalSlots=0;
    uint64_t capturedRevision=0;
    uint64_t gpuFrameSerial=0;
    uint64_t payloadBytes=0;
    uint32_t payloadCrc32=0;
    uint32_t reserved=0; // must be zero in V2
};
static_assert(sizeof(GpuCheckpointExportHeader)==48);
static_assert(std::is_trivially_copyable_v<GpuCheckpointExportHeader>);
static_assert(std::is_trivially_copyable_v<GpuCheckpointParticle>);

struct GpuCheckpointRngTrailer {
    uint32_t seed=0,ordinal=0,enabled=0;
};
static_assert(sizeof(GpuCheckpointRngTrailer)==12);
inline constexpr uint32_t kGpuCheckpointExportMaxSlots=4096;
// Stage 32 raw GPU capture: <=512 KiB; extra CPU lifespan mirror <=16 KiB
// plus 48-byte V2 diagnostic header.
inline constexpr size_t kGpuCheckpointExportMaxBytes=
    sizeof(GpuCheckpointExportHeader)+
    size_t(kGpuCheckpointExportMaxSlots)*
    (sizeof(GpuCheckpointParticle)+sizeof(float))+sizeof(GpuCheckpointRngTrailer);

inline uint32_t gpuCheckpointPayloadCrc32(const uint8_t* bytes,size_t size) {
    return data::crc32(bytes,size);
}

bool validateGpuCheckpointDiagnostic(const std::vector<uint8_t>& data,GpuCheckpointExportHeader* decodedHeader=nullptr);

// Must be called only AFTER a caller has checked the current revision,
// GPU health, no unsent births, no pending selective kills/fences, and an
// eligible completed checkpoint. Never read GPU memory in this helper.
// The code of all three formats is engine/fledge/checkpoint_files.fdg.
bool encodeGpuCheckpointDiagnostic(const GpuCheckpoint& capture,
    uint64_t capturedRevision, std::vector<uint8_t>& output,
    size_t maxBytes=kGpuCheckpointExportMaxBytes); // output unchanged on any validation failure

// Decode diagnostic metadata only; never mutate a running emitter.
bool decodeGpuCheckpointRng(const std::vector<uint8_t>& data,GpuCheckpointRngTrailer& out);

} // namespace nemi::spectra
