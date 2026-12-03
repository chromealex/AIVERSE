#pragma once
#include "engine/data/Json.h"

namespace aiverse::medical {
// A portable workbook pairs Motion Lab recordings, a bounded exercise and replay annotations.
// Evaluating a workbook is deterministic and never polls sensors or controls equipment.
Json exampleRehab();
Json rehabilitation(const Json& request);
}
