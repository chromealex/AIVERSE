#pragma once
#include "Modeling.h"

namespace aiverse::modeling {
// Read-only projection of one authoring pose. See docs/model-inspector.md for the wire format.
Json inspectModel(const Model& model, const Json& settings, const Json& sample = Json{});
}
