// SpectraFX Stage 41 — read-only, bounded inspection of diagnostic V2 .spfx.
// No graphics Device, GPU readback, World, ECS or native game dependencies.
// This format is SAME-BUILD diagnostics, not a savegame or replay format.
#pragma once

#include "SpectraCheckpointExport.h"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace nemi::spectra {

enum class GpuDiagnosticError : uint8_t {
    None, TruncatedHeader, TooLarge, BadMagic, UnsupportedVersion,
    InvalidHeader, InvalidSlotCount, PayloadLengthMismatch,
    TruncatedPayload, TrailingBytes, CrcMismatch
};

std::string gpuDiagnosticErrorString(GpuDiagnosticError code);

struct GpuDiagnosticInspection {
    GpuDiagnosticError error=GpuDiagnosticError::None;
    GpuCheckpointExportHeader header{};
    GpuCheckpointRngTrailer rng{};
    bool hasRngMetadata=false;
    uint32_t liveSlots=0, deadSlots=0;
    uint32_t nonFiniteLiveSlots=0;
    uint32_t invalidAgeSlots=0, invalidCpuLifetimeSlots=0;
    uint32_t mismatchedLifeSlots=0;
    uint32_t minLiveSlot=std::numeric_limits<uint32_t>::max();
    uint32_t maxLiveSlot=0;
    float minPosition[3]={},maxPosition[3]={};
    bool containsLivePositions=false;
    bool structurallyValid() const {return error==GpuDiagnosticError::None;}
    bool hasSemanticWarnings() const {
        return nonFiniteLiveSlots || invalidAgeSlots ||
               invalidCpuLifetimeSlots || mismatchedLifeSlots;
    }
};

// All byte lengths and bounds are verified BEFORE accessing slot buffers.
GpuDiagnosticInspection inspectGpuCheckpointDiagnostic(const uint8_t* data,size_t size);
inline GpuDiagnosticInspection inspectGpuCheckpointDiagnostic(const std::vector<uint8_t>& data) {
    return inspectGpuCheckpointDiagnostic(data.data(),data.size());
}

} // namespace nemi::spectra
