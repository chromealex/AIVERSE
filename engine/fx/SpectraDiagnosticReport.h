// SpectraFX Stage 42 — privacy-safe *summary*, never raw GPU particle data.
// Explicit opt-in is required for disclosing world-space bounds or GPU frame
// identifiers; no scalar VM/program inputs or per-slot data are ever emitted.
#pragma once

#include "SpectraCheckpointInspector.h"
#include <cstdint>
#include <string>

namespace nemi::spectra {

struct GpuDiagnosticReportPrivacy {
    bool includeWorldBounds=false; // may reveal private scene geometry
    bool includeGpuIdentifiers=false; // exact RHI frame/revision/CRC fingerprints
};

// Fixed-schema JSON with no external strings (even source file paths are
// excluded), so no untrusted text escaping is needed. The default report is
// suitable for an internal bug ticket without disclosing world coordinates,
// VM scalar values or the raw checkpoint itself.
std::string gpuDiagnosticReportJson(const GpuDiagnosticInspection& summary,GpuDiagnosticReportPrivacy privacy={});

} // namespace nemi::spectra
