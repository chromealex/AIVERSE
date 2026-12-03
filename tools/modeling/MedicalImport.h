#pragma once
#include "engine/pack/Volume.h"

namespace aiverse::modeling::imaging {
// Return only calibrated samples in LPS millimetres. No source identifiers,
// names, free text or original file bytes are retained. This does not scrub
// anatomy or text embedded in the pixels. Use only reviewed local sources.
volume::Field importNifti(std::string_view file);
std::vector<volume::Field> importDicom(std::span<const std::string_view> files);
} // namespace aiverse::modeling::imaging
