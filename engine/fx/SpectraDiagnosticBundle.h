// SpectraFX Stage 43 — privacy-safe offline diagnostic ZIP (STORE method).
// No zlib, platform Device, ECS, filesystem or raw GPU source buffers.
// Only fixed aggregate JSON structures are admitted; no arbitrary filenames,
// original file paths, source VM values or particle positions in the bundle.
#pragma once

#include "SpectraDiagnosticReport.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::spectra {

struct GpuSafeTimelineFrame {
    uint32_t sample=0;
    uint32_t estimatedParticles=0;
    uint32_t freshGroups=0,staleGroups=0,pendingGroups=0;
    uint32_t killsAwaitingCompletion=0;
    bool stepAccepted=false,deviceHealthy=false;
};

inline constexpr size_t kGpuSafeBundleMaxFrames=180;
inline constexpr size_t kGpuSafeBundleMaxBytes=128u*1024u;

// Fail-closed: invalid checkpoint, excessive frames/bytes -> false, output
// unchanged. No opt-in to RAW .spfx here: this API can *only* create a
// privacy-redacted support bundle, not a sensitive archive by accident.
bool makeSafeGpuDiagnosticZip(const GpuDiagnosticInspection& inspected,const std::vector<GpuSafeTimelineFrame>& frames,std::vector<uint8_t>& output);
} // namespace nemi::spectra
