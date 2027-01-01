#pragma once
// GPU-TWIN: exempt — one-time authoring filters and unit conversion while
// writing an asset. Clients load the saved result, never reapply these edits.
#include "SplatImport.h"

namespace nemi::render::splat {

struct SplatConvertOptions {
    SplatBounds crop;               // inclusive, centres in engine metres before alignment
    float minOpacity = 0;
    float scale = 1;                // uniform, also changes the Gaussian standard deviations
    bool alignGround = false;       // centre X/Z and move the lowest retained centre to Y=0

    bool active() const { return crop.valid || minOpacity != 0 || scale != 1 || alignGround; }
};

// Consumes a disposable import result before writeSplatAspl. On failure
// discard this working copy. A successful edit invalidates the old chunks.
bool prepareSplatConversion(SplatImportResult& scan, const SplatConvertOptions& options, std::string& error);

} // namespace nemi::render::splat
