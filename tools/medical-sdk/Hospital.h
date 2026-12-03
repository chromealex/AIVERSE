#pragma once
#include "engine/data/Json.h"

namespace aiverse::medical {
// Read-only planning requests. Distances in the document are centimetres.
// Only stable document keys cross the plugin boundary.
Json exampleHospital();
Json hospital(const Json& request);
Json compareHospitals(const Json& doc,int repeats);
Json hospitalRoute(const Json& layout,const Json& journey);
}
