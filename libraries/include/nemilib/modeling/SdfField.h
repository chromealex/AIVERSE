// Modeling library: volume field program (docs/modeling.md, "Volume CSG geometry").
// A volume is a flat list of field operations in dependency order; every operation reads only earlier values, so
// one pass evaluates the whole program at a point. The same layout feeds the GPU twin (GpuSdfField.h).
// The code is Fledge: engine/fledge/volume_field.fdg, and volume_asked.fdg for documents.
#pragma once
#include "engine/render/fledge/VolumeField.h"

namespace nemi::modeling {
using fledge::evaluateSdf;
using fledge::kSdfMaxFields;
using fledge::sampleSdfLattice;
using fledge::SdfKind;
using fledge::SdfOp;
using fledge::SdfProgram;
} // namespace nemi::modeling
