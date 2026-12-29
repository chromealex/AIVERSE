#pragma once
#include "GpuQueryTypes.h"

namespace nemi::spatial {

// Column-major affine matrix. Diagnostic world-space envelope only:
// does not certify equivalence to a separately rounded object-to-clip
// multiplication. The caller must establish that contract separately.
// Preserve out on failure; reject projective and nonfinite transforms.
bool affineWorldBounds(const GpuBounds& local, const float (&m)[16],
                       GpuBounds& out);

} // namespace nemi::spatial
