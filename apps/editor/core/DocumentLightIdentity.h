// Names that the lights of a document keep: the "entityId" of each, given by apps/editor/fledge/light_ops.fdg. For the editor only, never
// a handle of the simulation or of the GPU.
#pragma once
#include "engine/data/Json.h"

namespace nemi::editor {
Json newLightStamp(); // what makes new names differ from all others
// `legacyLoad` names the lights of an old map by their places, the same at every reading.
void ensureDocumentLightIds(Json& document, bool legacyLoad = false);
}
