#pragma once
#include "Volume.h"
#include "PackWriter.h"

namespace aiverse::volume {
// Host-only authoring. Pass the result to PackWriter::write, writeToString or
// writeSplitFiles. The index and coarse levels can ship before fine blocks.
pack::PackWriter buildPack(const Field& field);
} // namespace aiverse::volume
