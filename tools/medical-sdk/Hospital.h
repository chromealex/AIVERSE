#pragma once
#include "engine/data/Json.h"
#include <map>
#include <vector>
#include <cstdint>

namespace aiverse::medical {
// Read-only planning requests. Distances in the document are centimetres.
// Only stable document keys cross the plugin boundary.
struct SyntheticFrame {
    Json metadata;
    std::map<std::string,std::vector<uint8_t>> files;
};
SyntheticFrame captureHospital(const Json& document,int tick);
Json exampleHospital();
Json hospital(const Json& request);
Json compareHospitals(const Json& doc,int repeats);
Json hospitalRoute(const Json& layout,const Json& journey);
}
